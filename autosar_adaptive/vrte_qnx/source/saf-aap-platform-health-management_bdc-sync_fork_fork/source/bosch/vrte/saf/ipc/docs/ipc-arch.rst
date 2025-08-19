#################################
Inter Process Communication (Ipc)
#################################

.. sw_comp:: Inter Process Communication
   :id: SC_BOSCH_VRTE_SAF_IPC
   :status: accepted

   "IPC" is a static library responsible for providing an abstraction for IPC communication.
   The IPC communication should allow reading and writing to IPC as well as overflow detection mechanism.

   **Main design pattern:**
      - Adapter

   .. uml:: ipc.puml

   **Provided Interface**:

   - :cpp:class:`bosch::vrte::saf::ipc::IpcClient`
   - :cpp:class:`bosch::vrte::saf::ipc::IpcServer`

   **Detailed Design**:

   - :cpp:class:`bosch::vrte::saf::ipc::IpcClient`
   - :cpp:class:`bosch::vrte::saf::ipc::IpcServer`
   - :cpp:class:`bosch::vrte::saf::ipc::IpcBase`

   .. _seq-ipc-construct-connect:

   Construct and connect Ipc channel
   """""""""""""""""""""""""""""""""

   .. uml:: ipc_construct_connect.puml


   .. _seq-ipc-send-receive:

   Sending and receiving data via Ipc
   """"""""""""""""""""""""""""""""""
   .. uml:: ipc_send_receive.puml


***************************
Design Decisions
***************************

.. des_dec:: AbstractInterProcessCommunication
   :id: DD_ABSTRACT_IPC
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_IPC

   The software component IPC collects classes, which are used to abstract IPC mechanism for the usage in PHM

***************************
Satisfies Requirements
***************************

.. needtable::
   :filter: type == "sw_req" and "SC_BOSCH_VRTE_SAF_IPC" in satisfied_by
   :style: table
   :columns: id;content

***************************
Tested by
***************************

.. needtable::
   :filter: type == "test_spec" and "SC_BOSCH_VRTE_SAF_IPC" in tests
   :style: table
   :columns: id;status
