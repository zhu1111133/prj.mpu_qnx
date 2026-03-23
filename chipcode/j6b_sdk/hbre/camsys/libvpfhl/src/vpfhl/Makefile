OUT_DIR = ${MODULE_OUT_DIR}/src/vpfhl
BUILD_X5 = n
BUILD_J6 = y

.PHONY: build install clean

VPF_LIB_VERSION_MAJOR := 1
VPF_LIB_VERSION_MINOR := 0
VPF_LIB_VERSION_PATCH := 0

LINKNAME = libvpfhl.so
SONAME = $(LINKNAME).$(VPF_LIB_VERSION_MAJOR)
RELNAME = $(SONAME).$(VPF_LIB_VERSION_MINOR).$(VPF_LIB_VERSION_PATCH)
LIB_SO = ${OUT_DIR}/$(RELNAME)
H_FILE = hb_vpfhl_interface.h

LDFLAGS := -L${SRC_PATH}/src/ ${LDFLAGS}
INCS := -I${SRC_PATH}/src/vpfhl -I${SRC_PATH}/src/include -I${SRC_PATH}/include ${INCS}
INCS += -I. \
			-I${SRC_PATH}/src/vpfhl \
			-I${SRC_PATH}/src/vpfhl/utils \
			-I${SRC_PATH}/../libvpf/src/vpf/pym \
			-I${SRC_PATH}/../libvpf/src/vpf/gdc \
			-I${SRC_PATH}/../libvpf/src/vpf/sth \
			-I${SRC_PATH}/../libvpf/src/vpf/ \
			-I${SRC_PATH}/../libvpf/include/ \
			-I${SRC_PATH}/../libvio/src/vio_interface/inc/ \
			-I${SRC_PATH}/../libvio/src/vio_interface/ \
			-I${SRC_PATH}/../libvio/include \
			-I${SRC_PATH}/../include

LIBS += -lvpf -lalog
LIBS += -lhbmem
LIBS += -ldl -lpthread -lgdcbin
LIBS += -lcjson
ifneq ($(DEPLOY_ROOTFS_DEV_DIR),)
INCS += -I$(DEPLOY_ROOTFS_DEV_DIR)/usr/include/cjson
endif

CFLAGS += '-DOTA_LIB_VERSION="$(VPF_LIB_VERSION_MAJOR).$(VPF_LIB_VERSION_MINOR).$(VPF_LIB_VERSION_PATCH)"'
CFLAGS += -fPIC -shared
CFLAGS += -DJ6_CAMSYS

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

ifeq ($(BUILD_X5),y)
INCS += -I${SRC_PATH}/src/vpfhl/vin_x5 \
	-I${SRC_PATH}/src/vpfhl/isp_x5 \
	-I${SRC_PATH}/src/vpfhl/vse_x5 \
	-I${SRC_PATH}/src/vpfhl/n2d_x5

