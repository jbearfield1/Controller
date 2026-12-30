#include "stm32l452.h"
#include "main.h"

void init(void);
void usb_init(void);

int main(void) {
	init(); 
	// 4MHz frequency / 1000 --> increment s_ticks every 1 ms
	systick_init(4000000 / 1000);

	// main loop
	for (;;) {
		gpio_toggle(GPIOA, 5);
		delay(1000);
	}
	return 0;
}

inline void init(void) {
	// enables GPIOA clock
	RCC->AHB2ENR |= BIT(0);
	// sets pin A5 as an output
	gpio_set_mode(GPIOA, 5, GPIO_MODE_OUTPUT);
}

inline void usb_init(void) {
	USB->CNTR &= ~(BIT(1));
	delay(1000);
	USB->CNTR &= ~(BIT(0));
	USB->ISTR = 0;
}
