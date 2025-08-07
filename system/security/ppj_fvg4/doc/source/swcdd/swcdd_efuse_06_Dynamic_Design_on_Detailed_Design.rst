Efuse Bank Items
^^^^^^^^^^^^^^^^^^^
============ ======================================= ========================== ============ ==================================================================================
Bank Number  Description                             Region name                RegionType   value in efuse_keyregion.json for Jetour Project
============ ======================================= ========================== ============ ==================================================================================
65-68        host debug password/key                 secure_csight_auth_passwd  KeyStr       Device Individual, update by diag. value got from KMS.
69~72        reserved                                reserved                   N.A.         0
73~76        KTK                                     KTK                        KeyStr       Update by diag. value got from KMS.
77~80        BDCD                                    BDCD                       Index        - Index0:TBU
                                                                                             - Index1:TBU
                                                                                             - Index2:TBU
                                                                                             - index3:TBU
81~84        Reserved for customer                   Customer Key 4	            Index        0
85~88        Reserved for customer                   Customer Key 5	            Index        0
89~92        Reserved for customer                   Customer Key 6	            Index        0
93~96        Reserved for customer                   Customer Key 7	            Index        0
87~100       Reserved for customer                   Customer Key 8	            Index        0
101~104      Reserved for customer                   Customer Key 9	            Index        0
105          customer configure bank                 CustomerConfBank105        Index        TBU
106          customer configure bank                 CustomerConfBank106        Index        TBU
107          customer configure bank                 CustomerConfBank107        Index        TBU
108                                                  CustomerCrcFillStatus      Index        0
109                                                  CustomerCrcMaskStatus      Index        0
110          bank65-bank96 lock bit                  N.A.                       N.A.         N.A.
111          bank97-bank109 lock bit                 N.A.                       N.A.         N.A.
HUK                                                  HUKRegion                  KeyStr       0
FLAGS        HUK_unique_flag                         FLAGRegion                 KeyStr       0x01

             - 0x00: HUK is not device Individual,
               use item HUK as the key value
             - 0x01: HUK is device Individual,
               use trng to generate HUK during
               fuse burning
============ ======================================= ========================== ============ ==================================================================================

Efuse_keyregion.json
^^^^^^^^^^^^^^^^^^^^
File "efuse_keyregion.json" is used to configure the efuse value：
::

    {
        "ChipType": "Fips",
        "KeyRegion_Comment" : "For Index type, it will be written directly to the efuse bank as uint32. For Raw type, it will combine 4 bytes as uint32, and then convert it to little endian before writing",
        "KeyRegion": [
            {
                "RegionName_Comment" : "BDCD",
                "RegionNum" : 3 ,
                "RegionType" : "Index" ,
                "Index0" :"0x0",
                "Index1" :"0x0",
                "Index2" :"0x0",
                "Index3" :"0x0",
                "Lock" : false
            },
            {
                "RegionName_Comment" : "Customer Key 4",
                "RegionNum" : 4 ,
                "RegionType" : "Index" ,
                "Index0" :"0x0",
                "Index1" :"0x0",
                "Index2" :"0x0",
                "Index3" :"0x0",
                "Lock" : false
            },
            {
                "RegionName_Comment" : "Customer Key 5",
                "RegionNum" : 5 ,
                "RegionType" : "Index" ,
                "Index0" :"0x0",
                "Index1" :"0x0",
                "Index2" :"0x0",
                "Index3" :"0x0",
                "Lock" : false
            },
            {
                "RegionName_Comment" : "Customer Key 6",
                "RegionNum" : 6 ,
                "RegionType" : "Index" ,
                "Index0" :"0x0",
                "Index1" :"0x0",
                "Index2" :"0x0",
                "Index3" :"0x0",
                "Lock" : false
            },
            {
                "RegionName_Comment" : "Customer Key 7",
                "RegionNum" : 7 ,
                "RegionType" : "Index" ,
                "Index0" :"0x0",
                "Index1" :"0x0",
                "Index2" :"0x0",
                "Index3" :"0x0",
                "Lock" : false
            },
            {
                "RegionName_Comment" : "Customer Key 8",
                "RegionNum" : 8 ,
                "RegionType" : "Index" ,
                "Index0" :"0x0",
                "Index1" :"0x0",
                "Index2" :"0x0",
                "Index3" :"0x0",
                "Lock" : false
            },
            {
                "RegionName_Comment" : "Customer Key 9",
                "RegionNum" : 9 ,
                "RegionType" : "Index" ,
                "Index0" :"0x0",
                "Index1" :"0x0",
                "Index2" :"0x0",
                "Index3" :"0x0",
                "Lock" : false
            }
        ],
        "ConfRegion": [
            { "CustomerConfBank105" :"0x0", "lock" : false},
            { "CustomerConfBank106" :"0x0", "lock" : false},
            { "CustomerConfBank107" :"0x0", "lock" : false},
            { "CustomerCrcFillStatus" : "Disable", "lock" : false},
            { "CustomerCrcMaskStatus" : "Disable", "lock" : false}
        ],
        "FLAGRegion":[
            {
                "RegionName_Comment" : "HUK_unique_flag",
                "RegionType" : "KeyStr" ,
                "KeyStr" : "0x1"
            }
        ]
    }

