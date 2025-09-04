#include <cstdint>

typedef struct {
    unsigned int ENABLE : 1;   // Bit 0
    unsigned int RESET  : 1;   // Bit 1
    unsigned int INTEN  : 1;   // Bit 2
    unsigned int MODE   : 4;   // Bits 3–6
    unsigned int RESERVED : 25; // Bits 7–31
} CTRL_REG_t;

volatile CTRL_REG_t *const CTRL_REG   = (CTRL_REG_t*)0x40000000;

void init() {
     // Initialize with ENABLE=1, RESET=1, INTEN=0, MODE=0
    *CTRL_REG = (CTRL_REG_t){0x000b};
}
void enable_peripheral() {
    CTRL_REG->ENABLE = 1;   // Set enable
}

void disable_peripheral() {
    CTRL_REG->ENABLE = 0;   // Clear enable
}

void set_mode(unsigned int mode) {
    CTRL_REG->MODE = mode;  // Directly assign mode bits
}

