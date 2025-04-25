.. include:: /swad/common_includes.txt

Ethernet Overview
*********************
.. image:: https://inside-docupedia.bosch.com/confluence2/download/attachments/220470322/Ethernet_Overview_QNX.png
   :alt: Ethernet Overview
   :align: center
   :width: 9.0in

The diagram above shows the current status of sub-system structure for Ethernet communication via embedded Ethernet Switch inside Mid Trim project. 
Ethernet communication is used for legacy communication between Acore and Rcore, also can supports communacate with other ECUs.
For more information please ref SWCDD_ESM_.

**ETH Switch Manager (ESM)**: This manager communicates with the Ethernet Switch for diagnostics and 
configuration purposes. Also firmware updates of the switch are support by a dedicated interface.

**Ethernet Switch Firmware**: This Firmware runs on Ethernet Switch. Firmware supports Mainly Processing RMU Frames, PTP ,
Configuring Switch after Power ON and Firmware Update etc.. Ethernet Switch Firmware is Provided by Ethernet Switch(chip) Manufacturer (Marvell) without any configuration - Bosch is not responsible for any design.

**Ethernet Switch Configuration**: Bosch is responsible to create Ethernet Switch Configuration based on requirements and generate the Ethernet Switch Image = Ethernet Switch Firmware (Marvell) + Ethernet Switch configuration (Bosch)).
