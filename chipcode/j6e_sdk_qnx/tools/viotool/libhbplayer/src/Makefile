# output dir
OUT_DIR = ${MODULE_OUT_DIR}

.PHONY: build install clean

# lib version
HBPLAYER_VERSION_MAJOR := 1
HBPLAYER_VERSION_MINOR := 0
HBPLAYER_VERSION_PATCH := 1
HBPLAYER_VERSION = $(HBPLAYER_VERSION_MAJOR).$(HBPLAYER_VERSION_MINOR).$(HBPLAYER_VERSION_PATCH)

# lib target
LINKNAME = libhbplayer.so
LIB_NAME_A = libhbplayer.a
SONAME = $(LINKNAME).$(HBPLAYER_VERSION_MAJOR)
RELNAME = $(LINKNAME).$(HBPLAYER_VERSION)
H_FILE = $(wildcard ../include/*.h)

# target files
LIB_SO = ${OUT_DIR}/$(RELNAME)
LIB_A = ${OUT_DIR}/$(LIB_NAME_A)
LIB_SOV = $(OUT_DIR)/$(SONAME)
LIB_SOLINK = $(OUT_DIR)/$(LINKNAME)

# build target
OBJECT = $(LIB_SO) $(LIB_A) $(LIB_SOV) $(LIB_SOLINK)

# gen .autoconfig.mk by source
CONFIG_MK = ./.autoconfig.mk
-include $(CONFIG_MK)


# source files
HBPLAYER_IF_SRCS += $(wildcard ./server/src/socket/*.c) $(wildcard ./server/src/manager/*.c) $(wildcard ./server/src/*.c) $(wildcard ./server/sys/*.c)
HBPLAYER_EVENT_SRCS += ./libevent/buffer.c ./libevent/bufferevent.c \
					./libevent/bufferevent_filter.c ./libevent/bufferevent_pair.c \
					./libevent/bufferevent_ratelim.c ./libevent/bufferevent_sock.c \
					./libevent/event.c ./libevent/evmap.c ./libevent/evthread.c \
					./libevent/evutil.c ./libevent/evutil_rand.c ./libevent/http.c \
					./libevent/listener.c ./libevent/log.c ./libevent/signal.c \
					./libevent/strlcpy.c ./libevent/epoll.c ./libevent/epoll_sub.c \
					./libevent/evthread_pthread.c ./libevent/poll.c ./libevent/select.c

# sources to build
SRCS = $(HBPLAYER_IF_SRCS) $(HBPLAYER_EVENT_SRCS)

# build params
CFLAGS += -Wall -fPIC -Wno-array-parameter -Wno-pragmas
CXXFLAGS += -Wall -fPIC -levent_pthreads
CFLAGS_DYNAMIC += -fPIC -shared
# CFLAGS_STATIC += -rcs
LIBS += -lpthread -ldl
LIBS += -lcjson
ifneq ($(DEPLOY_ROOTFS_DEV_DIR),)
INCS += -I$(DEPLOY_ROOTFS_DEV_DIR)/usr/include/cjson
endif
INCS := -I. -I$(SRC_PATH)/include \
		-I$(SRC_PATH)/src/server/inc \
		-I$(SRC_PATH)/src/libevent \
		-I$(SRC_PATH)/src/libevent/include \
		-I$(SRC_PATH)/src/libevent/target/build/include \
		-I$(SRC_PATH)/src/libevent/compat \
		-I$(INCS)

# use libalog?
ifeq ($(LOG_USE_ALOG), y)
LIBS += -lalog
CFLAGS  += $(LOG_CFG)
endif

# CFLAGS += -Wno-unused-variable
# CFLAGS += -Wno-pointer-sign
# CFLAGS += -Wno-implicit-function-declaration
# CFLAGS += -Wno-unused-function

# gcov macro
# CFLAGS += ${GCOV_CFLAGS}
# LDFLAGS += ${GCOV_LDFLAGS}

# target macro
CFLAGS_THIS = -DVERSION=\"${HBPLAYER_VERSION}\"
CFLAGS_THIS += -DHBPLAYER_VERSION_MAJOR=$(HBPLAYER_VERSION_MAJOR) -DHBPLAYER_VERSION_MINOR=$(HBPLAYER_VERSION_MINOR)  -DHBPLAYER_VERSION_PATCH=$(HBPLAYER_VERSION_PATCH)

# build obj files
OBJS = $(patsubst ./%,${OUT_DIR}/%,$(SRCS:.c=.o))
OBJS_IGN = $(patsubst ./%,${OUT_DIR}/%,$(SRCS_IGN:.c=.o))

# output files for clean
OUTS = $(OBJECT)
OUTS += $(OBJS) $(OBJS_IGN)

# make
build: $(OBJECT) $(SUB_DIRS)

$(LIB_SO): $(OBJS)
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)$(CC) $(CFLAGS_DYNAMIC) $^ $(LDFLAGS) $(LIBS) -Wl,-soname,$(SONAME) -o $@

$(LIB_SOV): $(LIB_SO)
	$(Q)echo LN $@
	$(Q)ln -sf $(notdir $^) $@

$(LIB_SOLINK): $(LIB_SOV)
	$(Q)echo LN $@
	$(Q)ln -sf $(notdir $^) $@

$(LIB_A): $(OBJS)
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo AR $@
	$(Q)$(AR) $(CFLAGS_STATIC) $@ $^

${OUT_DIR}/%.o: ./%.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)$(CC) $(CFLAGS) $(CFLAGS_THIS) $(INCS) -c $< -o $@

clean: $(SUB_CLEAN)
	$(Q)echo CLEAN $(notdir $(OUTS))
	$(Q)rm -fr ${OUTS}

install: $(LIB_SO) $(SUB_INSTALL)
#对外的库、应用程序、头文件、配置等需要拷贝至deb目录，制作deb包
#动态库的软链接不要在编译输出目录创建，在安装目录deb中再创建，否则install会把软链接安装为实体文件
#各动态库，应用程序的所属组、权限模式、所有者请各owner考虑，install -g设定所属组，-m设定权限模式。-o设定所有者
#制作runtime包需要准备的文件, runtime包安装在板子上
ifeq ($(HB_PKG_LIBHBPLAYER_RUNTIME_DEB), y)
    # 动态库，*.so.1和*.so.1.0.1
	$(Q)echo INS RUN $(RELNAME) $(SONAME)
	$(Q)install -d ${MODULE_RUNTIME_DIR}/usr/hobot/lib/
	$(Q)install $(LIB_SO) ${MODULE_RUNTIME_DIR}/usr/hobot/lib/
	$(Q)ln -srf ${MODULE_RUNTIME_DIR}/usr/hobot/lib/$(RELNAME) \
		${MODULE_RUNTIME_DIR}/usr/hobot/lib/$(SONAME)
    # 服务程序
    # 配置文件/帮助文件
else
	$(Q)echo "not true HB_PKG_LIBHBPLAYER_RUNTIME_DEB"
endif
#制作dev包需要准备的文件，dev包安装在host主机上
ifeq ($(HB_PKG_LIBHBPLAYER_DEV_DEB), y) #制作runtime包需要准备的文件
    # 动态库，*.so.1 *.so.1.0.1和*.so
	$(Q)echo INS DEV $(RELNAME) $(SONAME) $(LINKNAME)
	$(Q)install -d ${MODULE_DEV_DIR}/usr/hobot/lib/
	$(Q)install $(LIB_SO) ${MODULE_DEV_DIR}/usr/hobot/lib/
	$(Q)ln -srf ${MODULE_DEV_DIR}/usr/hobot/lib/$(RELNAME) \
		${MODULE_DEV_DIR}/usr/hobot/lib/$(SONAME)
	$(Q)ln -srf ${MODULE_DEV_DIR}/usr/hobot/lib/$(RELNAME) \
		${MODULE_DEV_DIR}/usr/hobot/lib/$(LINKNAME)
    # 静态库
	$(Q)echo INS DEV $(LIB_NAME_A)
	$(Q)install -d ${MODULE_DEV_DIR}/usr/hobot/lib/
	$(Q)install $(LIB_A) ${MODULE_DEV_DIR}/usr/hobot/lib/
    # 头文件
	$(Q)echo INS DEV $(nodir $(H_FILE))
	$(Q)install -d ${MODULE_DEV_DIR}/usr/hobot/include/
	$(Q)install ${H_FILE} ${MODULE_DEV_DIR}/usr/hobot/include/
    # sample
else
	$(Q)echo "not true HB_PKG_LIBHBPLAYER_DEV_DEB"
endif
	@if [ -n "${OUTPUT_HBROOTFS_DIR}" ]; then \
		echo INS RFS $(notdir $(LIB_SO)); \
		mkdir -p ${OUTPUT_HBROOTFS_DIR}/usr/lib/; \
		mkdir -p ${OUTPUT_HBROOTFS_DIR}/include/; \
		ln -srf $(LIB_SO) ${OUTPUT_HBROOTFS_DIR}/usr/lib/${LINKNAME}; \
		ln -srf $(LIB_SO) ${OUTPUT_HBROOTFS_DIR}/usr/lib/${SONAME}; \
		echo INS RFS $(notdir $(H_FILE)); \
		$(foreach name,$(H_FILE), \
			ln -srf ${SRC_PATH}/include/$(name) ${OUTPUT_HBROOTFS_DIR}/include/$(name); \
		) \
	fi \
