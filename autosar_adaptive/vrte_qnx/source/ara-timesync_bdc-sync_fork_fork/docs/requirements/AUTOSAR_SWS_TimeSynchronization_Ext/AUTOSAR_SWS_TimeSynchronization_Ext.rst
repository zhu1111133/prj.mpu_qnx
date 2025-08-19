Extensions to AUTOSAR Time Synchronization Specification
========================================================

Timeout monitoring
------------------

.. sw_req:: Handling of timeout monitoring in tsync-daemon
   :id: SWS_AUTOSAR_TS_EXT_000001
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_TSYNC_DAEMON

   Timeout monitoring is handled centrally by tsync-daemon for each configured timebase resource as opposed to the rejected :need:`SWS_TS_00030`,
   Monitoring is realized by measuring time since the last update of a timebase resource and a specified timeout duration in ``GlobalTimeDomain.syncLossTimeout``.

   .. verify:: VC_SWS_AUTOSAR_TS_EXT_000001
      :id: VC_SWS_AUTOSAR_TS_EXT_000001

      | Verify the correct timeout monitoring behavior of tsync-daemon by observing the synchronization status changes. The initial synchronization status is 
        ``ara::tsync::SynchronizationStatus.kNotSynchronizedUntilStartup`` which changes to ``ara::tsync::SynchronizationStatus.kSynchronized`` once a timebase 
        update has been received. When the timeout condition is detected, the synchronization status changes to ``ara::tsync::SynchronizationStatus.kTimeOut``.
      |
      | The expected transitions are:

        - ``ara::tsync::SynchronizationStatus.kNotSynchronizedUntilStartup`` -> ``ara::tsync::SynchronizationStatus.kSynchronized``
        - ``ara::tsync::SynchronizationStatus.kSynchronized`` -> ``ara::tsync::SynchronizationStatus.kTimeOut``
