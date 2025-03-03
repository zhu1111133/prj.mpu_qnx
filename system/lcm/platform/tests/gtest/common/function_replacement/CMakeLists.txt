file(GLOB FUNCTION_REPLACEMENT_SOURCE "*.cpp")

add_library(function_replacement STATIC ${FUNCTION_REPLACEMENT_SOURCE})

target_include_directories(function_replacement PRIVATE
    ./)

add_library(STM::FUNC_REPLACEMENT ALIAS function_replacement)
