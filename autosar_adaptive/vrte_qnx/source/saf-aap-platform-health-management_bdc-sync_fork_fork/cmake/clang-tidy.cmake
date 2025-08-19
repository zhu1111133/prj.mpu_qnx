find_program(CLANG_TIDY clang-tidy-12)
if(CLANG_TIDY)
    message("CLANG-TIDY found")
    # We need to get the compiler default includes to provide them to clang-tidy
    execute_process(
        COMMAND python3 ${CMAKE_SOURCE_DIR}/cmake/default_includes.py ${ORIGINAL_CC}
        OUTPUT_VARIABLE CXX_DEFAULT_INCLUDE_DIRS
    )
    # Build "-extra-arg=-I<include dir> ..." arguments with default compiler include paths
    set(EXTRA_ARGS "")
    foreach(INCLUDE_DIR ${CXX_DEFAULT_INCLUDE_DIRS})
        set(EXTRA_ARGS -extra-arg=-I${INCLUDE_DIR} ${EXTRA_ARGS})
    endforeach()

    # Find all source files that we want to include in the analysis
    file(GLOB_RECURSE SRC_FILES 
        ${PROJECT_SOURCE_DIR}/source/**.cpp
        ${PROJECT_SOURCE_DIR}/source/**.hpp
        ${PROJECT_SOURCE_DIR}/source/**.h
        ${PROJECT_SOURCE_DIR}/include/**.hpp
        ${PROJECT_SOURCE_DIR}/include/**.h
        ${PROJECT_SOURCE_DIR}/include/**.cpp
    )

    # Add the actual clang-tidy target. Can be invoked with "make clang-tidy"
    add_custom_target(
        clang-tidy
        COMMAND run-clang-tidy-12.py -quiet -p ${CMAKE_BINARY_DIR} ${EXTRA_ARGS} ${SRC_FILES}
        WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
        VERBATIM
    )
else()
    message("Either CLANG-TIDY not found, clang-tidy target not created")
endif()
