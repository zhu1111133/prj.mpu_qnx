ifdef KERNEL_VER
OUT_DIR = ${MODULE_OUT_DIR}/test_tool
CUR_SOURCE=${wildcard *.c}
CUR_OBJS=$(addprefix ${OUT_DIR}/,${patsubst %.c, %.o, $(CUR_SOURCE)})
ROOT_DIR?=..

INCS_ORI += -I$(ROOT_DIR)/inc/  -I$(OUT_DIR)/../../diaglib/include -I${SRC_HBRE_DIR}/liblog/include
INCS := -I${SRC_PATH}/include ${INCS} -I$(MODULE_OUT_DIR)/src/ -I${DEPLOY_ROOTFS_DEV_DIR}/usr/include
INCS += $(filter-out diag_lib.h,$(INCS_ORI)) -I${SRC_HBRE_DIR}/include/ -I$(MODULE_OUT_DIR)/src/ -I${OUTPUT_HBROOTFS_DIR}/../../../hbre/libipc/libipcfhal/include/
CFLAGS += -DSUBSYS_NAME=fusa
LDFLAGS := -L$(MODULE_OUT_DIR)/src/  ${LDFLAGS} -L${OUTPUT_HBROOTFS_DIR}/usr/lib
LDFLAGS += -L$(MODULE_OUT_DIR)/../diaglib/src/ -L ${TARGET_TMPROOTFS_DIR}/lib/
LIBS += -lpthread -lstlservice -ldiaglib -lalog -lrt -pthread
CFLAGS += ${CFLAGS_EXEC}

NAME=stl_service_tool
TARGET= $(OUT_DIR)/stl_service_tool

.PHONY: all install build clean deb
all: build install deb

build :$(TARGET)
$(TARGET): $(CUR_OBJS)
	@mkdir -p ${OUT_DIR}/
	@echo CC $@
	@${CC} -o $@ $(CUR_OBJS) $(CFLAGS) $(LDFLAGS) $(LIBS)

${OUT_DIR}/%.o:%.c
	@mkdir -p ${OUT_DIR}/
	@echo CC $@
	@${CC} $(CFLAGS) -c $^ -o $@ $(INCS)

install:
ifeq ($(HB_PKG_STL_SERVICE_RUNTIME_DEB), y)
	$(Q)install -d ${MODULE_RUNTIME_DIR}/usr/hobot/bin
	install $(TARGET) ${MODULE_RUNTIME_DIR}/usr/hobot/bin
endif

ifeq ($(HB_PKG_STL_SERVICE_DEV_DEB), y)
	$(Q)install -d ${MODULE_DEV_DIR}/usr/hobot/bin
	install $(TARGET) ${MODULE_DEV_DIR}/usr/hobot/bin

endif

	@if [ -n "${OUTPUT_HBROOTFS_DIR}" ]; then \
		mkdir -p ${OUTPUT_HBROOTFS_DIR}/usr/lib/; \
		mkdir -p ${OUTPUT_HBROOTFS_DIR}/usr/bin/; \
		mkdir -p ${OUTPUT_HBROOTFS_DIR}/include/android/; \
		ln -srf $(TARGET) ${OUTPUT_HBROOTFS_DIR}/usr/bin/$(NAME); \
	fi

clean:
	rm -rf $(TARGET)
	rm -rf $(CUR_OBJS)
else
include Makefile.qnx
endif