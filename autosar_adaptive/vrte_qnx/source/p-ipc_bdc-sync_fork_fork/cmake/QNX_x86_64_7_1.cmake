# We have to separate PROCESSOR and CMAKE_SYSTEM_PROCESSOR as dependant variable need a suffix.
# See QNX.cmake 
set(PROCESSOR x86_64)
set(QNX_COMPILER_VERSION 8.3.0)
# Be careful this variable has to be set in a different way between x86 and ARM. 
# as endianness is not precised for x86.
# We agreed that CMAKE_SYSTEM_PROCESSOR shall be equal to uname -p
set(CMAKE_SYSTEM_PROCESSOR ${PROCESSOR})

include(${CMAKE_CURRENT_LIST_DIR}/QNX.cmake)
link_libraries(regex)

# Placeholder
#string(APPEND CMAKE_C_FLAGS   "-fsigned-char " )
#string(APPEND CMAKE_CXX_FLAGS "-fsigned-char " )
