#find_program(CODE_COVERAGE_GCC gcc
#PATHS /opt/coco-5.0.3/wrapper/bin "$ENV{HOME}/coco-5.0.3/wrapper/bin"
#NO_DEFAULT_PATH )
#find_program(CODE_COVERAGE_GXX g++
#PATHS /opt/coco-5.0.3/wrapper/bin "$ENV{HOME}/coco-5.0.3/wrapper/bin"
#NO_DEFAULT_PATH )

#SET(CMAKE_C_COMPILER /opt/coco-5.0.3/bin/csg++
#       CACHE FILEPATH "CoverageScanner wrapper" FORCE)
#SET(CMAKE_CXX_COMPILER "${CODE_COVERAGE_GXX}"
#       CACHE FILEPATH "CoverageScanner wrapper" FORCE)
#SET(CMAKE_LINKE



#find_program(CODE_COVERAGE_GCC gcc
#PATHS /opt/coco-5.0.3/wrapper/bin "$ENV{HOME}/coco-5.0.3/wrapper/bin"
#NO_DEFAULT_PATH )
#find_program(CODE_COVERAGE_GXX g++
#PATHS /opt/coco-5.0.3/wrapper/bin "$ENV{HOME}/coco-5.0.3/wrapper/bin"
#NO_DEFAULT_PATH )
#find_program(CODE_COVERAGE_AR ar
#PATHS /opt/coco-5.0.3/wrapper/bin "$ENV{HOME}/coco-5.0.3/wrapper/bin"
#NO_DEFAULT_PATH )
# specify the cross compiler

SET(CMAKE_C_COMPILER /opt/coco-5.0.3/wrapper/bin/gcc
CACHE FILEPATH "CoverageScanner wrapper" FORCE)
SET(CMAKE_CXX_COMPILER /opt/coco-5.0.3/wrapper/bin/g++
CACHE FILEPATH "CoverageScanner wrapper" FORCE)
# SET(CMAKE_LINKER /opt/coco-5.0.3/wrapper/bin/ld
# CACHE FILEPATH "CoverageScanner wrapper" FORCE)
# SET(CMAKE_AR "${CODE_COVERAGE_AR}"
# CACHE FILEPATH "CoverageScanner wrapper" FORCE)


