cfwarn = -Wall -Wstrict-prototypes -Wl,--gc-sections -Wl,--relax
cftun = -funsigned-char -funsigned-bitfields -fpack-struct -fshort-enums -ffunction-sections -fdata-sections
cfopt = -O3 -lm -lprintf_flt

all: clean main.hex

main.hex: main.c
	avr-gcc -std=gnu99 $(cfopt) $(cftun) $(cfwarn) -mmcu=atmega328pb -DF_CPU=16000000 -DBAUD=9600 main.c -o main.obj
	avr-objcopy -O ihex main.obj main.hex

flash:
	avrdude -p m328pb -c usbasp -b 115200 -U flash:w:main.hex

clean:
	del .\main.hex
	del .\main.obj