# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

#[=======================================================================[.rst:
CMakeFindModuleDependencyMacro
-------------------------

.. command:: find_module_dependency

  Works just like :command:`find_dependency` but is designed to be used in a
  :ref:`Find Module <Find Modules>`::

    find_module_dependency(<dep> [...])

  If the dependency could not be found an informative diagnostic message may be
  given but further processing may continue (no immediate :command:`return` to
  the :command:`find_package` command). The calling find module should therefore
  check the ``<dep>_FOUND`` variable before setting ``<PackageName>_FOUND``
  (e.g. by listing ``<dep>_FOUND`` in the ``REQUIRED_VARS`` of the
  :command:`find_package_handle_standard_args` command).

  If the dependency could not be found and the calling find module is
  ``REQUIRED`` then a fatal error message will be issued.

  Example:

  .. code-block:: cmake
    include(CMakeFindModuleDependencyMacro)
    find_module_dependency(LibXml2)

    include(FindPackageHandleStandardArgs)
    find_package_handle_standard_args(Foo
        REQUIRED_VARS LibXml2_FOUND)
#]=======================================================================]

# Check whether find_module_dependency is now offered by CMake itself
include(CMakeFindDependencyMacro)

if(NOT COMMAND find_module_dependency)

  macro(_find_dependency dep)
    set(cmake_fd_quiet_arg)
    if(${CMAKE_FIND_PACKAGE_NAME}_FIND_QUIETLY)
      set(cmake_fd_quiet_arg QUIET)
    endif()
    set(cmake_fd_required_arg)
    if(${CMAKE_FIND_PACKAGE_NAME}_FIND_REQUIRED)
      set(cmake_fd_required_arg REQUIRED)
    endif()

    get_property(cmake_fd_alreadyTransitive GLOBAL PROPERTY
      _CMAKE_${dep}_TRANSITIVE_DEPENDENCY
    )

    find_package(${dep} ${ARGN}
      ${cmake_fd_quiet_arg}
      ${cmake_fd_required_arg}
    )

    if(NOT DEFINED cmake_fd_alreadyTransitive OR cmake_fd_alreadyTransitive)
      set_property(GLOBAL PROPERTY _CMAKE_${dep}_TRANSITIVE_DEPENDENCY TRUE)
    endif()

    if (NOT ${dep}_FOUND)
      set(${CMAKE_FIND_PACKAGE_NAME}_NOT_FOUND_MESSAGE "${CMAKE_FIND_PACKAGE_NAME} could not be found because dependency ${dep} could not be found.")
      set(${CMAKE_FIND_PACKAGE_NAME}_FOUND False)
    endif()
    set(cmake_fd_required_arg)
    set(cmake_fd_quiet_arg)
    set(cmake_fd_exact_arg)
  endmacro()


  macro(find_module_dependency dep)
    if (NOT ${dep}_FOUND)
      _find_dependency(${dep} ${ARGN})

      if (NOT ${dep}_FOUND)
        if (${CMAKE_FIND_PACKAGE_NAME}_FIND_REQUIRED)
          message(FATAL_ERROR "${${CMAKE_FIND_PACKAGE_NAME}_NOT_FOUND_MESSAGE}")
        else ()
          if (NOT ${CMAKE_FIND_PACKAGE_NAME}_FIND_QUIETLY)
            message(STATUS "${${CMAKE_FIND_PACKAGE_NAME}_NOT_FOUND_MESSAGE}")
          endif ()
        endif ()
      endif()
    endif()
  endmacro()

endif(NOT COMMAND find_module_dependency)
