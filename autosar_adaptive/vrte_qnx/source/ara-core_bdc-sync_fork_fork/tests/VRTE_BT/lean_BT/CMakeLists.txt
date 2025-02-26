# =========================================================================================================
# C O P Y R I G H T
# ---------------------------------------------------------------------------------------------------------
# (c) 2024 ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the
# communication of its contents to others without express authorization is
# prohibited. Offenders will be held liable for the payment of damages. All
# rights reserved in the event of the grant of a patent, utility model or
# design.
# =========================================================================================================

macro(Add_lean_BT BT_NAME)

  # Add all lean BTs as dependency to the BT component
  add_dependencies(build_BT ${BT_NAME})

  add_executable(${NAME} ${NAME}.cpp)

  # Turning off the following -Werror related compiler flags ONLY for the lean BTs
  target_compile_options(${NAME}
      PRIVATE
          "-std=c++17"
          "-Wno-unused-variable"
          "-Wno-unused-but-set-variable"
          "-Wno-unused-local-typedefs"
          "-Wno-float-conversion"
          "-Wno-unused-parameter"
          "-Wno-conversion"
          "-Wno-unused-value"
  )

  target_include_directories(${NAME}
      PRIVATE
          $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/tests/common>
          $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/tests/heap>
          ${GTEST_INCLUDE_DIRS}
  )

  target_link_libraries(${NAME}
      ${BAN_HEAP_TARGET} # Used to detect any heap allocations from the lean BTs
      ara::core
  )
  
  install(TARGETS ${NAME}
      RUNTIME DESTINATION share/test/VRTE_BT/${package_name}
      COMPONENT BT
  )

endmacro()

# List of Lean BTs for profiling heap memory via public API usage
# TODO: Extend the lean BTs in future for error handling checks as well
add_subdirectory(Array_lean_BT)
add_subdirectory(InstanceSpecifier_lean_BT)
add_subdirectory(Optional_lean_BT)
add_subdirectory(Result_lean_BT)
add_subdirectory(Span_lean_BT)
add_subdirectory(SteadyClock_lean_BT)
add_subdirectory(String_lean_BT)
add_subdirectory(StringView_lean_BT)
add_subdirectory(Utility_lean_BT)
add_subdirectory(Variant_lean_BT)
