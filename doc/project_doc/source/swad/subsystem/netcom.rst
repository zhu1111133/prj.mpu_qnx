.. include:: /swad/common_includes.txt

.. NetCom in Subsystem and components:

NetCom
~~~~~~

NetCom Overview
***************

NetCom is the communication system that handles inter-chip communication,
it consists of the Netcom Gateway process deploying on the application cores side(Cortex-A) and Com-GW modules deploying on real-time cores side (Cortex-R).

The main functionality of the NetCom is to parse different types of sensor data incoming from the HAL layer and publish it to upper-layer applications through the communication middleware.

For more detail design information, please refer to SWCDD_MidTrim_NetCOM_ .

.. image:: https://inside-docupedia.bosch.com/confluence2/download/attachments/285421489/Netcom_Overview.png
   :alt: NetCom Overview
   :align: center
   :width: 9.0in