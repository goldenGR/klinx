#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdnoreturn.h>
#include <limine.h>
#include "cpu/cpu.h"
#include "graphics/graphics.h"
#include "fat/fat.h"

// Set the base revision to 6, this is recommended as this is the latest base
// revision described by the Limine boot protocol specification. See
// specification for further info.
__attribute__((used, section(".limine_requests")))
static volatile uint64_t limine_base_revision[] = LIMINE_BASE_REVISION(6);

// The Limine requests can be placed anywhere, but it is important that the
// compiler does not optimise them away, so, usually, they should be made
// volatile or equivalent, _and_ they should be accessed at least once or
// marked as used with the "used" attribute as done here.
__attribute__((used, section(".limine_requests")))
static volatile struct limine_framebuffer_request framebuffer_request = {
    .id = LIMINE_FRAMEBUFFER_REQUEST_ID,
    .revision = 0
};

// Finally, define the start and end markers for the Limine requests. These can
// also be moved anywhere, to any .c file, as seen fit.

__attribute__((used, section(".limine_requests_start")))
static volatile uint64_t limine_requests_start_marker[] = LIMINE_REQUESTS_START_MARKER;

__attribute__((used, section(".limine_requests_end")))
static volatile uint64_t limine_requests_end_marker[] = LIMINE_REQUESTS_END_MARKER;

// Halt and catch fire function.
static noreturn void hcf(void) {
    for (;;) {
        asm volatile ("hlt" ::: "memory");
    }
}

void panickHandler(const char *reason)
{
    struct limine_framebuffer *fb = framebuffer_request.response->framebuffers[0];

    // 1. Paint the title strip black (rows 90 to 149)
    uint32_t *pixels = fb->address;
    for (size_t y = 40; y < 100; y++)
        for (size_t x = 90; x < fb->width/2; x++)
            pixels[y * (fb->pitch / 4) + x] = 20;   // pitch is in BYTES, a pixel is 4

    // 2. Redraw it, now sad
    fb_drawString("Klinx v1 ;<", 0, 255, 88, 90, 40, 8);

    fb_drawString("KERNEL PANICK!!!", 255, 0, 0, 0, 220, 4);
    fb_drawString(reason,             255, 0, 0, 0, 260, 4);
}

void on_fault(const char *msg)
{
    fb_drawString(msg, 255, 200, 0, 90, 320, 4);
}

static const char keymap[] =
    "\0\0" "1234567890-="
    "\0\0" "qwertyuiop[]" 
    "\0\0" "asdfghjkl;'`"  
    "\0"   "\\zxcvbnm,./"   
    "\0\0\0" " ";             

char to_char(uint8_t sc)
{
    if (sc < sizeof(keymap)) return keymap[sc];
    return 0;
}

void on_key(uint8_t scancode)
{
    if (scancode & 0x80) return;    // key released (or a reply like FA): ignore

    char c = to_char(scancode);
    if (c == 0) return;
    // if (c == 0){
    //     //Trigger kernel panick, lol
    //     volatile int a = 10;
    //     volatile int b = 0;
    //     volatile int c = a / b;
    // }
    static int x = 90;
    char text[2] = { c, '\0' };

    fb_drawString(text, 255, 255, 255, x, 400, 4);
    x += 32;                        // adjust if letters overlap
}

void print_hex(uint64_t value, int y)
{
    char text[17];
    for (int i = 0; i < 16; i++)
        text[15 - i] = "0123456789ABCDEF"[(value >> (i * 4)) & 0xF];
    text[16] = '\0';

    fb_drawString(text, 255, 255, 255, 90, y, 3);
}

void kmain(void) {
    if (LIMINE_BASE_REVISION_SUPPORTED(limine_base_revision) == false) {
        hcf();
    }

    if (framebuffer_request.response == NULL
     || framebuffer_request.response->framebuffer_count < 1) {
        hcf();
    }

    struct limine_framebuffer *framebuffer = framebuffer_request.response->framebuffers[0];

    if (framebuffer->memory_model != LIMINE_FRAMEBUFFER_RGB || framebuffer->bpp != 32) {
        hcf();
    }

    initGraphics(framebuffer);

    init_gdt();
    init_idt();
    init_pic();

    init_keyboard();

    const uint8_t *image = createDiskImage();
    if(image != NULL){
        readBpb(image);
    }

    //Trigger kernel panick, lol
    // volatile int a = 10;
    // volatile int b = 0;
    // volatile int c = a / b;

    for (size_t i = 0; i < framebuffer_request.response->framebuffer_count; i++) {
        struct limine_framebuffer *framebuffer = framebuffer_request.response->framebuffers[i];

        if (framebuffer->memory_model != LIMINE_FRAMEBUFFER_RGB || framebuffer->bpp != 32) {
            hcf();
        }

        //fb_drawPixel(framebuffer, 0, 255, 88, 90, 90, 16);
        fb_drawString("Klinx v1 ;>", 0, 255, 88, 90, 40, 8);
        fb_drawString("Clean - Just clean", 0, 255, 88, 100, 110, 4);
        fb_drawRect(0, 255, 88, 70, 10, 900, 800);
    }

    poll_keyboard();
    // asm volatile ("sti"); 
    // debug_keyboard();
    //for (;;) asm volatile ("hlt");  
}                                       