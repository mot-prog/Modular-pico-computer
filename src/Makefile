MCU         = atmega328p
F_CPU       = 16000000UL
PORT        = /dev/ttyACM0
BAUD        = 115200
PROGRAMMER  = arduino

CC          = avr-gcc
OBJCOPY     = avr-objcopy
AVRDUDE     = avrdude

CFLAGS      = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -Wextra -std=gnu99 -Icore -Idrivers -Iapp

BUILD_DIR   = build
TARGET      = $(BUILD_DIR)/os

SRCS        = main.c core/kernel.c drivers/gpio.c
OBJS        = $(SRCS:%.c=$(BUILD_DIR)/%.o)

all: $(TARGET).hex

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET).elf: $(OBJS)
	$(CC) -mmcu=$(MCU) $^ -o $@

$(TARGET).hex: $(TARGET).elf
	$(OBJCOPY) -O ihex -R .eeprom $< $@

upload: $(TARGET).hex
	$(AVRDUDE) -c $(PROGRAMMER) -p $(MCU) -P $(PORT) -b $(BAUD) -U flash:w:$<:i

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all upload clean
