MCU?=atmega32u4
F_CPU?=16000000
PORT=$(wildcard /dev/cu.usbmodem*)
BAUD=115200

SRC:=
SRC+=$(wildcard src/*.c)
OBJ=${SRC:.c=.o}

default: transmitter

%.o: %.c
	avr-gcc -Os -DF_CPU=${F_CPU} -mmcu=${MCU} -c -o $@ $<

# a.hex: ${OBJ}
# 	avr-gcc -mmcu=${MCU} $^ -o a.out
# 	avr-objcopy -O ihex -R .eeprom a.out a.hex

.PHONY: transmitter
transmitter: src/transmitter.o src/m_usb.o
	avr-gcc -mmcu=${MCU} $^ -o transmitter.out
	avr-objcopy -O ihex -R .eeprom transmitter.out transmitter.hex
	avrdude -F -V -c avr109 -p ${MCU} -P ${PORT} -b ${BAUD} -U flash:w:transmitter.hex

.PHONY: detector
detector: src/detector.o src/m_usb.o
	avr-gcc -mmcu=${MCU} $^ -o detector.out
	avr-objcopy -O ihex -R .eeprom detector.out detector.hex
	avrdude -F -V -c avr109 -p ${MCU} -P ${PORT} -b ${BAUD} -U flash:w:detector.hex

# .PHONY: upload
# upload: a.hex
# 	avrdude -F -V -c avr109 -p ${MCU} -P ${PORT} -b ${BAUD} -U flash:w:a.hex

.PHONY:
serial:
	screen ${PORT} ${BAUD}
	# minicom -b ${BAUD} -D ${PORT}

.PHONY: clean
clean:
	rm -f ${OBJ}
	rm -f a.hex a.out
	rm -f transmitter.hex transmitter.out
	rm -f detector.hex detector.out
