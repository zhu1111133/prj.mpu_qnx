.. _qnx_bsp_generic:

QNX BSP generic requirement
===============================

The following chapter describes all requirements for `QNX BSP`.

.. req-sw:: BSP structure and contents
   :id: REQ_SW_QNXBSP_GENERIC_01
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: draft
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start. 
                              2)Connect QNX console by UART serial port or ethernet SSH port. 
                              3)Using command "cat /etc/version" and "cat /sys/class/boardinfo/adc_boardid"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   All QNX BSPs use the same basic directory structure, with variations to accommodate the needs of the different supported board architectures and variations, and the components needed for particular implementations.
   
   For most BSP components, QNX provides both the binary files and the source code. However, if there are restrictions on the distribution of the source code, only the binary files are made available. The About this BSP chapter of every BSP User's Guide lists the BSP components and specifies which ones are provided as binary files only.
   
   If you use the QNX Momentics IDE to extract the BSP contents, the IDE places the contents in the directory you specify when you import the BSP archive. Unless you specify otherwise, the IDE uses a subdirectory in the ide-version-workspace directory of your host system (see the IDE User's Guide).
