#定义src目录的编译输出目录，如果是当前Makefile在src的子目录，例如src/aaa/Makefile，
#OUT_DIR = ${SUB_MODULE_OUT_DIR}/aaa 否则
OUT_DIR := ${MODULE_OUT_DIR}/tee_engine
SUB_MODULE_OUT_DIR := $(OUT_DIR)

.PHONY: build install clean  #把构建的target定义在这里

LIB_VERSION_MAJOR := 1
LIB_VERSION_MINOR := 0
LIB_VERSION_PATCH := 0

LINKNAME := libtee_engine.so
SONAME := $(LINKNAME).$(LIB_VERSION_MAJOR)
RELNAME := $(SONAME).$(LIB_VERSION_MINOR).$(LIB_VERSION_PATCH)

SRCS     := $(wildcard ./src/*.c)                     #定义C/CPP源码变量
OBJS     := $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, ${SRCS})) #定义对应源码c文件的.o文件

# 如果有多个目标：
LIB_SO := ${OUT_DIR}/$(RELNAME)
OBJECT = $(LIB_SO)

CFLAGS += -Wall
CFLAGS_DYNAMIC := -fPIC -shared
CFLAGS_STATIC := -rcs
LDFLAGS := -L${MODULE_OUT_DIR}/hsm_crypto -L${DEPLOY_ROOTFS_DIR}/usr/hobot/lib/ ${LDFLAGS} #本项目编译输出目录放前面，防止去找out/hbrootfs下旧的库文件，注意前面是“等号”
INCS := -I./include -I../include -I../hsm_crypto/include -I../include/openssl $(INCS) #本地目录放前面，先找本地目录的头文件，防止本地修改了而out下没修改而到最后的编译问题，注意前面是“等号”
LIBS += -lhsm_crypto -lsecure_storage -lcrypto -lalog

ifneq ($(QEMU),)
CFLAGS += -DQEMU_ENV=10
endif

ifeq ($(HR_TARGET_MODE), "debug")
CFLAGS += -g
endif

build: ${OBJECT}

#上层Makefile对子目录工程有依赖的情况下，建议单独定义好规则，以确保依赖能够得到保证
# 动态库
$(LIB_SO): $(OBJS)
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo $(CC) $(CFLAGS_DYNAMIC) $(INCS) $^ $(LDFLAGS) $(LIBS) -Wl,-soname,$(SONAME) -o $@
	$(Q)$(CC) $(CFLAGS) $(CFLAGS_DYNAMIC) $(INCS) $^ $(LDFLAGS) $(LIBS) -Wl,-soname,$(SONAME) -o $@
	ln -rsf $@ ${OUT_DIR}/$(LINKNAME)

# 静态库
$(LIB_A): $(OBJS)
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo "$(AR) $(CFLAGS_STATIC) $@ $<"
	$(Q)$(AR) $(CFLAGS_STATIC) $@ $<

#编译中间.o文件，使用“-c”跳过ld环节，使用“$<”来使用第一个输入文件
${OUT_DIR}/%.o: %.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)${CC} $(CFLAGS) $(CFLAGS_DYNAMIC) $(INCS) -c $< -o $@


clean:
	echo ${OUT_DIR}
	rm -rf ${OUT_DIR}/*.o $(OBJECT)

install:
ifeq ($(HB_PKG_OPENSSL_ENGINE_RUNTIME_DEB), y)
	$(Q)install -d ${MODULE_RUNTIME_DIR}/usr/lib/aarch64-linux-gnu/
	install $(LIB_SO) -m 644 $${MODULE_RUNTIME_DIR}/usr/lib/aarch64-linux-gnu/
	ln -srf ${MODULE_RUNTIME_DIR}/usr/lib/aarch64-linux-gnu/$(RELNAME) \
		${MODULE_RUNTIME_DIR}/usr/lib/aarch64-linux-gnu/$(SONAME)
endif

ifeq ($(HB_PKG_OPENSSL_ENGINE_DEV_DEB), y)
	$(Q)install -d ${MODULE_DEV_DIR}/usr/lib/aarch64-linux-gnu/
	install $(LIB_SO) -m 644 ${MODULE_DEV_DIR}/usr/lib/aarch64-linux-gnu/
	ln -srf ${MODULE_DEV_DIR}/usr/lib/aarch64-linux-gnu/$(RELNAME) \
		${MODULE_DEV_DIR}/usr/lib/aarch64-linux-gnu/$(SONAME)
	ln -srf ${MODULE_DEV_DIR}/usr/lib/aarch64-linux-gnu/$(RELNAME) \
		${MODULE_DEV_DIR}/usr/lib/aarch64-linux-gnu/$(LINKNAME)

	$(Q)install -d ${MODULE_DEV_DIR}/usr/include/
	install ${SRC_PATH}/tee_engine/include/tee_engine.h ${MODULE_DEV_DIR}/usr/include/

    # sample
endif

	@if [ -n "${OUTPUT_HBROOTFS_DIR}" ]; then \
		ln -sf $(LIB_SO) ${OUTPUT_HBROOTFS_DIR}/usr/lib/${LINKNAME}; \
		ln -sf ${SRC_PATH}/tee_engine/include/tee_engine.h ${OUTPUT_HBROOTFS_DIR}/include/tee_engine.h; \
		mkdir -p ${DEPLOY_ROOTFS_DIR}/usr/lib/aarch64-linux-gnu/engines-1.1;			\
		cp -f ${OUTPUT_HBROOTFS_DIR}/usr/lib/$(LINKNAME) ${DEPLOY_ROOTFS_DIR}/usr/lib/aarch64-linux-gnu/engines-1.1/tee_engine.so; \
	fi \

