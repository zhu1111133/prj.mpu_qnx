#定义src目录的编译输出目录，如果是当前Makefile在src的子目录，例如src/aaa/Makefile，
#OUT_DIR = ${SUB_MODULE_OUT_DIR}/aaa 否则
OUT_DIR := ${MODULE_OUT_DIR}/utility
SUB_MODULE_OUT_DIR := $(OUT_DIR)

.PHONY:all install clean  #把构建的target定义在这里

all: install

build:
	$(Q)mkdir -p ${OUT_DIR}
	cp -f hrut* ${OUT_DIR}

clean:
	echo ${OUT_DIR}
	rm -rf ${OUT_DIR}/*.o $(OBJECT)

install:
	cp hrut_boardid hrut_socuid hrut_somstatus irq_stat ${HR_TOP_DIR}/install/aarch64le/bin/
