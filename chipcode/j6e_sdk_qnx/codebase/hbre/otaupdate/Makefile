ifneq ($(KERNEL_VER),)
    include Makefile.lnx
    CFLAGS  += -DKERNEL_VER
    $(info KERNEL_VER is defined)
else
    include Makefile.qnx
endif