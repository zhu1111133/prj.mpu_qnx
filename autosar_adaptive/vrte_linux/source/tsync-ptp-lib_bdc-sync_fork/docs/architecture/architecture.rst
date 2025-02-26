Software Architecture
=====================

**************
Build Packages
**************

.. package:: tsync-ptp-lib
   :id: BP_TSYNC_PTP_LIB
   :status: accepted
   :includes: SB_LIBRB_TSYNC_PTP

      ``tsync-ptp-lib`` Conan Package.


********
Binaries
********

.. sw_bin:: librb-tsync-ptp.so
   :id: SB_LIBRB_TSYNC_PTP
   :status: accepted
   :includes: SC_TSYNC_PTP_LIBRARY
   :bin_type: shared_lib
   :safety_level: QM
   :tags: lib_tsync_ptp

   The tsync ptp library implements the required interfaces for any time provider module to access the shared time-bases
   and update their values using time signal data received from the lower layers.


*******************
Software Components
*******************

.. sw_comp:: TSync PTP library
   :id: SC_TSYNC_PTP_LIBRARY
   :status: accepted

   **Detailed Design**:

****************
Design Decisions
****************

.. des_dec:: Callback registration interface
   :id: DD_CALLBACK_REGISTRATION_INTERFACE
   :status: in clarification
   :relates_to: SC_TSYNC_PTP_LIBRARY

   *ptpd* does not provide a callable interface that allows clients to interact with it.
   To work around this, *tsync-ptp-lib* provides interfaces that allow ptpd to register
   callbacks when required and interfaces that allows tsync to use the registered callbacks.

   *ptpd* and an application using time synchronization are different processes.
   A time base provider application needs to able to trigger actions inside the process of
   *ptpd*. That being, an IPC mechanism is needed to facilitate signalling between
   *ptpd* and *tsync*.

   A named semaphore can be used as signal transmitter between processes.
   The name of a time base can be used as the name for the semaphore.


****************
Dynamic Behavior
****************

Provider: transmission of global time
*************************************

... uml:: seq_tsnyc_ptpd_global_time_transmission.puml
   :caption: normal operation

... uml:: seq_tsnyc_ptpd_global_time_transmission_ptpd_not_running.puml
   :caption: ptpd not running
