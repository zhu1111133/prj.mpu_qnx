# Top Makefile

export TOP_PATH=$(shell pwd)

default:
	./make.sh

clean:
	./make.sh clean

_all:
	$(MAKE) -C bsp_project
	$(MAKE) -C samples/bsp-sample
	$(MAKE) -C samples/libxi-sample

_clean:
	$(MAKE) -C bsp_project clean
	$(MAKE) -C samples/bsp-sample clean
	$(MAKE) -C samples/libxi-sample clean

dist:
	VDSP_BTYPE=releaseO3 make
	VDSP_BTYPE=release make
	VDSP_BTYPE=debug make

install:
	./build.sh all

help:
	@echo  'targets:'
	@echo  '  default  - build libvdsp and samples'
	@echo  '  clean    - Remove most generated files'
	@echo  '  dist     - make distribute files'
	@echo  '  help     - Print help information'
	@echo  'envs:'
	@echo  '  VDSP_ID               - vdsp id, default:0'
	@echo  '  VDSP_BTYPE            - build type: debug,release,releaseO3, default:release'
	@echo  '  VDSP_TC               - build with testcase, default:yes'
	@echo  '  VDSP_TC_PATH          - testcase path, default:$(TOP_PATH)/test'
	@echo  '  VDSP_SW_VERSION       - sw version *.*.*'
	@echo  '  VDSP_PLATFORM_INIT_BUILTIN_THREADS - builtin platform threads, default:yes'
