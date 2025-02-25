enable_language(C CXX)

if(DEFINED RULE_DIR)
    include(${RULE_DIR}/rule_base.cmake)
endif()

# -Wold-style-cast -Wsign-conversion -Weffc++ -Wshadow  -fdiagnostics-color=auto
set(CMAKE_CXX_FLAGS "\
    ${CMAKE_CXX_FLAGS} \
    -Wall \
    -Wextra \
    -Wuseless-cast \
    -Werror=return-type \
    -Wconversion \
    -Wuninitialized \
    -Wstrict-aliasing \
    -fstrict-aliasing \
    -Wcast-align \
    -Wundef \
    -fno-common \
    -fno-aggressive-loop-optimizations \
    -Wl,-z,defs \
    -D_FORTIFY_SOURCE=2 \
    -D_GLIBCXX_USE_C99=1 \
    -D_QNX_SOURCE")

add_compile_options(-g -O0)

add_definitions("-DLOG_SLOG")

function(print_variable)
    message(STATUS "${ARGV0}=${${ARGV0}}")
endfunction()
function(print_env)
    message(STATUS "${ARGV0}=$ENV{${ARGV0}}")
endfunction()