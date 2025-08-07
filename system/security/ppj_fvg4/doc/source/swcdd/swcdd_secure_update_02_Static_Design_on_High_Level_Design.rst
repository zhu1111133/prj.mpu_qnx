OTA upgrade solution
^^^^^^^^^^^^^^^^^^^^^
There are 3 kinds of images needed to be updates:

- Images located on NOR flash.
- Images located on UFS.
- Images for ETH Switch.

The overall solution as below pic.

.. image:: ../img/secure_update/secure_update_overall_solution.png

- FOTA Master, as the initiator of OTA, sends the OTA upgrade package to Exe_CarOTA module through a private protocol.
- Exe_CarOTA downloads the OTA upgrade package from Ethernet, and Exe_OTAClient calls the interface of Exe_SecManager to verify the legality of the upgrade package.
- After verification, the upgrade task is issued to Exe_VpkgManager, who acts as the UCM Master to control Exe_FlashAdapter (UCM) and Exe_PkgManager (UCM) for upgrading.
- Exe_FlashAdapter is responsible for upgrading ETH Switch.
- Exe_PkgManager is responsible for upgrading UFS and NorFlash.
- NorFlash upgrade uses DDR to communicate with R core, using DDR IPC protocol to send data to R core, which then re-write NorFlash through OTA Service protocol.

Upgrade package structure
^^^^^^^^^^^^^^^^^^^^^^^^^
.. image:: ../img/secure_update/update_package.png

========================= ======================================================================================
File                      Description
========================= ======================================================================================
update.rsa                Signature file for update.zip
update.zip | gpt.conf     Partition table
update.zip | data.json    OTA configuration file
update.zip | `*.img`      Images for each partition
update.zip | ota_process  Process to deal with update command
========================= ======================================================================================

Upgrade package security verification
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
The process Exe_OTAClient needs to verify the package signature before upgrading. If verify fails, the upgrade is not allowed.
The signature verification scheme is as follows:

.. image:: ../img/secure_update/secure_update_high_level_design.png

- The hash value of the upgrade package is calculated by calling the interface of the libkc API library and implemented by ARM_CE hardware.
- Signature verification is achieved by calling the openssl standard API interface and ultimately implemented by HSM.
- The pub key used for signature verification is stored in the key image. Based on the lifecycle status, the bosch public key is used for signature verification before IFD, and the OEM public key is used for signature verification after IFD.

Nor flash image security verification
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
The Xspi flash driver is in the MCU domain, and the Acore OTA upgrade service uses Acore's virtual xspi driver to perform flash read and write operations to the MCU through inter core communication. The MCU has a high security level, and OTA upgrade services perform signature verification on flash image upgrades.

Nor flash image signature data structure
++++++++++++++++++++++++++++++++++++++++
When packaging flash images, the build system uses 2MB as the boundary point, with a 2KB signature for every 2MB of data. The signature algorithm is eccp256.

.. image:: ../img/secure_update/nor_flash_image_structure.png

Nor flash image verification solution
+++++++++++++++++++++++++++++++++++++

.. image:: ../img/secure_update/secure_update_high_level_design_nor_flash.png

- OTA upgrade program reads a maximum of 2MB+2KB of content each time when burning the flash image, and writes it completely to the device node of the corresponding flash partition. The virt xspi driver transmits the data transparently to the MCU for signature verification, and then writes it to the flash after verifying the legality of the data.
- The public key used for verification is stored in the flash_key partition of Nor flash.
- The verification of Nor flash images is implemented by the OTA Housekeeping service module provided by Horizon Robotics.
