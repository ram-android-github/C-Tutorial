#include <cstdint>

volatile uint32_t * const CTRL_REG   (uint32_t*)0x40000000;

#define ENABLE_BIT   (1 << 0)
#define RESET_BIT    (1 << 1)
#define INTEN_BIT    (1 << 2)
#define MODE_MASK    (0xF << 3)

void enable_peripheral() {
    CTRL_REG |= ENABLE_BIT;   // Set bit 0
}

void set_mode(unsigned int mode) {
    CTRL_REG &= ~MODE_MASK;           // Clear mode bits
    CTRL_REG |= (mode << 3) & MODE_MASK;  // Set new mode
}