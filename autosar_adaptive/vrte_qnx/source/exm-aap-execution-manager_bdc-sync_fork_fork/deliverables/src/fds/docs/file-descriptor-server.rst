.. _file_descriptor_server:

##########################
File Descriptor Server
##########################

.. sw_comp:: File Descriptor Server
   :id: SC_EXM_FDS
   :status: accepted

Provide file descriptors to all components in the EM daemon.
    These file descriptors shall be managed so that each application only inherit the file descriptor they really need.

    The :cpp:class:`exm::fds::FileDescriptorServer` class encapsulates creation of all file descriptors inside ExM 
    and by this it allows us to keep track of them. This is essential as file descriptors survive process creation, 
    so essentially all our children's will have access to them.

    To only inherit relevant file descriptors, the FDS maintains a list of descriptors for each process and creates 
    a list of all file descriptors that should be closed by spawn.

    To ensure no file descriptors are created concurrently with another process being spawned, the entire FDS must be 
    locked before receiving the file descriptor list when spawning.

    One thing to note is an fact that we only have a finite number of file descriptors available for ExM:

    - On QNX this is 32767.
    - On Linux it depends from kernel configuration but this easily can be in a range of 100000 plus.

.. uml:: ./diagrams/sw_comp_fds.puml

**Provided Interface:**
    * :cpp:class:`exm::fds::IFileDescriptor`
    * :cpp:class:`exm::fds::IProcessFd`

**Detailed Design**: 
    * :cpp:class:`exm::fds::FileDescriptorServer`
    * :cpp:class:`exm::fds::ProcessFdInfo`

***************************
Design Decisions
***************************

.. des_dec:: FileDescriptorServer
    :id: DD_FILE_DESCRIPTOR_SERVER
    :status: accepted
    :relates_to: SC_EXM_FDS

.. des_dec:: Inter Process Communication
    :id: DD_EXM_P2P_COMMUNICATION
    :status: accepted
    :relates_to: SC_EXM_FDS

    The inter process communication between the exm daemon and the Processes shall be implemented as far as possible in a 
    point 2 point manner:

    - the exm daemon creates file descriptor for each communication channel
    - the File Descriptor Server (:need:`SC_EXM_FDS`) component takes care about the mapping between FDs and Processes
    - at spawn of a Process, File Descriptor Server (:need:`SC_EXM_FDS`) provides the FDs to be passed, and the one to be closed on exec(), so that no channel gets leaked.


***************************
Satisfies Requirements
***************************

.. needtable::
    :filter: type == "sw_req" and "SC_EXM_FDS" in satisfied_by
    :style: table
    :columns: id;content

***************************
Tested by
***************************

**NOTE:**
    The file descriptor server is not viewed as a standalone software component. 
    Rather, it functions as a software unit that is used across several other software components. 
    Therefore, there is no need for targeted component testing specifically for this software unit. 
    Its functionality is adequately addressed by tests conducted within this and other software components.

.. needtable::
    :filter: type == "test_spec" and "SC_EXM_FDS" in tests
    :style: table
    :columns: id;status
   