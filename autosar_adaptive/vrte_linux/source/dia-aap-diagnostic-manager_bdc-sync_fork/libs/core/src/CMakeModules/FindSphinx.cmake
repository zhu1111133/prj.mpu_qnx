# \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
#

include (FindPackageHandleStandardArgs)

# Set path to search for sphinx (we use near python paths)
find_package (PythonInterp 3.6 )

if (PYTHONINTERP_FOUND)
   get_filename_component (_PYTHON_DIR "${PYTHON_EXECUTABLE}" DIRECTORY)
   set (
         _PYTHON_ADDITIONAL_PATHS
         "${_PYTHON_DIR}"
         "${_PYTHON_DIR}/bin"
         "${_PYTHON_DIR}/Scripts"
         "$ENV{HOME}/.local/bin/"
         )
endif ()

find_program (
   SPHINX_EXECUTABLE
   NAMES sphinx-build sphinx-build.exe
   HINTS ${_PYTHON_ADDITIONAL_PATHS}
)

mark_as_advanced (SPHINX_EXECUTABLE)

find_package_handle_standard_args (Sphinx DEFAULT_MSG SPHINX_EXECUTABLE)