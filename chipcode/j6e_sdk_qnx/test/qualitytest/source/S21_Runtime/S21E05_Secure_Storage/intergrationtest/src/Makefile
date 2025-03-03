OUT_DIR = ${MODULE_OUT_DIR}/src/secure_storage_test

.PHONY: build install clean

target = ${OUT_DIR}/securestorage_gtest

CFLAGS += -Wno-int-to-pointer-cast -Wno-pointer-to-int-cast -Wno-sizeof-pointer-memaccess
CXXFLAGS += -Wall -fpermissive
LDFLAGS := -L${OUT_DIR} ${LDFLAGS}
LDFLAGS += -L${SRC_HIJACK_ROOTFS_DIR}/tmp-files/usr/lib/aarch64-linux-gnu -L${OUTPUT_BUILD_DIR}/hbre/secure_storage/secure_storage/usr/lib/aarch64-linux-gnu


INCS := -I${HR_TOP_DIR}/${HB_PKG_SECURE_STORAGE_PATH}/include -I${SRC_HIJACK_ROOTFS_DIR}/host_dev/usr/include -I${HR_TOP_DIR}/${HB_PKG_SECURE_STORAGE_PATH}/include/optee ${INCS}

LDFLAGS := ${LDFLAGS}

LIBS := -lgtest -lgtest_main -lpthread -lsecure_storage -lcrypto -lteec -ldl -lalog -lpersist -lstdc++

SOURCES +=	api_test.cpp\
		secsav_test.cpp\
		secstr_test.cpp\
		service_test.cpp

$(info $(SOURCES))


$(shell mkdir -p ${OUT_DIR}/src/utils/)
OBJS=$(patsubst %.c,${OUT_DIR}/%.o,$(patsubst %.cpp,${OUT_DIR}/%.o,$(SOURCES)))

$(info $(OBJS))


build: $(target)

$(target): $(OBJS)
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)$(CC) $(CFLAGS) $(INCS) $^ $(LDFLAGS) $(LIBS) -o $@

${OUT_DIR}/%.o: %.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)$(CC) $(INCS) $(CFLAGS) -c $< $(LDFLAGS) $(LIBS) -o $@

${OUT_DIR}/%.o : %.cpp
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CXX $@
	$(Q)$(CXX) $(INCS) $(CXXFLAGS) -c $< $(LDFLAGS) $(LIBS) -o $@


clean:
	rm -rf ${OUT_DIR}/*.o $(target)

install:
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E05_Secure_Storage/bin/
	install -m 0755 $(target) ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E05_Secure_Storage/bin/
	# $(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E05_Secure_Storage/testsuite/
	# install -m 0755 ${SH_FILE} ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E05_Secure_Storage/testsuite/

