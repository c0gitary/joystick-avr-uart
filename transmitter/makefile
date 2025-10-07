all: clean tx.hex

tx.hex: tx.asm
	avra tx.asm

flash:
	avrdude -p m328pb -c usbasp -U flash:w:tx.hex

clean:
	del .\tx.eep.hex
	del .\tx.hex
	del .\tx.obj