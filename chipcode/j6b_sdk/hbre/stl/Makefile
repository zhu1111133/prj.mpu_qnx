ifneq ($(KERNEL_VER),)
include Makefile.in

.PHONY: all clean deb
all: build install deb

build:
	$(Q)$(MAKE)	build	-C	mmc_stl/
	$(Q)$(MAKE)	build	-C	vdsp_stl/
	$(Q)$(MAKE)	build	-C	mailbox_stl/
	$(Q)$(MAKE)	build	-C	hwspinlock_stl/
	$(Q)$(MAKE)	build	-C	mdma_stl/
	$(Q)$(MAKE)	build	-C	eth_stl/
	$(Q)$(MAKE)	build	-C	pinctrl_stl/
	$(Q)$(MAKE)	build	-C	xpcs_stl/
	$(Q)$(MAKE)	build	-C	gpio_stl/

install:
	$(Q)$(MAKE)	install	-C	mmc_stl/
	$(Q)$(MAKE)	install	-C	vdsp_stl/
	$(Q)$(MAKE)	install	-C	mailbox_stl/
	$(Q)$(MAKE)	install	-C	hwspinlock_stl/
	$(Q)$(MAKE)	install	-C	mdma_stl/
	$(Q)$(MAKE)	install	-C	eth_stl/
	$(Q)$(MAKE)	install	-C	pinctrl_stl/
	$(Q)$(MAKE)	install	-C	xpcs_stl/
	$(Q)$(MAKE)	install	-C	gpio_stl/

clean:
	$(Q)$(MAKE)	clean	-C	mmc_stl/
	$(Q)$(MAKE)	clean	-C	vdsp_stl/
	$(Q)$(MAKE)	clean	-C	mailbox_stl/
	$(Q)$(MAKE)	clean	-C	hwspinlock_stl/
	$(Q)$(MAKE)	clean	-C	mdma_stl/
	$(Q)$(MAKE)	clean	-C	eth_stl/
	$(Q)$(MAKE)	clean	-C	pinctrl_stl/
	$(Q)$(MAKE)	clean	-C	xpcs_stl/
	$(Q)$(MAKE)	clean	-C	gpio_stl/
	rm -rf ${MODULE_OUT_DIR}/*

ifneq (${MODULE_OUT_DIR},)
	$(Q)rm -rf ${MODULE_OUT_DIR}/*
endif

else
#qnx
LIST=HBRE_STL
ifdef J6B
HBRE_STLLIST=mmc_stl mailbox_stl hwspinlock_stl gpio_stl vdsp_stl eth_stl mdma_stl
endif
ifdef J6E
HBRE_STLLIST=mmc_stl mailbox_stl hwspinlock_stl gpio_stl vdsp_stl eth_stl xpcs_stl
endif
include recurse.mk
endif
