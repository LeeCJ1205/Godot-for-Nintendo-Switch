#---------------------------------------------------------------------------------
# Nintendo Switch launcher NRO Makefile
#---------------------------------------------------------------------------------
ifeq ($(strip $(DEVKITPRO)),)
  DEVKITPRO := /opt/devkitpro
endif
export DEVKITPRO := $(DEVKITPRO)
DEVKITA64 := $(DEVKITPRO)/devkitA64
LIBNX := $(DEVKITPRO)/libnx

TOPDIR := $(CURDIR)
SOURCES := src/main.c
OBJS := $(SOURCES:.c=.o)
TARGET := tshd2d_launcher
BUILD := build

export PATH := $(DEVKITA64)/bin:$(PATH)

CC := $(DEVKITA64)/bin/aarch64-none-elf-gcc
OBJCOPY := $(DEVKITA64)/bin/aarch64-none-elf-objcopy

CFLAGS := -O2 -fPIE -ffunction-sections -fdata-sections \
          -Wall -Wextra -Wno-unused-parameter \
          -I$(LIBNX)/include -D__SWITCH__ -std=gnu11
LDFLAGS := -specs=$(LIBNX)/switch.specs -L$(LIBNX)/lib -pie -Wl,--gc-sections
LIBS := -lnx

.PHONY: all clean
all: $(TARGET).nro

$(TARGET).nro: $(BUILD)/$(TARGET).elf
	@echo "  -> NRO $@"
	@$(OBJCOPY) -S -O binary $< $@

$(BUILD)/$(TARGET).elf: $(OBJS)
	@echo "  -> ELF $@"
	@mkdir -p $(BUILD)
	@$(CC) $(LDFLAGS) -o $@ $^ $(LIBS)

%.o: %.c
	@echo "  -> CC $<"
	@$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -rf $(BUILD) $(TARGET).nro $(OBJS)
