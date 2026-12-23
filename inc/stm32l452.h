#include <inttypes.h>
#include <stdbool.h>

struct gpio {
	volatile uint32_t MODER, OTYPER, OSPEEDR, PUPDR, IDR, ODR, BSRR, LCKR, AFR[2], BRR;
};

enum {
	GPIO_MODE_INPUT,
	GPIO_MODE_OUTPUT,
	GPIO_MODE_AF,
	GPIO_MODE_ANALOG
};

#define GPIOA ((struct gpio *) 0x48000000)
#define GPIOB ((struct gpio *) 0x48000400)
#define GPIOC ((struct gpio *) 0x48000800)
#define GPIOD ((struct gpio *) 0x48000c00)
#define GPIOE ((struct gpio *) 0x48001000)
#define GPIOH ((struct gpio *) 0x48001c00)

static inline void gpio_set_mode(struct gpio *gpio, uint8_t pin, uint8_t mode) {
	// clear current target pin bits
	gpio->MODER &= ~(0b11 << (pin << 1));
	// set target pin bits to desired setting
	gpio->MODER |= (mode << (pin << 1));
}

static inline void gpio_write(struct gpio *gpio, uint8_t pin, bool val) {
	gpio->BSRR = (1U << pin) << (val ? 0 : 16);
}

struct rcc {
	volatile uint32_t CR, ICSCR, CFGR, PLLCFGR, PLLSAI1CFGR, RESERVED1, 
			 CIER, CIFR, CICR, RESERVED2, AHB1RSTR, AHB2RSTR, AHB3RSTR, 
			 RESERVED3, APB1RSTR1, APB1RSTR2, APB2RSTR, RESERVED4, AHB1ENR, 
			 AHB2ENR, AHB3ENR, RESERVED5, APB1ENR1, APB1ENR2, APB2ENR, 
			 RESERVED6, AHB1SMENR, AHB2SMENR, AHB3SMENR, RESERVED7, 
			 APB1SMENR1, APB1SMENR2, APB2SMENR, RESERVED8, CCIPR, RESERVED9, 
			 BDCR, CSR, CRRCR, CCIPR2;
};

#define RCC ((struct rcc *) 0x40021000)
