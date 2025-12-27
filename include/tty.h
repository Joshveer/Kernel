#ifndef TTY_H
#define TTY_H

void terminal_initialize(void);
void terminal_clear(void);
void terminal_writestring(const char* data);
void terminal_backspace(void);

#endif
