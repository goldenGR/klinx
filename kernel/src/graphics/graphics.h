#pragma once

#include <stdint.h> 
#include <limine.h>     

void initGraphics(struct limine_framebuffer *fb);
void fb_drawPixel(uint8_t red, uint8_t green, uint8_t blue, int posX, int posY, int size);
void fb_drawString(const char *string, uint8_t red, uint8_t green, uint8_t blue, int posX, int posY, int size);
void fb_drawRect(uint8_t red, uint8_t green, uint8_t blue, int posX, int posY, int width, int height);