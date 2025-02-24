OUT_DIR = ${MODULE_OUT_DIR}/test/lib

SRCS = $(wildcard ./*.c)
OBJS = $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, ${SRCS}))		#定义对应源码c文件的.o文件

LDFLAGS := -L${OUTPUT_HBROOTFS_DIR}/usr/lib/
LIBS += -lsecure_storage -lcrypto -lalog

INCS += -I../../include
INCS += -I${HR_TOP_DIR}/${HB_PKG_SECURE_STORAGE_PATH}/include -I${HR_TOP_DIR}/${HB_PKG_SECURE_STORAGE_PATH}/include/optee

CFLAGS += -g

ifneq ($(QEMU),)
	CFLAGS += -DQEMU_ENV=10
endif

LIB_A = ${OUT_DIR}/libengine_test.a

.PHONY: all clean
all: $(LIB_A)

$(LIB_A): $(OBJS)
	@mkdir -p $(abspath $(dir $@))
	$(Q)@echo AR $@
	$(Q)$(AR) $(CFLAGS_STATIC) $@ $^

${OUT_DIR}/%.o: %.c
	@mkdir -p $(abspath $(dir $@))
	@echo CC $@
	@$(CC) $(CFLAGS) $(INCS) -c $< $(LDFLAGS) $(LIBS) -o $@

clean:
	rm -f $(OBJS) $(LIB_A)