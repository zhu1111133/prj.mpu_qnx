include Makefile.isp_config
ifneq (${SRC_DEVICE_COMMON_DIR},)
include ${SRC_DEVICE_COMMON_DIR}/Makefile
else ifneq (${SRC_BUILD_DIR},)
include  ${SRC_BUILD_DIR}/core/Makefile
endif

ifeq (${BUILD_OUTPUT_PATH},)
export BUILD_OUTPUT_PATH=$(shell pwd)
endif

CFLAGS += -fPIC -Wno-missing-braces -shared -lrt -ldl -pthread

#CROSS_COMPILE=/home/ie-e/tools/gcc-linaro-6.5.0-2018.12-x86_64_aarch64-linux-gnu/bin/aarch64-linux-gnu-
#CC=$(CROSS_COMPILE)gcc
J2CS_IN1 = $(shell ls *_dynamic.json) # switch from wildcard to shell as files only exist are downloading

J2CS_IN2 = $(J2CS_IN1)
J2CS_IN2 := $(subst _calib0,,$(J2CS_IN2))
J2CS_IN2 := $(subst _calib1,,$(J2CS_IN2))
J2CS_IN2 := $(subst _calib2,,$(J2CS_IN2))
J2CS_IN2 := $(subst _calib3,,$(J2CS_IN2))
J2CS_IN2 := $(subst _calib,,$(J2CS_IN2))
$(warning $(J2CS_IN2))
J2CS = $(sort $(J2CS_IN2))
$(warning $(J2CS))

CSOURCE = $(subst _dynamic.json,_calibration.c,$(J2CS))
LNAME = $(subst _dynamic.json,,$(J2CS))
LIB_OBJECT_LIB = $(addsuffix .so,$(addprefix ${BUILD_OUTPUT_PATH}/lib_,$(LNAME)))
.PRECIOUS: %.c

LIBS += -lpthread -lm

OBJS = $(addprefix $(BUILD_OUTPUT_PATH)/,$(subst .c,.o,$(CSOURCE)))

.PHONY: all all_32 clean
all all_32:$(LIB_OBJECT_LIB) $(LIB_OBJECT_MD5)
	@tname=$(shell date +%Y%m%d_%H%M)_lib.tar.gz; echo "GEN $${tname}"; rm -fr $${tname}; tar -zcf $${tname} --exclude='*_lib.tar.gz' *

%.c:
	@echo GEN $@
	@./j2cf -n "$(subst _calibration.c,,$@)"

$(BUILD_OUTPUT_PATH)/%.o:%.c
	@echo $(CC) $(notdir $@)
	@$(CC) $(CFLAGS) $(INCS) -c $< $(LDFLAGS) $(LIBS) -o $@

$(LIB_OBJECT_LIB):$(OBJS)
	echo ${BUILD_OUTPUT_PATH}
	echo ${LIB_OBJECT_LIB}
	#$(CC) $(CFLAGS_DYNAMIC) -o $@ $(addprefix ${BUILD_OUTPUT_PATH}, $(subst .so,_calibration.o,$(subst lib_,,$(subst ${BUILD_OUTPUT_PATH},,$@))))
	$(CC) $(CFLAGS) -o $@ $(addprefix ${BUILD_OUTPUT_PATH}, $(subst .so,_calibration.o,$(subst lib_,,$(subst ${BUILD_OUTPUT_PATH},,$@))))

#md5sum $^ |sed -e 's/\/.*\///' > $@

clean:
	@echo CL $(notdir $(LIB_OBJECT_LIB) $(OBJS)) *.so.* *.c *.tar.gz
	@rm -rf $(LIB_OBJECT_LIB) $(OBJS)
	@rm -rf ${BUILD_OUTPUT_PATH}/*.so.*
	@rm -rf ${BUILD_OUTPUT_PATH}/*.c
	@rm -rf ${BUILD_OUTPUT_PATH}/*.tar.gz
