set(PROJECT_NAME "BSW")

message(STATUS "=====================Build Utils======================")

if (ENABLE_AUTOSAR)
    build_utility()
endif (ENABLE_AUTOSAR)

build_utility_without_autosar()