#---------------------------------------------------------------------------------
# Nintendo Switch launcher NRO (devkitPro switch_rules for toolchain definitions)
#---------------------------------------------------------------------------------
.SUFFIXES:
ifeq ($(strip $(DEVKITPRO)),)
$(error "Please set DEVKITPRO in your environment")
endif
TOPDIR ?= $(CURDIR)
include $(DEVKITPRO)/libnx/switch_rules

TARGET   := tshd2d_launcher
BUILD    := build
OBJS     := $(BUILD)/main.o

# ARCH must match libnx: -fPIE pairs with the -pie in switch.specs
ARCH := -march=armv8-a+crc+crypto -mtune=cortex-a57 -mtp=soft -fPIE
CC := $(DEVKITA64)/bin/aarch64-none-elf-gcc

CFLAGS   := -g -Wall -O2 -ffunction-sections $(ARCH) -I$(LIBNX)/include -D__SWITCH__ -std=gnu11
LDFLAGS  := -specs=$(LIBNX)/switch.specs -g $(ARCH) -L$(LIBNX)/lib
LIBS     := -lnx

.PHONY: all clean
all: $(TARGET).nro

$(TARGET).nro: $(BUILD)/$(TARGET).elf
	@echo "  -> NRO $@"
	@$(NRO) $< $@ $(NROFLAGS) --icon=$(LIBNX)/default_icon.jpg

$(BUILD)/$(TARGET).elf: $(OBJS)
	@echo "  -> ELF $@"
	@mkdir -p $(BUILD)
	@$(CC) $(LDFLAGS) -o $@ $^ $(LIBS)

$(BUILD)/main.o: src/main.c
	@echo "  -> CC $<"
	@mkdir -p $(BUILD)
	@$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -rf $(BUILD) $(TARGET).nro
