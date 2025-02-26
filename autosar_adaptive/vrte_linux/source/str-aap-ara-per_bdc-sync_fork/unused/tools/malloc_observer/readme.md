malloc observer
===============

this tool observes the memory that is allocated and trace the memory that was not released at exit (potential memory leaks).

usage:
    copy compiled "libmalloc_observer.so" to target to a directory, for example "/usr/lib"
    Must be run with LD_PRELOAD=<path_to_tool>/libmalloc_observer.so <executable> on the target
    Memory output at end traces to stderr.

host tools:
    build it for your machine by simply call "make convert_output_qnx" or "make convert_output_linux" in the "host_tools" directory
    With "convert_output_qnx <log_from_stderr> <path_to_executable>" the line number conversion can be done. It requires the full
    patrh of the executable and the executable should be compiled with debug informations   

directories:
    src  : source of the tool, for Linux and QNX.
    host_tools : converter tools to get line number information of memory output traces

