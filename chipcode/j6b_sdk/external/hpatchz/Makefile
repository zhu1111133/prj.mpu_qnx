include recurse.mk
all: install

CCFLAGS += -Wno-misleading-indentation -Wno-unused-but-set-variable

install:
	make -C builds/android_ndk_jni_mk/ install
	# make -f builds/android_ndk_jni_mk/Makefile install

clean:
	make -C builds/android_ndk_jni_mk clean
