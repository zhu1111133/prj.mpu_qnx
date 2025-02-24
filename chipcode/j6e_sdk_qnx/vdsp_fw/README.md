# introduction
vdsp firmware part

# how to build
- build vdsp library and samples
```
./make.sh
# build release type
VDSP_BTYPE=release ./make.sh
```

# build options
there are some options to control build behiver, can found at script(scripts/functions.sh) file top.

- VDSP_ID
to special vdsp id for firmware, default is '0'; support list: 0,1

- VDSP_BTYPE
to special vdsp build type, default is 'release'; support list: debug,release,releaseO3

- VDSP_TC
whether build to support test case, default is 'yes'; support list: yes,no

- VDSP_SW_VERSION
release version string; NOT recommended to modify due acore driver have fw version compatibility check

- VDSP_PLATFORM_INIT_BUILTIN_THREADS
build control macro, determines the built-in thread in the platform initialization step
