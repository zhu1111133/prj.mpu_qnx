# Introduction
Denso SomeIP protocol library

# Getting Started
TODO: Guide users through getting your code up and running on their own system. In this section you can talk about:
1.	Installation process
2.	Software dependencies
3.	Latest releases
4.	API references

# Build and Test

## Docker-based build

Please check the ./dev/README.md for documentation on this.

## Dependencies
### Installed Tools
- Host PC is a Linux machine (Tested on an Ubuntu 18.04.04 LTS derivative)
- cmake (Version > 3.13, we're using 3.13.1)
### Obtain sources
git clone https://gitlab.adit-cloud.com/vrte/vsomeip

### Obtain dependent packages and libraries
Select correct target packages (i.e. x86_64 for testing with vmware or qemu)  
Packages shall be extracted to a folder in the source repository, called _dep_QNX_x86_64  
Tools shall be extracted to another folder in the source repository, called _tools  
  
- x86_64 QNX build  
Binaries in dependencies.ini needed to be copied from https://artifactory.adit-cloud.com/artifactory/webapp/#/artifacts/browse/tree/General/vrte-bin-external/Packages/x86_64/QNX manually.  
  
[SW:Bosch]  
ara-core  
dev-aap-ara-log  
dev-aap-dlt  
exm-aap-execution-manager  
ecucfg-aap-ecu-configuration  
safe-json-parser  
  
[SW:OSS]  
boost  
  
[Tools]  
googletest  
Please use attached binary of https://jira.adit-cloud.com/browse/VRTEWPK-136  
Currently wrong binary (aarch64) uploaded on ADIT artifactory.  
  
[Tools:Commercial]  
qnx-sdk
  
[Misc]  
https://confluence.adit-cloud.com/download/attachments/40436083/qnx_toolchain_file_gcc_ntox86_64?version=1&modificationDate=1602640092357&api=v2  

e.g.  
<pre>
unzip -d com-aap-communication-manager/_dep_QNX_x86_64 '*.zip'
cp qnx_toolchain_file_gcc_ntox86_64 com-aap-communication-manager/_misc/cmake-toolchain
</pre>

## Build and Install
### Execute followings
<pre>
source ~/qnx700/qnxsdp-env.sh  
export RB_VRTE_dependencies=~/path/to/_dep_QNX_x86_64/  
</pre>
### Build
- Create a bin and build folder : _bin_qnx_x86_64  and _build
- Enter the _build folder
- Call cmake with the following call  
<pre>
[x86_64]  
cmake -DCMAKE_TOOLCHAIN_FILE=../_misc/cmake-toolchain/qnx_toolchain_file_gcc_ntox86_64 -DLOG_OFF=1 ../  
[arch64]  
cmake -DCMAKE_TOOLCHAIN_FILE=../_misc/cmake-toolchain/qnx_toolchain_file_gcc_ntoaarch64le -DLOG_OFF=1 ../  
</pre>
- Make and install
<pre>
make DESTDIR=~/path/to/com-aap-communication-manager/_bin_qnx_x86_64 install
</pre>

### These files should be installed to _bin_qnx_x86_64
<pre>
.
├── rb-com
│   └── bin
│       └── service_discovery_manager
└── usr
    ├── include
    │   └── com-someip
    │       ├── application.h
    │       ├── application_manager.h
    │       ├── constants.h
    │       ├── defines.h
    │       ├── enumeration_types.h
    │       ├── handler_types.h
    │       ├── message.h
    │       ├── payload.h
    │       └── primitive_types.h
    └── lib
        ├── cmake
        │   └── com-someip
        │       ├── com-someipCMakeConfig.cmake
        │       ├── com-someipConfig.cmake
        │       └── com-someipConfigVersion.cmake
        ├── libcom-someip-ipc.so
        └── libcom-someip.so

8 directories, 15 files  
</pre>

# Contribute
Currently this is Denso project. 
