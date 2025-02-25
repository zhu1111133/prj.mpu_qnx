Security Compiler Options Recommended
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
===========================    ===============================================================================================    ========
Option                         Description                                                                                        Domain
===========================    ===============================================================================================    ========
-fPIC                          Compile a library as position-independent code (PIC).                                              SOC
-fPIE                          Compile an executable as position-independent                                                      SOC

                               (position-independent executable (PIE)).
-fstack-protector-strong       Inserts a stack cookie onto the stack frame for                                                    SOC
                               vulnerable functions, to protect against stack buffer overflow
--D_FORTIFY_SOURCE=2           Enables fortified system functions with more stringent parameter validation                        SOC
                               Enabled by default with QNX Neutrino compile utilities.
-Wl,-z,relro -Wl,-z,now        Enable Full RELRO (Relocation Read-Only). See “RELRO” in “Security features for developers”.       SOC

                               Enabled by default with QNX Neutrino compile utilities.
-Wl,-z,defs                    Prevents undefined symbols in object files.                                                        SOC
ALSR                           ASLR is built-in to the system and enabled by starting procnto with the -mr option.                SOC
===========================    ===============================================================================================    ========

Security Compiler Options Check
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
Scripts to check the security compiler options
++++++++++++++++++++++++++++++++++++++++++++++
`QNX_secure_compiler_integration_script.sh <https://inside-docupedia.bosch.com/confluence/download/attachments/2297065755/QNX_secure_compiler_integration_script.sh?version=2&modificationDate=1669778807000&api=v2>`_

`checksec.sh <https://inside-docupedia.bosch.com/confluence/download/attachments/2297065755/checksec.sh?version=2&modificationDate=1669778813000&api=v2>`_

`report_analysis.py <https://inside-docupedia.bosch.com/confluence/download/attachments/2297065755/report_analysis.py?version=2&modificationDate=1669778816000&api=v2>`_

Host Environment Set-Up
+++++++++++++++++++++++
Virtual Box (Ubuntu/Linux) which contains the build binary is required.

Steps To Check
++++++++++++++++
- Copy the files QNX_secure_compiler_integration_script.sh, report_analysis.py and checksec.sh to the required path in the Host PC(Linux)

  .. note::

    `QNX_secure_compiler_integration_script.sh <https://inside-docupedia.bosch.com/confluence/download/attachments/2297065755/QNX_secure_compiler_integration_script.sh?version=2&modificationDate=1669778807000&api=v2>`_,
    `checksec.sh <https://inside-docupedia.bosch.com/confluence/download/attachments/2297065755/checksec.sh?version=2&modificationDate=1669778813000&api=v2>`_,
    `report_analysis.py <https://inside-docupedia.bosch.com/confluence/download/attachments/2297065755/report_analysis.py?version=2&modificationDate=1669778816000&api=v2>`_
    can be download from here.


- Execute the scripts in given order below

  .. note::

    Please make sure the report file "report.csv" is closed before running the scripts, otherwise, generation of the report will fail.

  ::

      QNX_secure_compiler_integration_script.sh --check_other_options <Absolute Path to the Build Directory>
      For example: ./QNX_secure_compiler_integration_script.sh --check_other_options ~/WAVE3/w3-up1-bsw/system/vrte/build/WAVE3.3_P/debug/_bin_qnx_aarch64/out/opt
      This step checks the RELRO, STACK CANARY, PIE, FORTIFY options for QNX Binaries & Libraries in the Build system

- Check the report.

  Report will be generated in the same folder of the check scripts.
