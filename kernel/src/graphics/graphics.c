#include <stdint.h>
#include <limine.h>
#include <stdbool.h>
#include "font5x7.h"
#include "string.h"
#include "graphics.h"

struct limine_framebuffer *FB;
bool graphicsInitalised = false;

void initGraphics(struct limine_framebuffer *fb){
    FB = fb;
    graphicsInitalised = true;
}

// Scale an 8-bit colour channel value to the size the framebuffer gives the
// channel and move it into place within a pixel.
static uint32_t fb_channel(uint8_t value, uint8_t mask_size, uint8_t mask_shift) {
    uint64_t max = ((uint64_t)1 << mask_size) - 1;
    return (uint32_t)((value * max / 255) << mask_shift);
}

// Build a pixel from 8-bit red, green, and blue values following the channel
// layout of the framebuffer.
static uint32_t fb_pixel(struct limine_framebuffer *fb, uint8_t red, uint8_t green, uint8_t blue) {
    return fb_channel(red, fb->red_mask_size, fb->red_mask_shift)
         | fb_channel(green, fb->green_mask_size, fb->green_mask_shift)
         | fb_channel(blue, fb->blue_mask_size, fb->blue_mask_shift);
}

void fb_drawPixel(uint8_t red, uint8_t green, uint8_t blue, int posX, int posY, int size){
        volatile uint32_t *fb_ptr = FB->address;
        for (int x = 0; x <= size; x++) {
            for (int y = 0; y <= size; y++){
                int px = posX + x, py = posY + y;
                if (px < 0 || py < 0 || (uint64_t)px >= FB->width || (uint64_t)py >= FB->height) continue;
                fb_ptr[(posY + y) * (FB->pitch / 4) + (posX + x)] = fb_pixel(FB, red, green, blue);
            }
        }
}

void fb_drawString(const char *string, uint8_t red, uint8_t green, uint8_t blue, int posX, int posY, int size){
    int cursorX  = posX;
    for (size_t charPos = 0; charPos < strlen(string); ++charPos) {

        for (int row = 0; row < FONT_H; row++){
            for (int col = 0; col < FONT_W; col++){
                
                if (font5x7[(unsigned char)string[charPos]][row][col]){
                    fb_drawPixel(
                        red, 
                        green, 
                        blue, 
                        cursorX + col * size, 
                        posY + row * size, 
                        size
                    );
                }
            }

        }
        cursorX += (FONT_W + 1) * size;
    }
}

void fb_drawRect(uint8_t red, uint8_t green, uint8_t blue, int posX, int posY, int width, int height){
    // int startX = posX + width/2;
    // for(int w = 0; w <= width/2; w++){
    //     fb_drawPixel(
    //         fb,
    //         red, 
    //         green, 
    //         blue, 
    //         startX + w, 
    //         posY, 
    //         4
    //     );
    //     fb_drawPixel(
    //         fb,
    //         red, 
    //         green, 
    //         blue, 
    //         startX - w, 
    //         posY, 
    //         4
    //     );
    //     fb_drawPixel(
    //         fb,
    //         red, 
    //         green, 
    //         blue, 
    //         startX + w, 
    //         posY+height, 
    //         4
    //     );
    //     fb_drawPixel(
    //         fb,
    //         red, 
    //         green, 
    //         blue, 
    //         startX - w, 
    //         posY+height, 
    //         4
    //     );
    // }
    // int startY = posY + height/2;
    // for(int h = 0; h <= height/2; h++){
    //     fb_drawPixel(
    //         fb,
    //         red, 
    //         green, 
    //         blue, 
    //         posX, 
    //         startY + h, 
    //         4
    //     );
    //     fb_drawPixel(
    //         fb,
    //         red, 
    //         green, 
    //         blue, 
    //         posX, 
    //         startY - h, 
    //         4
    //     );
    //     fb_drawPixel(
    //         fb,
    //         red, 
    //         green, 
    //         blue, 
    //         posX+width, 
    //         startY + h, 
    //         4
    //     );
    //     fb_drawPixel(
    //         fb,
    //         red, 
    //         green, 
    //         blue, 
    //         posX+width, 
    //         startY - h, 
    //         4
    //     );
    // }
    for (int x = posX; x <= posX + width; x++) {
        fb_drawPixel(red, green, blue, x, posY, 4);           // top
        fb_drawPixel(red, green, blue, x, posY + height, 4);  // bottom
    }
    for (int y = posY; y <= posY + height; y++) {
        fb_drawPixel(red, green, blue, posX, y, 4);           // left
        fb_drawPixel(red, green, blue, posX + width, y, 4);   // right
    }
}