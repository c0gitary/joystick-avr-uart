CFWARN = -Wall -Wextra
CFOPT = -O3
CFDEFS = -DF_CPU=16000000UL -DBAUD=9600
CFLAGS = -mmcu=atmega328pb $(CFDEFS) $(CFWARN) $(CFOPT)

__PROJECT__ = rxr
__MCU__ = m328pb
__PROGRAMMER__ = usbasp
__TARGET__ = $(__PROJECT__).hex
__ELF__ = $(__PROJECT__).elf
__SRC__ = rx.c uart.c packet.c pwm.c motor.c twi.c matrix_8x8.c ledline.c
__OBJ__ = $(__SRC__:.c=.o)

all: clean $(__TARGET__)

$(__TARGET__): $(__ELF__)
	avr-objcopy -O ihex -R .eeprom $(__ELF__) $(__TARGET__)

$(__ELF__): $(__OBJ__)
	avr-gcc $(CFLAGS) -o $(__ELF__) $(__OBJ__) -lm

%.o: %.c
	avr-gcc $(CFLAGS) -c $< -o $@

flash: $(__TARGET__)
	avrdude -p $(__MCU__) -c $(__PROGRAMMER__) -U flash:w:$(__TARGET__)

clean:
	rm -f $(__OBJ__) $(__TARGET__) $(__ELF__)

.PHONY: clean flash all
