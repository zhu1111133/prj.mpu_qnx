Overall view
^^^^^^^^^^^^^

.. image:: ../img/jtag_protection/JtagImage1.jpg
   :class: img-zoomable
   :align: center
   :alt:

JTAG can be connected to HSM DAP and HOST DAP.
You can access auth_reg register and auth_ram
sram by HSM DAP, which are used for authentication purposes.
After passing the Host side authentication, JTAG can access the Host
DAP, by which in turn accesses each core as well as the IP.

LifeCycle and Efuse impact on Host Secure Debug
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

+------+------------------------------------+----------------------------+----------+---------+--------------------------+----------+
|  LC  |  Password(Hardware Implementation)                                         |  Software Authentication                      |
+      +------------------------------------+----------------------------+----------+---------+--------------------------+----------+
|      |  Debug_Disable                                                             |  Debug_Disable                                |
+      +------------------------------------+----------------------------+----------+---------+--------------------------+----------+
|      | 2'b00                              | 2'b01                      | 2'b1x    | 2'b00   | 2'b01                    | 2'b1x    |
+======+====================================+============================+==========+=========+==========================+==========+
| ATE  | Enable                             | Enable                     | Disable  | Enable  | Enable                   | Disable  |
+------+------------------------------------+----------------------------+----------+---------+--------------------------+----------+
| HKP  | Enable                             | Enable                     | Disable  | Enable  | Enable                   | Disable  |
+------+------------------------------------+----------------------------+----------+---------+--------------------------+----------+
| RKG  | Enable                             | Enable                     | Disable  | Enable  | Enable                   | Disable  |
+------+------------------------------------+----------------------------+----------+---------+--------------------------+----------+
| HIP  | Enable                             | Enable                     | Disable  | Enable  | Enable                   | Disable  |
+------+------------------------------------+----------------------------+----------+---------+--------------------------+----------+
| OHP  | Enable                             | Enable                     | Disable  | Enable  | Enable                   | Disable  |
+------+------------------------------------+----------------------------+----------+---------+--------------------------+----------+
|  IFD |  Enable                            |  debug authentication key  |  Disable |  Enable |  Software Authentication |  Disable |
+------+------------------------------------+----------------------------+----------+---------+--------------------------+----------+
|  RMA |  Enable                            |  debug authentication key  |  Disable |  Enable |  Software Authentication |  Disable |
+------+------------------------------------+----------------------------+----------+---------+--------------------------+----------+
| RIP  | Disable                            | Disable                    | Disable  | Disable | Disable                  | Disable  |
+------+------------------------------------+----------------------------+----------+---------+--------------------------+----------+

when Debug_Disable is 2'b1x, Debug path is disabled, when LC switched to RIP,Debug path is also disabled.
when Debug_Disable is 2'b00 and lifecycle in states before RIP, Debug path is enabled and no need to be authenticated.
when Debug_Disable is 2'b01,Debug path is enabled for lifecycle range from ATE to OHP;Debug path can be enabled for lifecycle range from IFD to RMA by offering the injected pw.

comment:For series product, in oder to enable jtag protection for lifecyel IFD and RMA, must set the efuse BANK105 bit19_bit18 to 01.

.. image:: ../img/jtag_protection/JtagImage5.jpg

auth_reg and auth_ram introduction
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

auth_reg
++++++++++++++

auth_reg is a register group used for secure Debug,can be used for HW authentication and SW authentication.
The specific use process is encapsulated in T32 scripts.
The following is an introduction to the Debug script.

Offset:

040h-04Ch:The location where the debugger writes password (for hardware authentication), the ciphertext (for symmetric challenge response) in the authentication process.

050h-05Ch:Used to place random numbers generated during software authentication.Debugger can read it and use it to encrypt(for symmetric challenge responses) or sign (for asymmetric challenge responses). Also used to place the UID.

060h:used to place authentication instruction from debugger.

bit9:Command to get the UID

bit8:Key type used when symmetric authentication, 1 is an AES key and 0 is an SM4 key

bit[7:5]:The Debug area that needs to be opened. 2'b01 is Host Debug.

bit[4:3]:The authentication mode. 2'b00 is password authentication, 2'b01 is symmetric challenge response authorization, and 2'b10 is asymmetric challenge response authorization.

bit[2:1]:Instructions in progress. 2'b00 is getting random numbers, 2'b01 is opening the Debug path, 2'b10 is closing the Debug path, and 2'b11 is authenticating certificate(valid only in asymmetric challenge responses)

064h:Used to record the current authorization status.

bit[22]:Configuration error. The previous instruction was not legal

bit[21]:Gets the random number result. Getting random numbers fails when the value is 1

bit[20]:Certificate verification results. When the value is 1, the certificate is verified to pass

