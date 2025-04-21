.. _swcdd-use-cases:

Use Cases
=========

There are multiple timelines in the J6E system, such as systime, phc, rtc, etc., 
and each module supports selecting different timelines to print their own timestamps. 
In order to unify the timelines of each module's timestamps, such as Camera, Radar, 
USS and GNSS&IMU.The TimeSyncMgr module on the R-core is responsible for synchronizing 
time to sensors on the CAN as a clock source, as well as time synchronization to the A-core 
via RTC shadow.

In addition, A core needs to set the system time to provide time for DLT logs, 
which needs to be close to the actual time for easy viewing of subsequent analysis logs. 
R core obtains the current time from CAN and passes it to A core.Therefore, the timesync
module case is shown in the figure.

.. image:: ../img/timesync_usecase.drawio.png



