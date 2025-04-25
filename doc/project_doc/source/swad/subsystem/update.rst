.. include:: /swad/common_includes.txt

Update
~~~~~~~~~~~~

Update Overview
*********************

The J6 upgrade function includes the upgrade of A core, R core and ETH switch.

.. image:: https://inside-docupedia.bosch.com/confluence2/download/attachments/220470407/sdk.png
   :alt: Camera Overview
   :align: center
   :width: 7.0in

* As the OTA initiator, FOTA Master sends data to Exe_CarOTA module through a private protocol. Exe_CarOTA downloads the OTA upgrade package from Ethernet. Exe_OTAClient sends the upgrade task to Exe_VpkgManager. Exe_VpkgManager, as the UCM Master, controls Exe_FlashAdapter (UCM) and Exe_PkgManager (UCM) for upgrade. Exe_FlashAdapter is responsible for ETH upgrades, and Exe_PkgManager is responsible for UFS and NorFlash upgrades. NorFlash upgrade uses DDR to communicate with the R core, and uses the DDR IPC protocol to send data to the R core. The R core flashes NorFlash through the OTA Service protocol.
* The gateway uses the doip protocol to forward data to the Exe_MDiag module using the Ap's rb-dm service, which is responsible for session switching and upgrade progress response.

Update Process
********************
The upgrade process includes multiple restarts, and the mode will be switched after the restart. The process is as follows

.. image:: https://inside-docupedia.bosch.com/confluence2/download/attachments/220470407/Update_Design2.png
   :alt: Camera Overview
   :align: center
   :width: 7.0in

Restart decision:

* Before OTA and DSA upgrades, you need to restart, the A core enters the upgrade mode (do not start AOS and other functional processes), and the R core enters the upgrade mode (only enable upgrade-related functions)
* In the upgrade mode, upgrade the B side of UFS and the B side of Norflash and ETH Switch.
* After the upgrade, restart and switch to the B side upgrade mode, responsible for the bak partition upgrade.
* Enter Normal B after restarting.

Exception handling:

1. Exception occurs in stage 1, interrupt upgrade, and report error.

2. Exception occurs in stage 2 (cannot decompress, insufficient space, etc.)

    Exception occurs during flashing   

    1. Interrupt upgrade.
    2. A core clones A→B (calls otaPackagesync interface, bak partition can be ignored),
    3. Rollback ETH upgrade. (The upgrade package will be packaged into ro partition)
    4. Exit upgrade mode, A core calls LCM to exit upgrade mode, R core (calls R core power mode through LCM to exit upgrade mode) @haojun
    5. Report error. (Directly report upgrade App)
    6. Restart
    7. Normal A

    Exception occurs when not flashing

    1. Report error.
    2. Notify LCM to switch to Normal Mode.
    3. Restart.
    4. Normal A.

3. An exception occurs in stage3,
    
    The B side is up.

        The otaCheckUpdate function returns an exception:

        1. Switch to the A side
        2. Notify LCM to switch to Updata Mode.
        3. Restart
        4. Update Mode, clone A→B. 
        5. Roll back the ETH upgrade. (The upgrade package will be packaged into the ro partition)
        6. Report an error.
        7. Notify LCM to switch to Normal Mode.
        8. Restart.
        9. Normal A.

        The otaPackagesync function returns an exception:

        1. Retry 3 times
        2. Notify LCM to switch to Normal Mode.
        3. Report an error.
        4. Restart.
        5. Normal B.

    and the A side is up (A side Update Mode).

    1. Notify LCM to switch to Updata Mode.
    2. Restart
    3. Update Mode, clone A→B.
    4. Rollback ETH upgrade. (The upgrade package will be packaged into the ro partition)
    5. Report an error.
    6. Notify LCM to switch to Normal Mode.
    7. Restart

    A, B cannot start.

    Cannot start.

    1. If both A core and R core are up after cutting, then A surface will be switched.

Update Package
********************
The upgrade package size calculation scheme is as follows:

.. image:: https://inside-docupedia.bosch.com/confluence2/download/attachments/220470407/OTA_Package_Partition.png
   :alt: Camera Overview
   :align: center
   :width: 7.0in

For more detail design information,please refer to SWCDD_MidTrim_SWUpdate_.