bit[18]:Host debug result. When the value is 1, host debug passes.

068h:Debug instruction processing status flag. When the value is 1, the previous instruction is being processedm

06Ch:The hardware authentication enable flag bit. When writing 1, the hardware authentication is triggered.

350h:The software authentication enable flag bit. When writing 1, the software authentication is triggered.

auth_ram
++++++++++++++++++

Auth_ram is a SRAM used primarily to place long data generated during authentication.
For asymmetric authentication, you can use to place certificates, random numbers, and signatures used in asymmetric authentication.

Authentication process
^^^^^^^^^^^^^^^^^^^^^^^

Use Password for authentication
+++++++++++++++++++++++++++++++

How to do it:

Take the Lauderbach debugger as an example.

.. image:: ../img/jtag_protection/JtagImage2.jpg
   :class: img-zoomable
   :align: center
   :alt:

The tools required are shown in the figure above.

Start by executing j6e_hsm_auth.cmm to turn on Debug permission control for Host

Then execute j6e_attach_MCU.cmm to connect to the Host core

Changes to Debug content

When LC enters IFD and RMA, it requires key authentication to open the Debug path.
The j6e_hSM_auth.cmm content needs to be updated to write the debug authentication
key written in Efuse to the Password register before triggering hardware authentication.

Introduction to the content

The contents of j6e_hSM_auth.cmm:
The authentication is performed by accessing auth_reg.When LC is in IFD or RMA,the operation is to write the appropriate authentication instructions to the register,
then config the authentication mode to host password authentication and then trigger hw authentication.

1) set the pw:
    Data.Set APB3:0x24715040 %Long 0xe3afaee6
    Data.Set APB3:0x24715044 %Long 0x975847bd
    Data.Set APB3:0x24715048 %Long 0x59e32fd2
    Data.Set APB3:0x2471504c %Long 0x1394abc3
2) send authentication cmd
    Data.Set APB3:0x24715060 %Long 0x00000022
3) Trigger HW Authentication
    Data.Set APB3:0x2471506c %Long 0x1

The contents of j6e_attatch_mcu.cmm:
It connects the MCU, turns on various debug switches, configures the environment, and downloads the MCU image

Efuse bit used for debug
^^^^^^^^^^^^^^^^^^^^^^^^

