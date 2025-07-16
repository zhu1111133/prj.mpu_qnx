add_library(allochook_ut SHARED
  allochook_ut.c
)

get_target_property(target_options allochook_ut COMPILE_OPTIONS)
set_property(TARGET allochook_ut PROPERTY COMPILE_OPTIONS ${target_options} -Wno-error=pedantic -Wno-error=format=)

install(
  FILES "${CMAKE_BINARY_DIR}/lib/liballochook_ut.so"
  DESTINATION lib/
  COMPONENT lib.dev
)
