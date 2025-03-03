******************
rb-stm-shutdown-os
******************

.. sw_bin:: rb-stm-shutdown-os
    :id: SB_EXE_RB-STM-SHUTDOWN_OS
    :status: accepted
    :bin_type: executable
    :safety_level: QM
    :tags: architecture_stm
 
    Application to shutdown/restart the underlaying OS. To be configured to run in MachineFG shutdown/restart

    rb-stm-shutdown-os -->Shutting down QNX by calling /sbin/shutdown.
    stm-shutdown-os --> Shutting down a docker container by writing "terminate" into /.terminate.txt

    Application to shutdown/restart QNX by calling /sbin/shutdown. To be configured to run in MachineFG shutdown/restart
