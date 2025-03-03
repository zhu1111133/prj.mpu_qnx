proc_reg
#########

The proc_reg component implements a client/server architecture to support the registration of processes, including
an implicit unregistration mechanism for process shutdown.

The server receives an ID string from the client as well as the client process' UID through OS-specific mechanisms.
Linux support is implemented via UDS sockets and QNX support via QNX Message Passing.

.. list-table:: 

    * - .. uml:: Process_Startup_Linux_Sequence.puml
      - .. uml:: Process_Startup_Qnx_Sequence.puml
