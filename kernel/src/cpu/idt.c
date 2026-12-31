#include "cpu.h"
#include <stdint.h>


// PORT MANAGEMENT

static void outb(uint16_t port, uint8_t val) {   // send a byte
    asm volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

static uint8_t inb(uint16_t port) {              // read a byte
    uint8_t val;
    asm volatile ("inb %1, %0" : "=a"(val) : "Nd"(port));
    return val;
}

// the controller is slow, so we wait our turn
static void wait_write(void) { while (inb(0x64) & 0x02); }
static void wait_read(void)  { while (!(inb(0x64) & 0x01)); }

void init_keyboard(void)
{
    while (inb(0x64) & 0x01) inb(0x60);       // empty out old bytes

    wait_write(); outb(0x64, 0xAE);           // turn on the keyboard port

    wait_write(); outb(0x64, 0x20);           // ask for the settings byte
    wait_read();  uint8_t config = inb(0x60);

    config |= 0x01;                           // send interrupts (line 1)
    config |= 0x40;                           // translate to the classic scancodes
    config &= ~0x10;                          // make sure its clock isn't disabled

    wait_write(); outb(0x64, 0x60);           // "here are new settings"
    wait_write(); outb(0x60, config);

    wait_write(); outb(0x60, 0xF4);           // tell the keyboard: start sending keys
}

void debug_keyboard(void)
{
    int y = 440;
    uint64_t last = 0xFFFF0000;                 // impossible value, so we print once

    for (;;) {
        uint8_t status = inb(0x64);             // controller: byte waiting?
        outb(0x20, 0x0A);                       // PIC: show me the requests
        uint8_t requests = inb(0x20);

        uint64_t now = (status << 8) | requests;  // glue them into one number
        if (now != last) {                        // only print changes
            print_hex(now, y);
            y += 30;
            if (y > 600) y = 440;
            last = now;
        }
    }
}

void poll_keyboard(void)
{
    for (;;) {
        if (inb(0x64) & 0x01) {     // is a byte waiting?
            on_key(inb(0x60));      // take it and show it
        }
    }
}

struct __attribute__((packed)) entrie
{
    uint16_t offset_low;
    uint16_t selector;
    uint8_t ist;
    uint8_t flags;
    uint16_t offset_mid;
    uint32_t offset_high;
    uint32_t reserved;
};

struct __attribute__((packed)) idt
{
    uint16_t size;
    uint64_t address;
};

struct entrie IDT[256] = {
};

void set_entry(int n, uint64_t addr)
{
    IDT[n].offset_low  = addr;
    IDT[n].offset_mid  = addr >> 16;  
    IDT[n].offset_high = addr >> 32;  
    IDT[n].selector    = 0x08;
    IDT[n].ist         = 0;
    IDT[n].flags       = 0x8E;
    IDT[n].reserved    = 0;
}

void panickHandler(char reason[]);
struct interrupt_frame { uint64_t rip, cs, rflags, rsp, ss; };
void print_hex(uint64_t value, int y);

static void panic(int vector)
{
    switch (vector) {
        case 0:  on_fault("Divide error");              panickHandler("Cant devide by 0");  break;
        case 6:  on_fault("Invalid opcode");            panickHandler("GARBAGE DATA");  break;
        case 8:  on_fault("Double fault");              panickHandler("DOUBLE FAULT (WTH?!)");  break;
        case 13: on_fault("General protection fault");  panickHandler("FORBIDEN/BAD?");  break;
        case 14: on_fault("Page fault");                panickHandler("BAD ADDRES");  break;
        default: on_fault("Unknown fault");             panickHandler("huh...? havent seen this before... crazy what u did there");  break;
    }
    for (;;) asm volatile ("hlt");
}

__attribute__((interrupt))
static void isr0(struct interrupt_frame *frame)
{
    panic(0);
}

__attribute__((interrupt))
static void isr3(struct interrupt_frame *frame)
{
    on_fault("Breakpoint");
}
__attribute__((interrupt))
static void isr6(struct interrupt_frame *frame)
{
    panic(6);
}
__attribute__((interrupt))
static void isr8(struct interrupt_frame *frame, uint64_t error)
{
    panic(8);
}
__attribute__((interrupt))
static void isr13(struct interrupt_frame *frame, uint64_t error)
{
    panic(13);
}

__attribute__((interrupt))
static void isr14(struct interrupt_frame *frame, uint64_t error)
{
    uint64_t cr2;
    asm volatile ("mov %%cr2, %0" : "=r"(cr2));

    print_hex(cr2, 440);          // the bad address
    print_hex(frame->rip, 480);   // the instruction that touched it
    panic(14);
}

// IDK what claude did here
void init_pic(void) {
    outb(0x20, 0x11); outb(0xA0, 0x11);  // start setup
    outb(0x21, 0x20); outb(0xA1, 0x28);  // new numbers: 32 and 40
    outb(0x21, 0x04); outb(0xA1, 0x02);  // how the two chips are wired
    outb(0x21, 0x01); outb(0xA1, 0x01);  // x86 mode
    outb(0x21, 0xFD); outb(0xA1, 0xFF);  // block everything except keyboard
    inb(0x60);                           // throw away any old key
    // asm volatile ("sti");   // let interrupts in
}

void on_key(uint8_t scancode);

__attribute__((interrupt))
static void isr33(struct interrupt_frame *frame)
{
    on_key(inb(0x60));   // which key
    outb(0x20, 0x20);    // "done", or you only get one
}


struct idt node;

void init_idt(void)
{
    node.size = sizeof(IDT) - 1;           
    node.address = (uint64_t)&IDT;

    set_entry(0,    (uint64_t)isr0); // divide 0
    set_entry(3,    (uint64_t)isr3);
    set_entry(6,    (uint64_t)isr6); // garbage
    set_entry(8,    (uint64_t)isr8);
    set_entry(13,   (uint64_t)isr13);
    set_entry(14,   (uint64_t)isr14);
    set_entry(33,   (uint64_t)isr33); // KEYYYYYBOARD

    asm volatile ("lidt %0" : : "m"(node));
}