+---------------+------------------------------------------------------+--------------------------+
| Bank number   | Description                                          | Region name              |
+===============+======================================================+==========================+
| bank65-bank68 | debug authentication key                             | debug authentication key |
+---------------+------------------------------------------------------+--------------------------+
|  bank105      |  [18:19]:Debug_Disable                               |  CustomerConfBank105     |
|               |                                                      |                          |
|               |  00:enable debug without authentication              |                          |
|               |                                                      |                          |
|               |  01: enable debug when authentication passed         |                          |
|               |                                                      |                          |
|               |  1x: disable debug                                   |                          |
|               |                                                      |                          |
|               |  [20:21]:Debug_Method_Select                         |                          |
|               |                                                      |                          |
|               |  00:magic number password authentication             |                          |
|               |                                                      |                          |
|               |  Others: symmetric challenge-response authentication |                          |
|               |                                                      |                          |
|               |  [26:27]:hsm_debug_disable                           |                          |
|               |                                                      |                          |
|               |  00:enable HSM debug                                 |                          |
|               |                                                      |                          |
|               |  Others: disable HSM debug                           |                          |
|               |                                                      |                          |
|               |  [28]:gpu_dbgen_disable                              |                          |
|               |                                                      |                          |
|               |  0:gpu dbgen enable                                  |                          |
|               |                                                      |                          |
|               |  1:gpu dbgen disable                                 |                          |
|               |                                                      |                          |
|               |  [29]:gpu_niden_disable                              |                          |
|               |                                                      |                          |
|               |  0:gpu niden disable enable                          |                          |
|               |                                                      |                          |
|               |  1:gpu niden disable                                 |                          |
+---------------+------------------------------------------------------+--------------------------+
|  bank106      |  [0]:cpu_mp4_dbgen_disable                           |  CustomerConfBank106     |
|               |                                                      |                          |
|               |  0:MP4 A78 dbgen enable                              |                          |
|               |                                                      |                          |
|               |  1:MP4 A78 dbgen disable                             |                          |
|               |                                                      |                          |
|               |  [1]:cpu_mp4_niden_disable                           |                          |
|               |                                                      |                          |
|               |  0:MP4 A78 niden enable                              |                          |
|               |                                                      |                          |
|               |  1:MP4 A78 niden disable                             |                          |
|               |                                                      |                          |
|               |  [2]:cpu_mp4_spiden_disable                          |                          |
|               |                                                      |                          |
|               |  0:MP4 A78 spiden enable                             |                          |
|               |                                                      |                          |
|               |  1:MP4 A78 spiden disable                            |                          |
|               |                                                      |                          |
|               |  [3]:cpu_mp4_spniden_disable                         |                          |
|               |                                                      |                          |
|               |  0:MP4 A78 spniden enable                            |                          |
|               |                                                      |                          |
|               |  1:MP4 A78 spniden disable                           |                          |
|               |                                                      |                          |
|               |  [15]:cpu_mp2_dbgen_disable                          |                          |
|               |                                                      |                          |
|               |  0:MP2 A78 dbgen enable                              |                          |
|               |                                                      |                          |
|               |  1:MP2 A78 dbgen disable                             |                          |
|               |                                                      |                          |
|               |  [16]:cpu_mp2_niden_disable                          |                          |
|               |                                                      |                          |
|               |  0:MP2 A78 niden enable                              |                          |
|               |                                                      |                          |
|               |  1:MP2 A78 niden disable                             |                          |
|               |                                                      |                          |
|               |  [17]:cpu_mp2_spiden_disable                         |                          |
|               |                                                      |                          |
|               |  0:MP2 A78 spiden enable                             |                          |
|               |                                                      |                          |
|               |  1:MP2 A78 spiden disable                            |                          |
|               |                                                      |                          |
|               |  [18]:cpu_mp2_spniden_disable                        |                          |
|               |                                                      |                          |
|               |  0:MP2 A78 spniden enable                            |                          |
|               |                                                      |                          |
|               |  1:MP2 A78 spniden disable                           |                          |
|               |                                                      |                          |
|               |  [20]:cpu_csight_dbgen_disable                       |                          |
|               |                                                      |                          |
|               |  0:cpu csight dbgen enable                           |                          |
|               |                                                      |                          |
|               |  1:cpu csight dbgen disable                          |                          |
|               |                                                      |                          |
|               |  [21]:cpu_csight_niden_disable                       |                          |
|               |                                                      |                          |
|               |  0:cpu csight niden enable                           |                          |
|               |                                                      |                          |
|               |  1:cpu csight niden disable                          |                          |
|               |                                                      |                          |
|               |  [22]:cpu_csight_spiden_disable                      |                          |
|               |                                                      |                          |
|               |  0:cpu csight spiden enable                          |                          |
|               |                                                      |                          |
|               |  1:cpu csight spiden disable                         |                          |
|               |                                                      |                          |
|               |  [23]:cpu_csight_spniden_disable                     |                          |
|               |                                                      |                          |
|               |  0:cpu csight spniden enable                         |                          |
|               |                                                      |                          |
|               |  1:cpu csight spniden disable                        |                          |
|               |                                                      |                          |
|               |  [24]:vdsp_dbgen_disable                             |                          |
|               |                                                      |                          |
|               |  0:vdsp Q8 dbgen enable                              |                          |
|               |                                                      |                          |
|               |  1:vdsp Q8 dbgen disable                             |                          |
|               |                                                      |                          |
|               |  [25]:vdsp_niden_disable                             |                          |
|               |                                                      |                          |
|               |  0:vdsp Q8 niden enable                              |                          |
|               |                                                      |                          |
|               |  1:vdsp Q8 niden disable                             |                          |
|               |                                                      |                          |
|               |  [26]:vdsp_spiden_disable                            |                          |
|               |                                                      |                          |
|               |  0:vdsp Q8 spiden enable                             |                          |
|               |                                                      |                          |
|               |  1:vdsp Q8 spiden disable                            |                          |
|               |                                                      |                          |
|               |  [27]:vdsp_spniden_disable                           |                          |
|               |                                                      |                          |
|               |  0:vdsp Q8 spniden enable                            |                          |
|               |                                                      |                          |
|               |  1:vdsp Q8 spniden disable                           |                          |
|               |                                                      |                          |
|               |  [28]:vdsp_csight_dbgen_disable                      |                          |
|               |                                                      |                          |
|               |  0:vdsp csight dbgen enable                          |                          |
|               |                                                      |                          |
|               |  1:vdsp csight dbgen disable                         |                          |
|               |                                                      |                          |
|               |  [29]:vdsp_csight_niden_disable                      |                          |
|               |                                                      |                          |
|               |  0:vdsp csight niden enable                          |                          |
|               |                                                      |                          |
|               |  1:vdsp csight niden disable                         |                          |
|               |                                                      |                          |
|               |  [30]:vdsp_csight_spiden_disable                     |                          |
|               |                                                      |                          |
|               |  0:vdsp csight spiden enable                         |                          |
|               |                                                      |                          |
|               |  1:vdsp csight spiden disable                        |                          |
|               |                                                      |                          |
|               |  [31]:dap_dbgen_disable                              |                          |
|               |                                                      |                          |
|               |  0:dap dbgen enable                                  |                          |
|               |                                                      |                          |
|               |  1:dap dbgen disable                                 |                          |
+---------------+------------------------------------------------------+--------------------------+
|  bank107      |  [0]:dap_niden_disable                               |  CustomerConfBank106     |
|               |                                                      |                          |
|               |  0: dap niden enable                                 |                          |
|               |                                                      |                          |
|               |  1: dap niden disable                                |                          |
|               |                                                      |                          |
|               |  [1]:dap_spiden_disable                              |                          |
|               |                                                      |                          |
|               |  0: dap spiden enable                                |                          |
|               |                                                      |                          |
|               |  1: dap spiden disable                               |                          |
|               |                                                      |                          |
|               |  [2]:dap_spniden_disable                             |                          |
|               |                                                      |                          |
|               |  0: dap spniden enable                               |                          |
|               |                                                      |                          |
|               |  1: dap spniden disable                              |                          |
|               |                                                      |                          |
|               |  [3]:mcu_clu0_dbgen_disable                          |                          |
|               |                                                      |                          |
|               |  0:mcu clu0 dbgen enable                             |                          |
|               |                                                      |                          |
|               |  1:mcu clu0 dbgen disable                            |                          |
|               |                                                      |                          |
|               |  [4]:mcu_clu0_niden_disable                          |                          |
|               |                                                      |                          |
|               |  0:mcu clu0 niden enable                             |                          |
|               |                                                      |                          |
|               |  1:mcu clu0 niden disable                            |                          |
|               |                                                      |                          |
|               |  [5]:mcu_clu0_hiden_disable                          |                          |
|               |                                                      |                          |
|               |  0:mcu clu0 hiden enable                             |                          |
|               |                                                      |                          |
|               |  1:mcu clu0 hiden disable                            |                          |
|               |                                                      |                          |
|               |  [6]:mcu_clu0_hniden_disable                         |                          |
|               |                                                      |                          |
|               |  0:mcu clu0 hniden enable                            |                          |
|               |                                                      |                          |
|               |  1:mcu clu0 hniden disable                           |                          |
|               |                                                      |                          |
|               |  [7]:mcu_clu1_dbgen_disable                          |                          |
|               |                                                      |                          |
|               |  0:mcu clu1 dbgen enable                             |                          |
|               |                                                      |                          |
|               |  1:mcu clu1 dbgen disable                            |                          |
|               |                                                      |                          |
|               |  [8]:mcu_clu1_niden_disable                          |                          |
|               |                                                      |                          |
|               |  0:mcu clu1 niden enable                             |                          |
|               |                                                      |                          |
|               |  1:mcu clu1 niden disable                            |                          |
|               |                                                      |                          |
|               |  [9]:mcu_clu1_hiden_disable                          |                          |
|               |                                                      |                          |
|               |  0:mcu clu1 hiden enable                             |                          |
|               |                                                      |                          |
|               |  1:mcu clu1 hiden disable                            |                          |
|               |                                                      |                          |
|               |  [10]:mcu_clu1_hniden_disable                        |                          |
|               |                                                      |                          |
|               |  0:mcu clu1 hniden enable                            |                          |
|               |                                                      |                          |
|               |  1:mcu clu1 hniden disable                           |                          |
|               |                                                      |                          |
|               |  [15]:boundaryscan_disable                           |                          |
|               |                                                      |                          |
|               |  0:boundary scan enable                              |                          |
|               |                                                      |                          |
|               |  1:boundary scan disable                             |                          |
|               |                                                      |                          |
|               |  [16]:cmn_niden_disable                              |                          |
|               |                                                      |                          |
|               |  0: cmn niden enable                                 |                          |
|               |                                                      |                          |
|               |  1: cm niden disable                                 |                          |
|               |                                                      |                          |
|               |  [17]:cmn_spniden_disable                            |                          |
|               |                                                      |                          |
|               |  0: cmn spniden enable                               |                          |
|               |                                                      |                          |
|               |  1: cm spniden disable                               |                          |
|               |                                                      |                          |
|               |  [18]:cmn_dbgen_disable                              |                          |
|               |                                                      |                          |
|               |  0: cmn dbgen enable                                 |                          |
|               |                                                      |                          |
|               |  1: cmn dbgen disable                                |                          |
|               |                                                      |                          |
|               |  [19]:cmn_spiden_disable                             |                          |
|               |                                                      |                          |
|               |  0: cmn spiden enable                                |                          |
|               |                                                      |                          |
|               |  1: cm spiden disable                                |                          |
+---------------+------------------------------------------------------+--------------------------+

