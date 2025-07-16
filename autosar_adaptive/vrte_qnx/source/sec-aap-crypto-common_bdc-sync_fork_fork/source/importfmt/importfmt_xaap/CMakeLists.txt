set(lib_name "importfmt_xaap")

file(GLOB_RECURSE SOURCES RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} *.cpp)

add_library(${lib_name} OBJECT ${SOURCES})

target_compile_options(${lib_name} PRIVATE "-Werror")

target_include_directories(
  ${lib_name}
  INTERFACE
  $<INSTALL_INTERFACE:$<INSTALL_PREFIX>/${CMAKE_INSTALL_INCLUDEDIR}>
  PRIVATE
  inc/
)

target_link_libraries(${lib_name}
  PUBLIC
  ${CORE_TYPES_LIBRARIES}
)

install(
  TARGETS ${lib_name}
  EXPORT ${targets_export_name}
  ARCHIVE DESTINATION lib
)
