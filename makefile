CC=avr-gcc
OBJCOPY=avr-objcopy

CFLAGS=-Os -DF_CPU=16000000UL -mmcu=atmega328p -Wl,-u,vfprintf -lprintf_flt -lm
PORT=/dev/ttyACM0

main.hex: main.elf
	${OBJCOPY} -O ihex main.elf main.hex
main.elf: main.o
	${CC} -mmcu=atmega328p -Wl,-u,vfprintf -lprintf_flt -lm -o main.elf main.o
main.o: main.c
	${CC} ${CFLAGS} -c main.c
flash: main.hex
	avrdude -c arduino -p atmega328p -P ${PORT} -b 115200 -U flash:w:main.hex
clean:
	rm main.o main.elf main.hex
