ifdef KERNEL_VER
OUT_DIR = ${MODULE_OUT_DIR}/unittest
CUR_SOURCE=$(filter-out run_stl_service_qnx.c, $(wildcard *.c))
CUR_OBJS=$(addprefix ${OUT_DIR}/,${patsubst %.c, %.o, $(CUR_SOURCE)})
ROOT_DIR?=..

INCS_ORI += -I$(ROOT_DIR)/inc/ -I$(shell pwd)/../../testlib/inc -I$(shell pwd)/../../diaglib/include -I${SRC_HBRE_DIR}/liblog/include
INCS := -I${SRC_PATH}/include ${INCS}
INCS += $(filter-out diag_lib.h,$(INCS_ORI)) -I${SRC_HBRE_DIR}/include/ -I${MODULE_OUT_DIR}/stl_service/src
CFLAGS += -DSUBSYS_NAME=fusa
LDFLAGS := -L$(OUT_DIR)/../src/ ${LDFLAGS}
LDFLAGS += -L$(OUT_DIR)/../../diaglib/src/ -L${TARGET_TMPROOTFS_DIR}/lib/
LIBS += -lstlservice -ldiaglib -lalog -lrt -pthread
CFLAGS += ${CFLAGS_EXEC}

NAME=stl_service
TARGET= $(OUT_DIR)/stl_service

.PHONY: all install build clean deb
all: build install deb

build :$(TARGET)
$(TARGET): $(CUR_OBJS)
	@mkdir -p ${OUT_DIR}/
	@echo CC $@
	@$(CC) -o $@ $(CUR_OBJS) $(CFLAGS) $(LDFLAGS) $(LIBS)

${OUT_DIR}/%.o:%.c
	@mkdir -p ${OUT_DIR}/
	@echo CC $@
	@$(CC) $(CFLAGS) -c $^ -o $@ $(INCS)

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
endif
