# Linux settings as required by ara::com
# increase the POSIX Message Queue size to 50M.
ulimit -q 52428800
ulimit -n 16834
ulimit -x unlimited
# to enable core dump
ulimit -c unlimited
