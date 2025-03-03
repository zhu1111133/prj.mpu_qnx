
CC = $(CROSS_COMPILE)gcc
LD = $(CROSS_COMPILE)ld
objcopy =$(CROSS_COMPILE)objcopy
 
.PHONY: all

ifneq ($(MSB), )
CFLAG += -D MSB=$(MSB) 
endif

ifneq ($(LSB), )
CFLAG += -D LSB=$(LSB) 
endif

all: brdid_layout.elf
  
brdid_layout.elf: brdid_layout.lds brdid_layout.o
	$(LD) brdid_layout.o -T brdid_layout.lds -o brdid_layout.elf -Map boardid_layout.map
	$(objcopy) -O binary brdid_layout.elf brdid_layout_$(LSB)_$(MSB).bin
 
brdid_layout.o:brdid_layout.c
	$(CC) -c brdid_layout.c $(CFLAG) -o brdid_layout.o
 
.PHONY: clean
clean:
	rm -f  *.bin *.map *.elf *.o
