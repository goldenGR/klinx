#pragma once

void init_gdt(void);
void init_idt(void);
void init_pic(void);

void debug_keyboard(void);
void init_keyboard(void);
void poll_keyboard(void);