find_program(CODE_COVERAGE_QCC qcc
    PATHS /opt/SquishCoco/wrapper/bin "$ENV{Coco_ROOT}/wrapper/bin"
    NO_DEFAULT_PATH )
find_program(CODE_COVERAGE_QNX q++
    PATHS /opt/SquishCoco/wrapper/bin "$ENV{Coco_ROOT}/wrapper/bin"
    NO_DEFAULT_PATH )
find_program(CODE_COVERAGE_AR ar
    PATHS /opt/SquishCoco/wrapper/bin "$ENV{Coco_ROOT}/wrapper/bin"
    NO_DEFAULT_PATH )

# specify the cross compiler
SET(CMAKE_C_COMPILER "${CODE_COVERAGE_QCC}"
    CACHE FILEPATH "CoverageScanner wrapper" FORCE)
SET(CMAKE_CXX_COMPILER "${CODE_COVERAGE_QNX}"
    CACHE FILEPATH "CoverageScanner wrapper" FORCE)
SET(CMAKE_LINKER "${CODE_COVERAGE_QNX}"
    CACHE FILEPATH "CoverageScanner wrapper" FORCE)
SET(CMAKE_AR "${CODE_COVERAGE_AR}"
    CACHE FILEPATH "CoverageScanner wrapper" FORCE)
