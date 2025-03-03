###########
Persistency
###########

.. sw_comp:: SW component Persistency
   :id: SC_PER_PERSISTENCY
   :status: accepted
   
   Contains the implementation for all public interfaces that are not part of KVS or FS and the init/deinit functionality
   
   **Detailed Design**: :doc:`detailed_design`
   
*****************
Design  Decisions
*****************

.. des_dec:: Create Persistency component
   :id: DD_CREATE_SC_PER_PERSISTENCY
   :status: accepted
   :relates_to: SC_PER_PERSISTENCY

   This component was created to group all the classless public interfaces.


**********************
Satisfies Requirements
**********************

.. needtable::
   :filter: type == "sw_req" and "SC_PER_PERSISTENCY" in satisfied_by
   :style: table
   :columns: id;status,title


***************
Tested by (SCT)
***************

.. needtable::
   :filter: type == "test_spec" and "SC_PER_PERSISTENCY" in tests
   :style: table
   :columns: id;status
   
