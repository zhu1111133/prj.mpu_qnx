#########################
Watchdog Interface Manual
#########################

This manual describes the interface between PHM daemon and a Watchdog device driver as well as the assumed operations to be supported by the device.
used by PHM.

PHM assumes that the interface to HW driver is via a device file. This device file path is given to PHM via a 
configuration parameter.

.. note::
   PHM currently supports only simple watchdog.

**********************
Watchdog Configuration
**********************

The configuration of watchdog(s) is described in :doc:`product_doc` under the section :ref:`Watchdog Usage`


***************************************
Assumed watchdog device file operations
***************************************

The following standard file operations shall be used by a resource manager to interface with the HW watchdog.

Enable watchdog:
================

   Enabling of watchdog is assumed to be done via either of the two following sequences :

    1. Sequence 1: std POSIX open() and ioctl() system call using WDIOC_SETOPTIONS and WDIOS_ENABLECARD

    2. Sequence 2: std POSIX open() and write() of any character to the device file shall enable the watchdog

    **Sequence 1:**
    
      **Opening a device file:** 
   
      .. code-block:: cpp

         int open(const char* pathName, int flags) noexcept;

      -  Parameters: 

            1. pathName - the path to the device file to be opened, 
            2. flags - the flag to indicate whether to open with read or write access

      -  Assumed Behaviour: The watchdog device file is opened and thus the watchdog will be activated by the driver.

      **Set the EnableCard Option:**

      .. code-block:: cpp
   
         int ioctl(int fd, unsigned long request, int* payload);

      -  Parameters: 

            1. fd - the open file descriptor on which the operation is to be made
            2. request - WDIOC_SETOPTIONS
            3. payload - WDIOS_ENABLECARD

      -  Assumed Behaviour: 

          Enables the watchdog by writing WDIOS_ENABLECARD in /dev/watchdog file using ioctl the watchdog timer shall be activated.

    **Sequence 2:**

      **Opening a device file:** 
   
      .. code-block:: cpp

         int open(const char* pathName, int flags) noexcept;

      -  Parameters: 

            1. pathName - the path to the device file to be opened, 
            2. flags - the flag to indicate whether to open with read or write access

      -  Assumed Behaviour: The watchdog device file is opened and thus the watchdog will be activated by the driver.

      **Write a character into device file:**

      .. code-block:: cpp

         int write(int fd, const void *buf, size_t count);
      
      -  Parameters: 
      
            1. fd - the open file descriptor on which the operation is to be made
            2. buf -  data to be written (any character , in this case)
            3. count - length of the data

      -  Assumed Behaviour: 

          Enables the watchdog by writing WDIOS_ENABLECARD in /dev/watchdog file using ioctl the watchdog timer shall be activated.

Set timeout:
============

   This shall be done via the std POSIX ioctl() system call using the request WDIOC_SETTIMEOUT.

   .. code-block:: cpp

      int ioctl(int fd, unsigned long request, int* payload);

-  Parameters:

      1. fd - the open file descriptor on which the operation is to be made
      2. request - WDIOC_SETTIMEOUT
      3. payload - pointer to the timeout value to be set

-  Assumed Behaviour:

      The watchdog timeout value is changed via this API. 
      The timeout value unit differs for QNX (milliseconds) and Linux (seconds).
      When the timeout 0 is passed, the watchdog driver / resource manager shall expire the watchdog immediately.

      .. note::
         Timeout should be a non-negative value, see maxTimeout for the valid range of timeouts that are supported by PHM configuration.

      .. note::
         During startup, reconfiguration of watchdog timeout is verified only for QNX. This functionality for Linux 
         is to be verified by user.

Get timeout:
============

   This shall be done via the std POSIX ioctl() system call using the request WDIOC_GETTIMEOUT.

   .. code-block:: cpp
   
      int ioctl(int fd, unsigned long request, int* payload);

-  Parameters: 

      1. fd - the open file descriptor on which the operation is to be made
      2. request - WDIOC_GETTIMEOUT
      3. payload - pointer to the timeout value to be obtained

-  Assumed Behaviour: 

      The already set watchdog timeout value is obtained via this API call.
      The timeout value unit differs for QNX (milliseconds) and Linux (seconds).

Get remaining time:
===================

   This shall be done via the std POSIX ioctl() system call using the request WDIOC_GETTIMELEFT.

   .. code-block:: cpp
   
      int ioctl(int fd, unsigned long request, int* payload);

-  Parameters: 

      1. fd - the open file descriptor on which the operation is to be made
      2. request - WDIOC_GETTIMELEFT
      3. payload - pointer to the timeout value to be obtained

-  Assumed Behaviour: 

      This returns the the actual time left before a reset is triggered by watchdog. 
      The return argument is an integer representing the timeout in milliseconds(for QNX) and seconds(for Linux). 

      .. note::
         Getting remaining time of watchdog is verified only for QNX. This functionality for Linux is to be verified 
         by user.

Service Watchdog:
=================

   This shall be done via the std POSIX ioctl() system call using the request WDIOC_KEEPALIVE.

   .. code-block:: cpp
   
      int ioctl(int fd, unsigned long request, int* payload);

-  Parameters: 

      1. fd - the open file descriptor on which the operation is to be made
      2. request - WDIOC_KEEPALIVE
      3. payload - ignored

-  Assumed Behaviour: 

      Used to kick/feed the watchdog, to prevent it from causing an unintentional reset.

Disable watchdog:
=================

   Disabling of watchdog is assumed to be done via one of the following sequences :

      1. Sequence 1: In case magic close option is configured, then write() system call with "V" followed by ioctl() 
         system call using WDIOC_SETOPTIONS and WDIOS_DISABLECARD and std POSIX close() call

      2. Sequence 2: ioctl() system call using WDIOC_SETOPTIONS and WDIOS_DISABLECARD and std POSIX close() call
    
      3. Sequence 3: std POSIX close() call

    **Sequence 1:**
      
      **Write the magic close character into device file:**

      .. code-block:: cpp

         int write(int fd, const void *buf, size_t count);
      
      -  Parameters: 

            1. fd - the open file descriptor on which the operation is to be made
            2. buf - "V"
            3. count - 2

      -  Assumed Behaviour: 

            When a "V" character is written to the /dev/watchdog file, it is an indication that the watchdog timer shall be deactivated.

      **Set the Disable Card option:**

      .. code-block:: cpp
   
         int ioctl(int fd, unsigned long request, int* payload);

      -  Parameters: 
        
            1. fd - the open file descriptor on which the operation is to be made
            2. request - WDIOC_SETOPTIONS
            3. payload - WDIOS_DISABLECARD

      -  Assumed Behaviour: 

            Disables the watchdog by writing WDIOS_DISABLECARD in /dev/watchdog file using ioctl the watchdog timer shall be turned off.

      **Close the device file:**

      .. code-block:: cpp  

         int close(int fd);

      -  Parameters: fd - the open file descriptor on which the operation is to be made
               
      -  Assumed Behaviour: 

            Closing the already open file descriptor will disable the watchdog.

      .. note:: 
         If the NOWAYOUT configuration option is set, then the watchdog cannot be disabled.

***********
References:
***********

- https://www.kernel.org/doc/Documentation/watchdog/watchdog-api.txt
- https://man7.org/linux/man-pages/man2/ioctl.2.html
- https://man7.org/linux/man-pages/man2/open.2.html 
- https://man7.org/linux/man-pages/man2/close.2.html 
- https://man7.org/linux/man-pages/man2/write.2.html 







 