#include "main.h"
#include "stm32l452.h"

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
__attribute__((section(".vectors"))) 
void (*const tab[16 + 85])(void) = {
	_estack, reset_handler, 0, 0, 0, 0, 0, 0, 0, 0, 0,0 , 0, 0, 0, SysTick_Handler
};
