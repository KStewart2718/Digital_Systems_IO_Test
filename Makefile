CC := arm-none-eabi-gcc
OBJCOPY := arm-none-eabi-objcopy
FLASH_ADDR := 0x08000000

C_SRCS := $(wildcard src/C/*.c)
ASM_SRCS := $(wildcard src/asm/*.s)

LINKER_SCRIPT := -T STM32F303RETx_FLASH.ld

CC_FLAGS = -mcpu=cortex-m4 -I inc -Wall -g 

BIN_NAME := DigiSys_IO_Test.elf
HEX_NAME := main.hex

build : bin/$(BIN_NAME)

flash : bin/$(HEX_NAME)
	st-flash --connect-under-reset --format=ihex write $< 

bin/$(BIN_NAME) : $(C_SRCS) $(ASM_SRCS)
	$(CC) $(CC_FLAGS) $^ $(LINKER_SCRIPT) -o $@

bin/$(HEX_NAME) : bin/$(BIN_NAME)
	$(OBJCOPY) --output-target=ihex $< $@ 