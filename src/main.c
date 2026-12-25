#include "stm32l452.h"

void init(void);

int main(void) {
	init(); 

	for (;;) {
		gpio_write(GPIOA, 5, true);
		for (volatile int i = 99999; i > 0; --i)
			asm("");
		gpio_write(GPIOA, 5, false);
		for (volatile int i = 99999; i > 0; --i)
			asm("");
	}
	return 0;
}

inline void init(void) {
	RCC->AHB2ENR |= (1U << 0);
	gpio_set_mode(GPIOA, 5, GPIO_MODE_OUTPUT);
}

// startup code
__attribute__((noreturn))
void reset_handler(void) {
	extern long _sbss, _ebss, _sdata, _edata, _sidata;
	for (long *dst = &_sbss; dst < &_ebss; dst++) *dst = 0;
	for (long *dst = &_sdata, *src = &_sidata; dst < &_edata;) *dst++ = *src++;
	main();
	for (;;) (void) 0; // infinite loop
}

extern void _estack(void); // defined in link.ld

// 16 arm standard and 85 stm32-specific handlers
__attribute__((section(".vectors"), used, aligned(512))) 
const uint32_t tab[16 + 85] = {
	(uint32_t)_estack, (uint32_t)reset_handler
};
