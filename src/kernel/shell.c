#include "shell.h"
#include "tty.h"
#include "string.h"
#include "reboot.h"
#include <stdint.h>

void shell_execute_command(const char* input) {
    while (*input == ' ' || *input == '\t') {
        input++;
    }
    if (*input == '\0') {
        return;
    }
    if (strcmp(input, "help") == 0) {
        terminal_writestring("Available commands:\n");
        terminal_writestring("  help  - Show this help message\n");
        terminal_writestring("  clear - Clear the screen\n");
        terminal_writestring("  reboot - Reboot the system\n");
    } else if (strcmp(input, "clear") == 0) {
        terminal_clear();
    } else if (strcmp(input, "reboot") == 0) {
        terminal_writestring("Rebooting...\n");
        reboot();
    } else {
        terminal_writestring("Unknown command: ");
        terminal_writestring(input);
        terminal_writestring("\n");
    }
}
