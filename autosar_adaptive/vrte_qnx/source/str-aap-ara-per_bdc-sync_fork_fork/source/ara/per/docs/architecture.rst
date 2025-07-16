########
ara::per
########

.. sw_comp:: SW component ara::per
   :id: SC_PER_ARA_PER
   :status: accepted
   
   Contains the implementation for all interfaces defined by AUTOSAR
   
   **Detailed Design**: :doc:`detailed_design`


*****************
Design  Decisions
*****************

.. des_dec:: Create Persistency component
   :id: DD_CREATE_SC_PER_ARA_PER
   :status: accepted
   :relates_to: SC_PER_ARA_PER

   This component is needed to reflect the AUTOSAR-namespace `ara::per`. This SW component is implementing almost all public APIs exposed by ara::per, because
   since AR20-11 release parent classes of the public interfaces are defined as ``final`` and implementation in derived classes is not possible.


**********************
Satisfies Requirements
**********************

.. needtable::
   :filter: type == "sw_req" and "SC_PER_ARA_PER" in satisfied_by
   :style: table
   :columns: id;status,title


***************
Tested by (SCT)
***************

.. needtable::
   :filter: type == "test_spec" and "SC_PER_ARA_PER" in tests
   :style: table
   :columns: id;status

   
