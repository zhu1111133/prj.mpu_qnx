
######################################
Product Documentation Saf-Psx-Watchdog
######################################

************
Introduction
************

Saf-Psx-Watchdog is a virtual watchdog driver implementation for QNX that opens a device file providing a watchdog 
device API.
The virtual watchdog is only used for internal testing of the Platform Health Manager and only does logging to syslog. 
There is no interaction with any hardware. This is not intended for production use.

***********
Interaction
***********

The virtual watchdog device driver creates a /dev/watchdog device file which is used by the Platform Health Manager to 
interact with a watchdog device.

*******************************
Features / Main Functionalities
*******************************

Supported Features
===================

As soon as the watchdog driver executable is started /dev/watchdog device file is exposed.

Multiple different watchdogs can be configured by setting the environment variable WDG.
  Example:
    ./rb-watchdog  -->  will create /dev/watchdog
    WDG=1 ./rb-watchdog  -->  will create /dev/watchdog1
    WDG=2 ./rb-watchdog  -->  will create /dev/watchdog2
    WDG=3 ./rb-watchdog  -->  will create /dev/watchdog3
    ...

The virtual watchdog driver provides the following user options:

1. Watchdog Activation:
   When a user application opens the /dev/watchdog file the watchdog timer will be activated 
   with longest timeout possible. This will start a thread with priority 8, which simulates an 
   actual hardware watchdog: decreasing the reload value every 5 ms.

2. Enable watchdog:
    When the user application enables the watchdog by writing WDIOS_ENABLECARD in /dev/watchdog 
    file using ioctl the hardware watchdog shall be activated with longest timeout possible. 
    Function returns EOK on successful watchdog enable.

3. Disable watchdog:
    When the user application disables the watchdog by writing WDIOS_DISABLECARD in /dev/watchdog 
    file using ioctl the hardware watchdog shall be disbled. Function returns EOK on successful 
    watchdog disable.

4. Set watchdog timeout:
    User application can set the desired watchdog timeout with the WDIOF_SETTIMEOUT ioctl command. 
    The argument is an integer representing the timeout in milliseconds. Function returns EOK when 
    watchdog timeout is set successfully.
    Note: Timeout should be a positive value

5. Get watchdog timeout:
    User application can request the current watchdog timeout set using the WDIOC_GETTIMEOUT 
    ioctl command. The return argument is an integer representing the timeout in milliseconds.

6. Get watchdog timeout left:
    User application can request the actual time left before a reset is triggered by watchdog 
    using the WDIOC_GETTIMELEFT ioctl command. The return argument is an integer representing 
    the timeout in milliseconds. Trigger go off before the actual time they will reset the system

7. Watchdog deactivation:
   When a user application writes a "V" character to the /dev/watchdog file and before writing 
   any other character closes the file, the hardware watchdog shall be deactivated. 

Not supported features
======================

**ioctl commands**:

* WDIOC_GETSTATUS	
* WDIOC_GETBOOTSTATUS	
* WDIOC_GETTEMP	
* WDIOC_SETPRETIMEOUT	
* WDIOC_GETPRETIMEOUT	

********
API List
********

The only API is the interaction with the /dev/watchdog device file.
See https://www.kernel.org/doc/Documentation/watchdog/watchdog-api.txt for an API description.

*****************************
Configuration and Integration
*****************************

1. Start rb-watchdog executable.
2. Open the /dev/watchdog device file to activate the watchdog
