#include "stm32l452.h"

void init(void);

int main(void) {
	init(); 
	//// Read GPIOA MODER
	//volatile uint32_t before = GPIOA->MODER;
	//
	//// Attempt to configure PA5 as output
	//GPIOA->MODER &= ~(3U << 10);
	//GPIOA->MODER |=  (1U << 10);
	//
	//// Read it again
	//volatile uint32_t after = GPIOA->MODER;
	//
	//__asm volatile("bkpt #3");

	//// debugging code
	//volatile uint32_t clock_check = RCC->AHB2ENR;
	//__asm volatile("bkpt #0");

	//volatile uint32_t ahb2enr = *(volatile uint32_t *)0x4002104C;
	//volatile uint32_t *gpioa = (volatile uint32_t *)0x48000000;
    //volatile uint32_t moder   = gpioa[0];
    //volatile uint32_t otyper  = gpioa[1];
    //volatile uint32_t ospeedr = gpioa[2];
    //volatile uint32_t pupdr   = gpioa[3];
    //volatile uint32_t idr     = gpioa[4];
    //volatile uint32_t odr     = gpioa[5];

    //__asm volatile("bkpt #1");
	// end of debugging code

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
