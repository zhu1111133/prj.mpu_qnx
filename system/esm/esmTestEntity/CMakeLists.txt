# Provide the software components as a static library. These also build the proxy skeletons.
add_subdirectory(Components/esmTestHandler)


# create an executable which uses the generated static libraries above.
add_subdirectory(Executable)