Efuse_map.bin.enc Generation
^^^^^^^^^^^^^^^^^^^^^^^^^^^^
After completing the efuse_keyregion.json file, navigate to "tools/misc_tools/provision_tool/efusemap_parse_tool" (the SDK package path is img_packages/provision_tool/efusemap_parse_tool) and execute run.sh to generate the efuse_map.bin.enc file.

.. image:: ../img/efuse/efuse_map.bin.enc_generation.png

Provision On Production Line
^^^^^^^^^^^^^^^^^^^^^^^^^^^^
.. uml:: ../uml/efuse_and_provision/provision.uml

- Setup the doip connection with the target ECU.
- Tester send the diagnostic command 1060 to enter Bosch session.
- Tester send the diagnostic command 2761 to do Bosch secure access unlock.
- Tester send the diagnostic command 2762 to do Bosch secure access unlock.
- Tester send the diagnostic command 2efd4200 to disable firewall
- Tester push the efuse_map.bin.enc file to target ecu via ethernet:
  ::

      scp efuse_map.bin.enc root@192.168.69.11:/userdata
- Tester login to the target ecu via ssh:
  ::

      ssh root@192.168.69.11
- Execute provision command to get the current lifecycle:
  ::

      provision_tool --get-lifecycle .
- If lifecycle is 2, execute bellow step:
  ::

      1). execute efuse burning: provision_tool --prov-efusemap /userdata/efuse_map.bin.enc
      2). reset the target ECU.
- If lifecycle is 3, execute bellow step:
  ::

      1). execute re-encrypt command to re encrypt hsm-fw, hsmrca and keyimg: provision_tool --prov-imgs to re-encrypt hsm-fw, hsmrac and keyimg.
      2). After re-encrypt finish, execute provision finish command to set lifecycle to OHP: provision_tool --prov-finish
      3). Power off the target.
      4). Power on the target.

- If lifecycle is 4, it means provision progerss is done. remove the efuse_map.bin.enc file from target:
  ::

      rm /userdata/efuse_map.bin.enc

.. note::

    - During the provision process, target ECU will reset twice.
    - If board cannot bootup after reset, a remedial process is provided.

Remedial Process For Provision Failure
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
.. image:: ../img/efuse/Remedial_process_for_provision_failure.png

If provision failure and board cannot bootup, follow below steps to remedy.

- Set the board to usb download mode.
- Check the log of provision process to get the lifecycle of the target ECU.
- If lifecycle of target ECU is OHP, follow below strp:
  ::

      1). Execute usb_serial_download_secure_ohp.bat to enter fastboot.
      2). Execute flash_all_midtrim.sh to flash the target ECU.
- Else if lifecycle of target ECU is PKG or HIP, follow below strp:
  ::

      1). Execute usb_serial_download_secure.bat to enter fastboot.
      2). Execute flash_all_midtrim.sh to flash the target ECU.
- Exit usb download mode and power on the target ECU.
- Get the lifecycle of the target ECU.
- IF lifecycle is PKG or HIP, execute provision process again.
- If lifecycle is OHP, provision process is finish.
- If lifecycle is other, the target ECU is in inllegal status.
