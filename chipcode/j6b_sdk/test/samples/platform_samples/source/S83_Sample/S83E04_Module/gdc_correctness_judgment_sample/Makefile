ifneq ($(KERNEL_VER),)
.PHONY: install clean
install:
	./lnx_build.sh all
clean:
	./lnx_build.sh clean
else
	include Makefile.qnx
endif
