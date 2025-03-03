SET(CMAKE_C_COMPILER /opt/coco-7.2.0/wrapper/bin/gcc
CACHE FILEPATH "CoverageScanner wrapper" FORCE)
SET(CMAKE_CXX_COMPILER /opt/coco-7.2.0/wrapper/bin/g++
CACHE FILEPATH "CoverageScanner wrapper" FORCE)
SET(CMAKE_LINKER /opt/coco-7.2.0/wrapper/bin/ld
CACHE FILEPATH "CoverageScanner wrapper" FORCE)
SET(CMAKE_AR /opt/coco-7.2.0/wrapper/bin/ar
CACHE FILEPATH "CoverageScanner wrapper" FORCE)

set(CMAKE_BUILD_TYPE COVERAGE)

#SET(COVERAGE_FLAGS "--cs-on --cs-mcdc --cs-mcc --cs-function-profiler=all")
SET(COVERAGE_FLAGS "--cs-verbose=cmd --cs-on --cs-count --cs-decision --cs-exclude-file-abs-wildcard=*/googletest_baremetal/*")
SET(CMAKE_CXX_FLAGS_COVERAGE
"${CMAKE_CXX_FLAGS_RELEASE} ${COVERAGE_FLAGS}" CACHE STRING
"Flags used by the C++ compiler during coverage builds."
FORCE )
SET(CMAKE_C_FLAGS_COVERAGE
"${CMAKE_C_FLAGS_RELEASE} ${COVERAGE_FLAGS}" CACHE STRING
"Flags used by the C compiler during coverage builds."
FORCE )
SET(CMAKE_EXE_LINKER_FLAGS_COVERAGE
"${CMAKE_EXE_LINKER_FLAGS_RELEASE} ${COVERAGE_FLAGS}" CACHE STRING
"Flags used for linking binaries during coverage builds."
FORCE )
SET(CMAKE_SHARED_LINKER_FLAGS_COVERAGE
"${CMAKE_SHARED_LINKER_FLAGS_RELEASE} ${COVERAGE_FLAGS}" CACHE STRING
"Flags used by the shared libraries linker during coverage builds."
FORCE )
SET( CMAKE_STATIC_LINKER_FLAGS_COVERAGE
"${CMAKE_STATIC_LINKER_FLAGS_RELEASE} ${COVERAGE_FLAGS}" CACHE STRING
"Flags used by the static libraries linker during coverage builds."
FORCE )

MARK_AS_ADVANCED(
CMAKE_CXX_FLAGS_COVERAGE
CMAKE_C_FLAGS_COVERAGE
CMAKE_EXE_LINKER_FLAGS_COVERAGE
CMAKE_SHARED_LINKER_FLAGS_COVERAGE
CMAKE_STATIC_LINKER_FLAGS_COVERAGE
COMPILE_DEFINITIONS_COVERAGE
)


#SET(CMAKE_C_COMPILER /opt/coco-5.0.3/wrapper/bin/gcc
#CACHE FILEPATH "CoverageScanner wrapper" FORCE)
#SET(CMAKE_CXX_COMPILER /opt/coco-5.0.3/wrapper/bin/g++
#CACHE FILEPATH "CoverageScanner wrapper" FORCE)
#SET(CMAKE_LINKER /opt/coco-5.0.3/wrapper/bin/ld
#CACHE FILEPATH "CoverageScanner wrapper" FORCE)
#SET(CMAKE_AR /opt/coco-5.0.3/wrapper/bin/ar
#CACHE FILEPATH "CoverageScanner wrapper" FORCE)

