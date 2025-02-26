#################################
Inter Process Communication (Ipc)
#################################

.. sw_comp:: Inter Process Communication
   :id: SC_BOSCH_VRTE_SAF_IPC
   :status: accepted

   "IPC" is a static library responsible for create/delete shared memory for library communication based on subscription mechanism.
   It provides read/write interfaces for at least two IPC mechanisms (messageQ , Shared Memory). It should also implement protections if needed.

   **Main design pattern:**
      - Adapter

   .. uml:: ipc.puml

   **Provided Interface**:

   - :cpp:class:`bosch::vrte::saf::ipc::SharedMemory`

   **Detailed Design**:

   - :cpp:class:`bosch::vrte::saf::ipc::SharedMemory`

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
