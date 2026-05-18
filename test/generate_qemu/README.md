# QEMU Automation Scripts for QNX ARMv8

This document explains setting up emulated MPU in PC environment. This document also explains details about scripts and utilities to automate the setup, configuration, and execution of QEMU for QNX ARMv8 development environment. QEMU environment is used here to emulate MPU.

## 1.	Setup:

The diagram below illustrates the overall setup for running MPU in QEMU with QNX ARMv8 in the MPC4 project. In this setup, both the QNX operating system and the VRTE are emulated inside the QEMU virtual machine. The host machine launches QEMU, which simulates the ARMv8 hardware platform required for QNX and VRTE. Network bridges and tap interfaces are configured to enable communication between the host and the QEMU guest, supporting use cases such as remote debugging, file transfer, and application testing. This setup allows developers to validate and test both QNX and VRTE features in a virtualized environment, without the need for physical hardware.

![Setup Diagram](images/setup.png)

#### What is available and not available:
* VRTE/QNX/AOS/netcom_test_producer/netcom_test_consumer available
* APP/Viper (Grey block) can not integration because the repo do not this component
*  Other (black block) Not available for QEMU
## 2.	Prerequisite

##### Need to have license QNX 8.
##### Add SDP Path for QNX Toolkit
 
![Add SDP PATH for QNX toolkit extension](images/SDP_PATH.png)

##### Creating QEMU environment
**Way 1**: Build binary by yourself  

1. Build the repo based on the MPC4 variant you want to test

**Way 2**: Use QEMU binary from artifact

Both ways need to run:
1. cd ~/mnt/ws/test/generate_qemu  
2. Need to run first time to generate QEMU  
       ./install_target_package.sh

### Usecase 1: Run netcom-gateway
1. cd ~/mnt/ws/test/generate_qemu  
2. ./qemu_armv8_qnx8.sh  
Below diagram shows all the process of netcom-gateway QEMU start  
 
 ![PID inside QEMU](images/PID.png)  
3. cd ~/mnt/ws/test/generate_qemu/SignalSync  
4. bash run_mpweb_flow.sh  
5. open web explore and access to:      http://localhost:8123  
You can interact with Valout by changing the value in the GUI

 ![PID inside QEMU](images/Singal_Dashboard.png)


### Use case 2: Debug application

With this debug setup, it establishes a robust workflow for developing and debugging applications for a QNX operating system running on an ARMv8 architecture, virtualized using QEMU. This powerful configuration allows developers to debug on their own machine, providing a convenient and efficient environment for testing and troubleshooting embedded QNX applications.

#### a. Connect to QEMU
 ![Connect to QEMU](images/Connected_QEMU.png)
 
#### b. Launch/Debug/Attach Application
Developer can attach debugger to the running process inside QEMU environment. 

![How to debug](images/debug.png)





