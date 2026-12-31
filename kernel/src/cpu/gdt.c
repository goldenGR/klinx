#include "cpu.h"
#include <stdint.h>

struct __attribute__((packed)) gdtr
{
    uint16_t size;
    uint64_t address;
};

struct gdtr note;

uint64_t GDT[] = {
    0x0000000000000000,  // sits at 0x00: null
    0x00AF9A000000FFFF,  // sits at 0x08: kernel code
    0x00CF92000000FFFF,  // sits at 0x10: kernel data
};

void init_gdt(void)
{
    note.size = sizeof(GDT) - 1;           
    note.address = (uint64_t)&GDT;

    asm volatile ("lgdt %0" : : "m"(note));

    asm volatile (
        "pushq $0x08\n"
        "leaq 1f(%%rip), %%rax\n"
        "pushq %%rax\n"
        "lretq\n"                  // CS = 0x08
        "1:\n"
        "movw $0x10, %%ax\n"       // data card
        "movw %%ax, %%ds\n"
        "movw %%ax, %%es\n"
        "movw %%ax, %%ss\n"
        "movw %%ax, %%fs\n"
        "movw %%ax, %%gs\n"
        : : : "rax", "memory"
    );
}