#---------------------------------------------------------------------------------
# Nintendo Switch launcher NRO Makefile
#---------------------------------------------------------------------------------
.SUFFIXES:
ifeq ($(strip $(DEVKITPRO)),)
$(error "DEVKITPRO is not set. Use the devkitpro/devkita64 docker image.")
endif

TOPDIR := $(CURDIR)
SOURCES := src/main.c
OBJS := $(SOURCES:.c=.o)
TARGET := tshd2d_launcher
BUILD := build

CFLAGS := -g -O2 -ffunction-sections -fdata-sections \
          -Wall -Wextra -Wno-unused-parameter \
          -I$(LIBNX)/include -D__SWITCH__ -std=gnu11
LDFLAGS := -specs=$(LIBNX)/switch.specs -g -Wl,--gc-sections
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
