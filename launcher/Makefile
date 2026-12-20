# Nintendo Switch launcher NRO - hand-written libnx build
ifeq ($(strip $(DEVKITPRO)),)
  DEVKITPRO := /opt/devkitpro
endif
export DEVKITPRO
DEVKITA64 := $(DEVKITPRO)/devkitA64
LIBNX := $(DEVKITPRO)/libnx

TARGET := tshd2d_launcher
BUILD := build
SOURCES := src/main.c
OBJS := $(SOURCES:.c=.o)

export PATH := $(DEVKITA64)/bin:$(PATH)
CC := $(DEVKITA64)/bin/aarch64-none-elf-gcc
OBJCOPY := $(DEVKITA64)/bin/aarch64-none-elf-objcopy
ELF2NRO := $(DEVKITPRO)/tools/bin/elf2nro

# libnx NROs are non-PIE; avoid dynamic relocations in ro segment
CFLAGS := -O2 -fno-pie -ffunction-sections -fdata-sections \
          -Wall -Wextra -Wno-unused-parameter \
          -I$(LIBNX)/include -D__SWITCH__ -std=gnu11
LDFLAGS := -specs=$(LIBNX)/switch.specs -L$(LIBNX)/lib -no-pie -Wl,--gc-sections
LIBS := -lnx

.PHONY: all clean
all: $(TARGET).nro

$(TARGET).nro: $(BUILD)/$(TARGET).elf
	@echo "  -> NRO $@"
	@$(ELF2NRO) $< $@

$(BUILD)/$(TARGET).elf: $(OBJS)
	@echo "  -> ELF $@"
	@mkdir -p $(BUILD)
	@$(CC) $(LDFLAGS) -o $@ $^ $(LIBS)

%.o: %.c
	@echo "  -> CC $<"
	@$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -rf $(BUILD) $(TARGET).nro $(OBJS)
