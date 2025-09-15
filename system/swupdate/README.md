# Software Update

## Design

## Feature

## Document 
You can find the document in the docs folder.
![img.png](README/img5.png)

## Project tree
```
.
├── build 
├── build_for_linux_x86_64.sh
├── build_for_qnx_aarch64.sh
├── build_for_qnx_x86_64.sh
├── cmake
│   ├── qnx_aarch64_vrte.cmake
│   └── qnx_x86_vrte.cmake
├── CMakeLists.txt
├── conf.py
├── docs
│   ├── architecture
│   ├── detailedDesign
│   ├── known_limitations
│   └── requirements
├── Doxyfile
├── examples
│   ├── CMakeLists.txt
│   ├── test_log.cpp
│   └── test_oncetoken.cpp
├── index.rst
├── log.txt
├── make.bat
├── Makefile
├── README
├── README.md
├── src
│   ├── app
│   ├── lib
│   └── README.md
├── tests
│   ├── CMakeLists.txt
│   ├── googletest-release-1.8.0
│   └── LIB_UT
└── tools
    ├── deploy.sh
    ├── env_setup.sh
    └── run_qemu.sh
    
```
## Build 

### Build Target Linux

+ **Method1** :Run shell command, this will build all libs and bin expect app.
``` shell
 build_for_linux_x86_64.sh
```

+ **Method2** :Build clion,this will build only you select.

![img.png](README/img.png)

### Build Target QNX x86_64

+ **Method1** :Run shell command, this will build all libs and application.
``` shell
 build_for_qnx_x86_64.sh
```

+ **Method2** :Run project shell command, this will build all libs and application.
``` shell
 /${HOME}/Proj/Wave3/w3-up1-bsw/build.sh -a x86_64
```

### Build Target QNX aarch64
+ **Method1** :Run shell command, this will build all libs and application.
``` shell
 build_for_qnx_x86_64.sh
```

+ **Method2** :Run project shell command, this will build all libs and application.
``` shell
 /${HOME}/Proj/Wave3/w3-up1-bsw/build.sh -a aarch64
```

## Test
### Lib Test
`There are some test applications for swupdate lib. You can find the test application in the examples.`

Sometimes, we want develop some example application do some component test. 
with the clion ide help, it is easy to do test.

+ create a test_XXXX.cpp in the examples folder.
+ Add a main function into  test_XXXX.cpp.
+ Choose the appcation name in the clion.
![img.png](README/img3.png)
+ Build your test application.
![img.png](README/img4.png)

### Application Test in QEMU
`There a script tool can help deploy applcation in qemu.`

#### Step1: build qnx x86_64 application
```shell
./build_for_qnx_x86_64.sh 
```
Build success
```
/opt/VRTE/R22-04/Tools/cmake/bin/cmake -P cmake_install.cmake
-- Install configuration: "Release"
-- Installing: /mnt/c/Proj/Wave3/w3-up1-bsw/system/swupdate/build/_bin_qnx_x86_64/lib/libswupdate.so
-- Installing: /mnt/c/Proj/Wave3/w3-up1-bsw/system/swupdate/build/_bin_qnx_x86_64/lib/libswupdate.a
-- Installing: /mnt/c/Proj/Wave3/w3-up1-bsw/system/swupdate/build/_bin_qnx_x86_64/bin/otaclient
-- Set runtime path of "/mnt/c/Proj/Wave3/w3-up1-bsw/system/swupdate/build/_bin_qnx_x86_64/bin/otaclient" to ""
make: warning:  Clock skew detected.  Your build may be incomplete.
INFO: Processing console output, might take some time .
INFO: Execution finished without errors
```

#### Step2: deploy qnx x86_64 application

```shell
./tools/run_qemu.sh
```
this shell will start qemu, and deploy ota client into qemu.
![img2.png](README/img2.png)
quick command can help switch between two tmux windows.
```shell
ctrl+b, >
ctrl+b, < 
```

### Unit Test For MPC4

Contain the Unit test for Function Managers of OTAClient & VpkgMangaer & PkgManager
Simulate the Function State Change of Normal OTA Progerss by UT

Usage:
    1. Install gtest
        
        ### download form git and compile it with defaule path
            git clone https://github.com/google/googletest.git
            cd googletest
            mkdir build && cd build
            cmake .. -DBUILD_GMOCK=ON
            make
            sudo make install
        ###
    2. ./build_ut_mpc4.sh





