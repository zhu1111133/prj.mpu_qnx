# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

# store current working directory
export ROOT_DIR = $(shell pwd)
# get path of Makefile
mkfile_path := $(abspath $(lastword $(MAKEFILE_LIST)))
mkfile_dir := $(dir $(mkfile_path))

buildDir = build

all:
	make clean
	make debug
	make clean
	make release
	make clean
	make unittest

#########################################################################################
#
# Debug
#
#########################################################################################
debugCleanBuild: | $(mkfile_dir)$(buildDir)
	@echo "Building debug mode"; 																			\
	cd $(mkfile_dir)$(buildDir); 																			\
	cmake -DVERBOSE_OUTPUT=ON -DCMAKE_BUILD_TYPE=Debug ..; 										\
	cmake --build . --clean-first --parallel 8;														\
	EXIT_CODE=$$?; 																							\
	echo "########################";																		\
	echo "# Command exited with $$EXIT_CODE"; 														\
	echo "########################"; 																	\
	exit $$EXIT_CODE

debug: | $(mkfile_dir)$(buildDir)
	@echo "Building debug mode"; 																			\
	cd $(mkfile_dir)$(buildDir); 																			\
	cmake -DVERBOSE_OUTPUT=ON -DCMAKE_BUILD_TYPE=Debug ..; 										\
	cmake --build . --parallel 8;																			\
	EXIT_CODE=$$?; 																							\
	echo "########################";																		\
	echo "# Command exited with $$EXIT_CODE"; 														\
	echo "########################"; 																	\
	exit $$EXIT_CODE

releaseCleanBuild: | $(mkfile_dir)$(buildDir)
	@echo "Building debug mode"; 																			\
	cd $(mkfile_dir)$(buildDir); 																			\
	cmake -DVERBOSE_OUTPUT=ON -DCMAKE_BUILD_TYPE=Release ..; 									\
	cmake --build . --clean-first --parallel 8;														\
	EXIT_CODE=$$?; 																							\
	echo "########################";																		\
	echo "# Command exited with $$EXIT_CODE"; 														\
	echo "########################"; 																	\
	exit $$EXIT_CODE

release: | $(mkfile_dir)$(buildDir)
	@echo "Building debug mode"; 																			\
	cd $(mkfile_dir)$(buildDir); 																			\
	cmake -DVERBOSE_OUTPUT=ON -DCMAKE_BUILD_TYPE=Release ..; 									\
	cmake --build . --parallel 8;																			\
	EXIT_CODE=$$?; 																							\
	echo "########################";																		\
	echo "# Command exited with $$EXIT_CODE"; 														\
	echo "########################"; 																	\
	exit $$EXIT_CODE

unittestCleanBuild: | $(mkfile_dir)$(buildDir)
	@echo "Building unittests"; 																			\
	cd $(mkfile_dir)$(buildDir); 																			\
	cmake -DVERBOSE_OUTPUT=ON ..; 												\
	cmake --build . --clean-first --parallel 8 --target dia_ucore_uts;						\
	EXIT_CODE=$$?; 																							\
	echo "########################";																		\
	echo "# Command exited with $$EXIT_CODE";															\
	echo "########################";																		\
	exit $$EXIT_CODE

unittest: | $(mkfile_dir)$(buildDir)
	@echo "Building unittests";																			\
	cd $(mkfile_dir)$(buildDir); 																			\
	cmake -DVERBOSE_OUTPUT=ON ..; 												\
	cmake --build . --parallel 8 --target dia_ucore_uts; 											\
	EXIT_CODE=$$?; 																							\
	echo "########################";																		\
	echo "# Command exited with $$EXIT_CODE"; 														\
	echo "########################"; 																	\
	exit $$EXIT_CODE

codeCoverage: | $(mkfile_dir)$(buildDir)
	@echo "Building unittests"; 																			\
	cd $(mkfile_dir)$(buildDir); 																			\
	cmake -DBUILD_COVERAGE=gcov ..; 											\
	cmake --build . --parallel 8 --target dia_core_coverage; 									\
	EXIT_CODE=$$?; 																							\
	echo "########################";																		\
	echo "# Command exited with $$EXIT_CODE"; 														\
	echo "########################"; 																	\
	exit $$EXIT_CODE

documentation: | $(mkfile_dir)$(buildDir)
	@echo "Building documentation"; 																		\
	cd $(mkfile_dir)$(buildDir); 																			\
	cmake  ..; 																									\
	cmake --build . --parallel 8 --target docDoxygen_dia_core;									\
	cmake --build . --parallel 8 --target docUserDocu_dia_core_html;							\
	EXIT_CODE=$$?; 																							\
	echo "########################";																		\
	echo "# Command exited with $$EXIT_CODE"; 														\
	echo "########################"; 																	\
	exit $$EXIT_CODE

#########################################################################################
#
# Helper
#
#########################################################################################

clean: | $(mkfile_dir)$(buildDir)
	@echo "Cleaning build folder"; 																		\
	cd $(mkfile_dir)$(buildDir); 																			\
	cmake --build . --target clean; 																		\
	EXIT_CODE=$$?; 																							\
	echo "########################";																		\
	echo "# Command exited with $$EXIT_CODE"; 														\
	echo "########################"; 																	\
	exit $$EXIT_CODE

$(mkfile_dir)$(buildDir):
	@echo "Folder $(mkfile_dir)$(buildDir) does not exist"
	mkdir -p $@