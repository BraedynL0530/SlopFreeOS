#include "./include/print.h"

void kernel_main() {
    clear_screen();
    print_msg("kernel_main() has been called!\n");
    print_msg("print_msg() has been called!\n");
}


static int str_eq(const char *a, const char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) {
            return 0;
        }
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}

void cmd_help(void) {
    print_msg("Available commands:\n");
    print_msg("  help   - show this list\n");
    print_msg("  update - check or run release update\n");
}



static inline void outb(unsigned short port, unsigned char val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

static void serial_putc(char c) {
    outb(0x3F8, (unsigned char)c);
}

static void serial_print(const char *s) {
    for (int i = 0; s[i] != '\0'; i++) {
        serial_putc(s[i]);
    }
}

void cmd_update(void) {
    print_msg("Requesting update from Fedora host...\n");
    serial_print("FETCH_RELEASE\n");
}

void run_command(const char *input) {
    if (str_eq(input, "help")) {
        cmd_help();
    } else if (str_eq(input, "update")) {
        cmd_update();
    } else {
        print_msg("Unknown command. Type 'help'.\n");
    }
}


