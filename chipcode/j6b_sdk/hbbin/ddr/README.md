#  DDR Module

>  A brief introduction to the use of the DDR module compilation environment



## Build Steps

### Environment Initialization

```shell
source envsetup.sh
# Select the target platform
lunch
```



### Compile

```shell
# Trigger default compilation
./build.sh
```



## Build Options

> Please refer to help: ```./build.sh -h```

```
Usage: ./build.sh [-f xxx_defconfig] [-m] [-v] [-c] [-d] [-h]
Options:
  -f  make defconfig for specified xxx_defconfig(combine with compile)
  -m  make meunconfig
  -v  set verbose = 1 for compile debug
  -c  make clean
  -d  make distclean
  -h  help info
```



