#include <stdio.h>
#include <stdint.h>

// Set bit N in a register
void set_bit(volatile uint32_t *reg, uint8_t n) {
    *reg |= (1U << n);
}

// Clear bit N
void clear_bit(volatile uint32_t *reg, uint8_t n) {
    *reg &= ~(1U << n);
}

// Toggle bit N
void toggle_bit(volatile uint32_t *reg, uint8_t n) {
    *reg ^= (1U << n);
}

// Check if bit N is set — returns 1 or 0
uint8_t check_bit(volatile uint32_t *reg, uint8_t n) {
    return (*reg >> n) & 1U;
}

int main() {
    uint32_t reg = 0;

    set_bit(&reg, 3);
    printf("After set bit 3:    0x%08X\n", reg);   // expect 0x00000008

    clear_bit(&reg, 3);
    printf("After clear bit 3:  0x%08X\n", reg);   // expect 0x00000000

    toggle_bit(&reg, 5);
    printf("After toggle bit 5: 0x%08X\n", reg);   // expect 0x00000020

    printf("Check bit 5: %d\n", check_bit(&reg, 5)); // expect 1
    printf("Check bit 3: %d\n", check_bit(&reg, 3)); // expect 0

    return 0;
}