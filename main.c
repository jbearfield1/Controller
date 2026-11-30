#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>
#include <stdio.h>

#define BAUD_RATE 9600UL

// configures usart for debugging
void uart_config(void);
// configures all the pins needed for the joystick
void joystick_setup(void);
// returns 1 if joystick pressed, 0 if not
uint8_t joystick_pressed(void);
// returns joystick x position from -1.0 to 1.0
float get_joystick_x(void);
// returns joystick y position from -1.0 to 1.0
float get_joystick_y(void);
// writes the given character to the given stream
static int uart_putchar(char c, FILE *stream);

// sets up custom stdout for serial prints
static FILE mystdout = FDEV_SETUP_STREAM(uart_putchar, NULL, _FDEV_SETUP_WRITE);

int main(void) {
	// setup
	joystick_setup();
	uart_config();

	// redirects stdout to custom stream
	stdout = &mystdout;

	// main loop
	while (1) {
		if (joystick_pressed()) {
			PORTB |= (1 << PORTB5); // turn LED on
			printf("Joystick Pressed\n");
		} else {
			PORTB &= ~(1 << PORTB5); // turn LED off
		}
		printf("Joystick Pos: (%f,%f)\n", get_joystick_x(), get_joystick_y());
		_delay_ms(50);
	}
	return 0;
}

void uart_config(void) {
	UBRR0 = (F_CPU / (16 * BAUD_RATE)) - 1;
	UCSR0B |= (1 << TXEN0);
	UCSR0C |= (0 << UCSZ02) | (1 << UCSZ01) | (1 << UCSZ00);
}

static int uart_putchar(char c, FILE *stream) {
	if (c == '\n')
		uart_putchar('\r', stream);
	loop_until_bit_is_set(UCSR0A, UDRE0);
	UDR0 = c;
	return 0;
}

void joystick_setup(void) {
	// set pin 13 (PB5) as output
	DDRB |= (1 << DDB5);
	// set pin 2 (PD2) as input and enable pullup resistor
	DDRD &= ~(1 << DDD2);
	PORTD |= (1 << PORTD2);
	// set pins A0 and A1 as inputs
	DDRC &= ~((1 << DDC0) | (1 << DDC1));

	// setup analog
	// disables digital inputs on A0 and A1
	DIDR0 |= (1 << ADC0D) | (1 << ADC1D);
	// sets sampling rate to 125 MHz
	ADCSRA |= (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
	// sets reference voltage of ADC to 5V
	ADMUX |= (1 << REFS0);
	// uses left alignment to just read upper bits
	ADMUX |= (1 << ADLAR);
	// enables ADC
	ADCSRA |= (1 << ADEN);
	// sends dummy read to ADC to prime
	ADCSRA |= (1 << ADSC);
	loop_until_bit_is_clear(ADCSRA, ADSC);
}

uint8_t joystick_pressed(void) {
	return !(PIND & (1 << PIND2));
}

float get_joystick_x(void) {
	// sets analog pin to be read
	ADMUX &= 0xF0;
	ADMUX |= 1;
	// starts conversion and waits until ready to read
	ADCSRA |= (1 << ADSC);
	loop_until_bit_is_clear(ADCSRA, ADSC);
	// converts read to float on [-1.0,1.0]
	return (float) (ADCH - 128) / 128.0f;
	//return (float) (ADC - 32768) / 32768.0f;
}

// using this one
float get_joystick_y(void) {
	// sets analog pin to be read
	ADMUX &= 0xF0;
	ADMUX |= 0;
	// starts conversion and waits until ready to read
	ADCSRA |= (1 << ADSC);
	loop_until_bit_is_clear(ADCSRA, ADSC);
	// converts read to float on [-1.0,1.0]
	return (float) (ADCH - 128) / 128.0f;
	//return (float) (ADC - 32768) / 32768.0f;
	//return (float) ((ADCL | (ADCH << 2)) - 512) / 512.0f;
}
