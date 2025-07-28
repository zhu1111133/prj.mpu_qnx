add_library(allochook SHARED
  allochook.c
)

get_target_property(target_options allochook COMPILE_OPTIONS)
set_property(TARGET allochook PROPERTY COMPILE_OPTIONS ${target_options} -Wno-error=pedantic -Wno-error=format=)

install(
  FILES "${CMAKE_BINARY_DIR}/lib/liballochook.so"
  DESTINATION lib/
  COMPONENT lib.dev
)
