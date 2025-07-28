cmake_minimum_required (VERSION 3.3)
project(RbdiagServiceValidationTestApp)

add_executable(RbdiagServiceValidationTestApp
    "src/ServiceValidationApp.cpp"
    "src/ValidationRoutineControlServiceAppl.cpp"
    "src/main.cpp"
)

# Treat warnings as errors
target_compile_options(RbdiagServiceValidationTestApp PRIVATE
    "$<${COMPILER_SUPPORTS_WERROR}:-Werror>"
)

target_link_libraries(RbdiagServiceValidationTestApp
    PRIVATE
    ${DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG}
    ${com-communication-manager_LIBRARIES}
    ${core-types_LIBRARIES}
    ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
    "$<$<PLATFORM_ID:QNX>:socket>"
    Threads::Threads
)

install(
    TARGETS RbdiagServiceValidationTestApp
    RUNTIME
        DESTINATION share/test
        COMPONENT bintest
)
