OUT_DIR = ${MODULE_OUT_DIR}/src/vio_interface

.PHONY: build install clean

VIO_LIB_VERSION_MAJOR := 1
VIO_LIB_VERSION_MINOR := 0
VIO_LIB_VERSION_PATCH := 0


LINKNAME = libvio.so
SONAME = $(LINKNAME).$(VIO_LIB_VERSION_MAJOR)
RELNAME = $(SONAME).$(VIO_LIB_VERSION_MINOR).$(VIO_LIB_VERSION_PATCH)
LIB_SO = ${OUT_DIR}/$(RELNAME)
H_FILE = hb_vio_interface.h


LDFLAGS := -L${SRC_PATH}/src/ ${LDFLAGS}
INCS := -I${SRC_PATH}/src/vio_interface -I${SRC_PATH}/src/include -I${SRC_PATH}/include ${INCS}
INCS += -I${SRC_PATH}/../libvpf/src/vpf
INCS += -I${SRC_PATH}/../libcam/include/
INCS += -I${SRC_PATH}/../libvpf/src/vpf/isp/include
INCS += -I${SRC_PATH}/../libvpf/src/vpf/pym
INCS += -I${SRC_PATH}/../libvpf/src/vpf/isp
INCS += -I${SRC_PATH}/../libvpf/src/vpf/gdc
INCS += -I${SRC_PATH}/../libvpf/src/vpf/vin
INCS += -I${SRC_PATH}/../libvpf/src/vpf/ynr
INCS += -I${SRC_PATH}/../libvpf/src/vpf/sth
INCS += -I${SRC_PATH}/../libvpf/src/vpf/idu
INCS += -I${SRC_PATH}/../libvpf/src/vpf/codec
INCS += -I${SRC_PATH}/../libvpf/src/vpf/utils
INCS += -I${SRC_PATH}/src/vio_interface/inc
INCS += -I${SRC_PATH}/src/vio_interface/vin
INCS += -I${SRC_PATH}/src/vio_interface/pym
INCS += -I${SRC_PATH}/src/vio_interface/gdc
INCS += -I${SRC_PATH}/src/vio_interface/ynr
INCS += -I${SRC_PATH}/src/vio_interface/isp
INCS += -I${SRC_PATH}/src/vio_interface/sth
INCS += -I${SRC_PATH}/src/vio_interface/utils
INCS += -I${SRC_PATH}/src/vio_interface
INCS += -I${SRC_PATH}/../include

LIBS += -ldl -lpthread
LIBS += -lvpf -lalog
LIBS += -lhbmem -lcam
LIBS += -lcjson
ifneq ($(DEPLOY_ROOTFS_DEV_DIR),)
INCS += -I$(DEPLOY_ROOTFS_DEV_DIR)/usr/include/cjson
endif

CFLAGS += -DJ6_CHIP
CFLAGS += '-DOTA_LIB_VERSION="$(VIO_LIB_VERSION_MAJOR).$(VIO_LIB_VERSION_MINOR).$(VIO_LIB_VERSION_PATCH)"'
CFLAGS += -Wno-int-to-pointer-cast -Wno-pointer-to-int-cast -Wno-sizeof-pointer-memaccess
CFLAGS += -fPIC -shared
CFLAGS += -DJ6_CAMSYS
CFLAGS += -DJ6E_PROJECT
ifneq ($(GCOV_CFLAGS),)
    CFLAGS +=  -fprofile-arcs -ftest-coverage
    LDFLAGS += -fprofile-arcs
    CFLAGS += -DENABLE_GCOV
endif

ifeq ($(filter y,$(J6E) $(J6P)),y)
	CFLAGS += -DCONFIG_HOBOT_CHIP_J6X
else
	CFLAGS += -DCONFIG_HOBOT_CHIP_J5
endif

SRCS = $(wildcard *.c)
SRCS += $(wildcard ./utils/*.c)
SRCS += $(wildcard ./pym/*.c)
SRCS += $(wildcard ./gdc/*.c)
SRCS += $(wildcard ./ynr/*.c)
SRCS += $(wildcard ./isp/*.c)
SRCS += $(wildcard ./vin/*.c)
SRCS += $(wildcard ./sth/*.c)

OBJS     = $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, ${SRCS}))

build: $(LIB_SO)

$(LIB_SO): $(OBJS)
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)$(CC) $(CFLAGS_DYNAMIC) $(CFLAGS) $(INCS) $^ $(LDFLAGS) $(LIBS) -Wl,-soname,$(SONAME) -o $@
	ln -rsf $@ ${OUT_DIR}/$(LINKNAME)

${OUT_DIR}/%.o: %.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)${CC} $(INCS) $(CFLAGS_DYNAMIC) $(CFLAGS) -c $< -o $@


clean:
	rm -rf ${OUT_DIR}/*  $(LIB_SO)

install:
#对外的库、应用程序、头文件、配置等需要拷贝至deb目录，制作deb包
#动态库的软链接不要在编译输出目录创建，在安装目录deb中再创建，否则install会把软链接安装为实体文件
#各动态库，应用程序的所属组、权限模式、所有者请各owner考虑，install -g设定所属组，-m设定权限模式。-o设定所有者
#制作runtime包需要准备的文件, runtime包安装在板子上
ifeq ($(HB_PKG_LIBVIO_RUNTIME_DEB), y)
    # 动态库，*.so.1和*.so.1.0.1
	$(Q)install -d ${MODULE_RUNTIME_DIR}/usr/hobot/lib/
	install $(LIB_SO) -m 644 $${MODULE_RUNTIME_DIR}/usr/hobot/lib/
	ln -srf ${MODULE_RUNTIME_DIR}/usr/hobot/lib/$(RELNAME) \
		${MODULE_RUNTIME_DIR}/usr/hobot/lib/$(SONAME)
    # 服务程序
    # 配置文件/帮助文件
endif


ifneq ($(HB_PKG_LIBVIO_RUNTIME_DEB), y)
	echo "not true HB_PKG_LIBVIO_RUNTIME_DEB"
endif

#制作dev包需要准备的文件，dev包安装在host主机上
ifeq ($(HB_PKG_LIBVIO_DEV_DEB), y) #制作runtime包需要准备的文件
    # 动态库，*.so.1 *.so.1.0.1和*.so
	$(Q)install -d ${MODULE_DEV_DIR}/usr/hobot/lib/
	install $(LIB_SO) -m 644 ${MODULE_DEV_DIR}/usr/hobot/lib/
	ln -srf ${MODULE_DEV_DIR}/usr/hobot/lib/$(RELNAME) \
		${MODULE_DEV_DIR}/usr/hobot/lib/$(SONAME)
	ln -srf ${MODULE_DEV_DIR}/usr/hobot/lib/$(RELNAME) \
		${MODULE_DEV_DIR}/usr/hobot/lib/$(LINKNAME)

    # 静态库
    # 头文件
	$(Q)install -d ${MODULE_DEV_DIR}/usr/hobot/include/
	install ${SRC_PATH}/include/${H_FILE} ${MODULE_DEV_DIR}/usr/hobot/include/
	install ${SRC_PATH}/include/hb_videostitch_interface.h ${MODULE_DEV_DIR}/usr/hobot/include/
	install ${SRC_PATH}/include/hb_vpm_data_info.h ${MODULE_DEV_DIR}/usr/hobot/include/
	install ${SRC_PATH}/include/hb_vin_data_info.h ${MODULE_DEV_DIR}/usr/hobot/include/
	install ${SRC_PATH}/include/hb_vpm_common.h ${MODULE_DEV_DIR}/usr/hobot/include/
	install ${SRC_PATH}/include/hb_api_isp.h ${MODULE_DEV_DIR}/usr/hobot/include/

    # sample
endif


ifneq ($(HB_PKG_LIBVIO_DEV_DEB), y)
	echo "not true HB_PKG_LIBVIO_DEV_DEB"
endif

	@if [ -n "${OUTPUT_HBROOTFS_DIR}" ]; then \
		ln -sf $(LIB_SO) ${OUTPUT_HBROOTFS_DIR}/usr/lib/${LINKNAME}; \
		ln -sf $(LIB_SO) ${OUTPUT_HBROOTFS_DIR}/usr/lib/${SONAME}; \
		ln -sf ${SRC_PATH}/include/${H_FILE} ${OUTPUT_HBROOTFS_DIR}/include/${H_FILE}; \
		ln -sf ${SRC_PATH}/include/hb_videostitch_interface.h ${OUTPUT_HBROOTFS_DIR}/include/hb_videostitch_interface.h; \
		ln -sf ${SRC_PATH}/include/hb_vpm_data_info.h ${OUTPUT_HBROOTFS_DIR}/include/hb_vpm_data_info.h; \
		ln -sf ${SRC_PATH}/include/hb_vin_data_info.h ${OUTPUT_HBROOTFS_DIR}/include/hb_vin_data_info.h; \
		ln -sf ${SRC_PATH}/include/hb_vpm_common.h ${OUTPUT_HBROOTFS_DIR}/include/hb_vpm_common.h; \
		ln -sf ${SRC_PATH}/include/hb_api_isp.h ${OUTPUT_HBROOTFS_DIR}/include/hb_api_isp.h; \
	fi \
