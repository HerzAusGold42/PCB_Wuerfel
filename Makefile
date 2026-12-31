TARGET  = main
SRCS   := $(shell find -name '*.c')
FILES   = $(SRCS:%.c=%)
MCU     = attiny1616
PROGC	= t1616
CC      = avr-gcc
#TOOL    = atmelice_updi
TOOL    = serialupdi -P /dev/ttyUSB0

BUILDDIR = Builds

DEFINES = -DF_CPU=3350000UL

DFP     ?= ~/avr-packs/ATtiny_DFP
 
CFLAGS  = -mmcu=$(MCU) -O2 -Wall -Wpedantic $(DEFINES) -std=c99 -ffunction-sections -fdata-sections \
		  -B "$(DFP)/gcc/dev/$(MCU)" -I "$(DFP)/include"
LDFLAGS = -mmcu=$(MCU) -Wl,--gc-sections \
		  -B "$(DFP)/gcc/dev/$(MCU)"

LDFILES = $(foreach FILE,$(FILES),$(BUILDDIR)/$(FILE).o)

all: clean $(BUILDDIR)/$(TARGET).elf

$(BUILDDIR)/%.o: %.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $(BUILDDIR)/$*.o

$(BUILDDIR)/$(TARGET).elf: $(LDFILES)
	mkdir -p $(dir $@)
	$(CC) $(LDFLAGS) $(LDFILES) -o $(BUILDDIR)/$(TARGET).elf

$(BUILDDIR)/$(TARGET).hex : $(BUILDDIR)/$(TARGET).elf
	 avr-objcopy -j .data -j .text -O ihex $< $@

fuse: 
	avrdude -p $(PROGC) -c $(TOOL) -U lfuse:w:0xE8:m -U hfuse:w:0xD1:m

load: $(BUILDDIR)/$(TARGET).hex
	avrdude -p $(PROGC) -c $(TOOL) -U flash:w:$(BUILDDIR)/$(TARGET).hex -v -B 4MHz

program: clean load

reset:
	avrdude -p $(PROGC) -c $(TOOL)
	
size: $(BUILDDIR)/$(TARGET).elf
	avr-size -C --mcu=$(MCU) $(BUILDDIR)/$(TARGET).elf

.PHONY=clean
clean:
	rm -rf $(BUILDDIR)


#Fuse m1284p external Osz. Long startuptime
#  avrdude -c usbasp-clone -p m1284p -U lfuse:w:0xff:m -U hfuse:w:0xd9:m -U efuse:w:0xff:m

#Fuse m1284p internal Osz. Long startuptime
#  avrdude -c usbasp-clone -p m1284p -U lfuse:w:0xe2:m -U hfuse:w:0xd9:m -U efuse:w:0xff:m