SRCS += $(wildcard ./vin_x5/*.c)
SRCS += $(wildcard ./isp_x5/*.c)
SRCS += $(wildcard ./vse_x5/*.c)
SRCS += $(wildcard ./n2d_x5/*.c)
SRCS += $(wildcard ./interface/*.c)
SRCS += $(wildcard ./interface/x5/*.c)
CFLAGS += -DX5_CHIP
endif

ifeq ($(BUILD_J6),y)
INCS += -I${SRC_PATH}/src/vpfhl/vin \
	-I${SRC_PATH}/src/vpfhl/pym \
	-I${SRC_PATH}/src/vpfhl/gdc \
	-I${SRC_PATH}/src/vpfhl/ynr \
	-I${SRC_PATH}/src/vpfhl/isp \
	-I${SRC_PATH}/src/vpfhl/codec \
	-I${SRC_PATH}/src/vpfhl/idu \
	-I${SRC_PATH}/src/vpfhl/isp/tool\
	-I${SRC_PATH}/src/vpfhl/isp/include \
	-I${SRC_PATH}/src/vpfhl/isp/tuning/caldata/generate_lib/ \
	-I${SRC_PATH}/src/vpfhl/isp/tuning/caldata/json2c/ \
	-I${SRC_PATH}/src/vpfhl/sth

SRCS += $(wildcard ./gdc/*.c)
SRCS += $(wildcard ./vin/*.c)
SRCS += $(wildcard ./pym/*.c)
SRCS += $(wildcard ./ynr/*.c)
SRCS += $(wildcard ./isp/*.c)
SRCS += $(wildcard ./sth/*.c)
SRCS += $(wildcard ./codec/*.c)
SRCS += $(wildcard ./idu/*.c)
SRCS += $(wildcard ./codec/*.c)
SRCS += $(wildcard ./interface/*.c)
SRCS += $(wildcard ./interface/j6/*.c)
CFLAGS += -DJ6_CHIP
endif

OBJS     = $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, ${SRCS}))
#SRCS	 = $(addprefix ${SRC_PATH}/, $(${SRCS}))
$(info Value of SRCS: $(SRCS))
$(info Value of OBJS: $(OBJS))

build: $(LIB_SO)

$(LIB_SO): $(OBJS)
	pwd
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(CC) $(CFLAGS) $(CFLAGS_DYNAMIC) $(INCS) $^ $(LDFLAGS) $(LIBS) -Wl,-soname,$(SONAME) -o $@
	ln -rsf $@ ${OUT_DIR}/$(LINKNAME)

${OUT_DIR}/%.o: %.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	${CC} $(INCS) $(CFLAGS_DYNAMIC) $(CFLAGS) -c $< -o $@


clean:
	rm -rf ${OUT_DIR} $(LIB_SO)

install:
#����Ŀ⡢Ӧ�ó���ͷ�ļ������õ���Ҫ������debĿ¼������deb��
#��̬��������Ӳ�Ҫ�ڱ������Ŀ¼�������ڰ�װĿ¼deb���ٴ���������install��������Ӱ�װΪʵ���ļ�
#����̬�⣬Ӧ�ó���������顢Ȩ��ģʽ�����������owner���ǣ�install -g�趨�����飬-m�趨Ȩ��ģʽ��-o�趨������
#����runtime����Ҫ׼�����ļ�, runtime����װ�ڰ�����
ifeq ($(HB_PKG_LIBVPFHL_RUNTIME_DEB), y)
    # ��̬�⣬*.so.1��*.so.1.0.1
	$(Q)install -d ${MODULE_RUNTIME_DIR}/usr/hobot/lib/
	install $(LIB_SO) -m 644 $${MODULE_RUNTIME_DIR}/usr/hobot/lib/
	ln -srf ${MODULE_RUNTIME_DIR}/usr/hobot/lib/$(RELNAME) \
		${MODULE_RUNTIME_DIR}/usr/hobot/lib/$(SONAME)
    # �������
    # �����ļ�/�����ļ�
endif


ifneq ($(HB_PKG_LIBVPFHL_RUNTIME_DEB), y)
	echo "not true HB_PKG_LIBVPFHL_RUNTIME_DEB"
endif

#����dev����Ҫ׼�����ļ���dev����װ��host������
ifeq ($(HB_PKG_LIBVPFHL_DEV_DEB), y) #����runtime����Ҫ׼�����ļ�
    # ��̬�⣬*.so.1 *.so.1.0.1��*.so
	$(Q)install -d ${MODULE_DEV_DIR}/usr/hobot/lib/
	install $(LIB_SO) -m 644 ${MODULE_DEV_DIR}/usr/hobot/lib/
	ln -srf ${MODULE_DEV_DIR}/usr/hobot/lib/$(RELNAME) \
		${MODULE_DEV_DIR}/usr/hobot/lib/$(SONAME)
	ln -srf ${MODULE_DEV_DIR}/usr/hobot/lib/$(RELNAME) \
		${MODULE_DEV_DIR}/usr/hobot/lib/$(LINKNAME)

    # ��̬��
    # ͷ�ļ�
	$(Q)install -d ${MODULE_DEV_DIR}/usr/hobot/include/
	install ${SRC_PATH}/include/${H_FILE} ${MODULE_DEV_DIR}/usr/hobot/include/
	install ${SRC_PATH}/include/hb_vpfhl_interface.h ${MODULE_DEV_DIR}/usr/hobot/include/
	install ${SRC_PATH}/include/hb_vpfhl_common.h ${MODULE_DEV_DIR}/usr/hobot/include/
	# sample
endif


ifneq ($(HB_PKG_LIBVPFHL_DEV_DEB), y)
	echo "not true HB_PKG_LIBVPFHL_DEV_DEB"
endif

	@if [ -n "${OUTPUT_HBROOTFS_DIR}" ]; then \
		ln -sf $(LIB_SO) ${OUTPUT_HBROOTFS_DIR}/usr/lib/${LINKNAME}; \
		ln -sf $(LIB_SO) ${OUTPUT_HBROOTFS_DIR}/usr/lib/${SONAME}; \
		ln -sf ${SRC_PATH}/include/${H_FILE} ${OUTPUT_HBROOTFS_DIR}/include/${H_FILE}; \
		ln -sf ${SRC_PATH}/include/hb_vpfhl_common.h ${OUTPUT_HBROOTFS_DIR}/include/hb_vpfhl_common.h; \
		ln -sf ${SRC_PATH}/include/hb_vpfhl_interface.h ${OUTPUT_HBROOTFS_DIR}/include/hb_vpfhl_interface.h; \
	fi \
