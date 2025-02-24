include Makefile.in

.PHONY: all install

OBJECT := cpu.sh
OBJECT += cpu_press.sh
OBJECT += stl.sh
OBJECT += sbist.sh
OBJECT += hb_a78_sbist.ko

STRESS := stress

all: install

install:
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S17_SOC_System/S17E02_CPU/script/
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S17_SOC_System/S17E02_CPU/script/
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S17_SOC_System/S17E02_CPU/
	install -m 0755 $(STRESS) ${TEST_INSTALL_DIR}/testcase/S17_SOC_System/S17E02_CPU/

clean:

