Timesync
~~~~~~~~~~~~~~~~~

Sensor timesync
*****************

.. image:: https://inside-docupedia.bosch.com/confluence2/download/attachments/228505184/J6%20timesync%20overview.png?version=9&modificationDate=1729498225000&api=v2#1734681164640

- Get the global time to set RTC, set the default value at initial pharse
- solution A: global_time_manager gets the global time from CAN sent by TBOX (like WIN project), to set RTC and stbm once
- solution B: global_time_manager gets the global time from gPTP master, MCU domain plays the role of gPTP slave (HW clock base on HPC), to set RTC cyclically
- MCU plays the role of CAN sync master to sync Radar (HW clock base on RTC)
- MCU HW fills the RTC snapshot into CAN signal
- SOC get the domain synced time from RTC-shadow
- GNSS module fills the timestamp with RTC-shadow snapshot
- Camera use the SOC Eth-GMRII PSS as the explore trigger source
- Camera frame will be filled the timestamp with RTC-Shadow snapshot
- SOC Eth-GMRII HW clock will be synced with RTC-shadow?
- SOC plays the role of gPTP master to sync Lidar

UTC timesync
*****************

.. image:: https://inside-docupedia.bosch.com/confluence2/download/attachments/228505184/Jetour%20J6%20UTC%20sync.png?version=2&modificationDate=1725522537000&api=v2#1734681164636

- SWC 'UTC Sync' get UTC from CAN, if not set the sys clock with default timestamp (build timestamp)
- VRTE App 'TimeSync' get the UTC time from 'UTC Sync' with INC cyclically (30s interval), and set the system time with the UTC timestamp
- Add the flag into the UTC time transmit data, 4 types: UTC_TIMEOUT, UTC_BUSERR, UTC_DEFAULTVALUE, UTC_OK
