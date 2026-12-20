# Nintendo Switch launcher NRO - uses libnx official switch_rules
ifeq ($(strip $(DEVKITPRO)),)
  DEVKITPRO := /opt/devkitpro
endif
export DEVKITPRO
include $(DEVKITPRO)/libnx/switch_rules

TARGET := tshd2d_launcher
BUILD := build
SOURCES := src/main.c
OBJS := $(SOURCES:.c=.o)

CFLAGS += -O2 -Wall -Wextra -Wno-unused-parameter -std=gnu11
LIBS := -lnx

.PHONY: all clean
all: $(TARGET).nro

$(TARGET).nro: $(BUILD)/$(TARGET).elf
	@echo "  -> NRO (elf2nro) $@"
	@$(NRO) $< $@

$(BUILD)/$(TARGET).elf: $(OBJS)
	@echo "  -> ELF $@"
	@mkdir -p $(BUILD)
	@$(CC) $(LDFLAGS) -o $@ $^ $(LIBS)

%.o: %.c
	@echo "  -> CC $<"
	@$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -rf $(BUILD) $(TARGET).nro $(OBJS)
