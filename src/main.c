#include "stm32l452.h"
#include "main.h"

void init(void);

int main(void) {
	init(); 
	systick_init(4000000 / 1000);

	for (;;) {
		gpio_toggle(GPIOA, 5);
		delay(1000);
	}
	return 0;
}

inline void init(void) {
	RCC->AHB2ENR |= (1U << 0);
	gpio_set_mode(GPIOA, 5, GPIO_MODE_OUTPUT);
}
