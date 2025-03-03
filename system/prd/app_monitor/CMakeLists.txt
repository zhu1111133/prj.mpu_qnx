project(lmk C CXX)

# fake lmk executable for compatiblity in not taiji projects
install(FILES lmk DESTINATION usr/bin)
install(FILES librb-exec.so DESTINATION lib)
