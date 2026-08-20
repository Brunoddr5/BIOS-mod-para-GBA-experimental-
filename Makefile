PREFIX ?= arm-none-eabi
CC := $(PREFIX)-gcc
OBJCOPY := $(PREFIX)-objcopy

CFLAGS := -mcpu=arm7tdmi -marm -mthumb-interwork -O2 -ffreestanding -fno-builtin -Wall -Wextra
LDFLAGS := -T src/gba.ld -nostdlib -Wl,--gc-sections

BUILD := build
ELF := $(BUILD)/chick_boot.elf
BIN := $(BUILD)/chick_boot.bin

all: $(BIN)

$(BUILD):
	mkdir -p $(BUILD)

$(ELF): src/start.s src/main.c src/gba.ld | $(BUILD)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ src/start.s src/main.c

$(BIN): $(ELF)
	$(OBJCOPY) -O binary $< $@

clean:
	rm -rf $(BUILD)

.PHONY: all clean
