System Mode Management
~~~~~~~~~~~~~~~~~~~~~~~

System Mode Management interface
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Mode Switch
------------

EcuModeTriggerOut of EcuModeType (get notify)

Output Parameter:

- **EcuModeType**:

  .. code-block:: c

      struct EcuModeType {
          SysModes of vector_sys_mode;
      }

- **SysModeType** (enum of uint8_t):

  .. code-block:: c

      enum SysModeType {
          kSysModeNormal          = 0,  // SysMode Normal
          kSysModeHOL             = 1,  // SysMode HOL
          kSysModeHIL             = 2,  // SysMode HIL
          kSysModeSWUpdate        = 3,  // SysMode SWUpdate
          kSysModeDV              = 4,  // SysMode DV
          kSysModeCF              = 5,  // SysMode CF
          kSysModeEOL             = 6,  // SysMode EOL
          kSysModeRCM             = 7,  // SysMode RCM
          kSysModeInvalid         = 0xFE,// SysMode InValid
          kSysModeReserved        = 0xFF // SysMode Reserved
      }

Mode Request
SysModeRequest of SysModeType (set)