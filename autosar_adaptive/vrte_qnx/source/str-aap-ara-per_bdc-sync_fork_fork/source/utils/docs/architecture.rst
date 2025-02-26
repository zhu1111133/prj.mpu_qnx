#####
Utils
#####

.. sw_comp:: SW component Utils
   :id: SC_PER_UTILS
   :status: accepted
   
   Contains supporting functions

   **Detailed Design**: :doc:`detailed_design`
   

*****************
Design  Decisions
*****************

.. des_dec:: The units in the utils component are independent
   :id: DD_UTILS_ARE_INDEPENDENT
   :status: accepted
   :relates_to: SC_PER_UTILS

   All of the units (classes) in the utils component are independent units, and therefore are not linked together as a
   component which would require software component tests.


**********************
Satisfies Requirements
**********************

.. needtable::
   :filter: type == "sw_req" and "SC_PER_UTILS" in satisfied_by
   :style: table
   :columns: id;status,title


***************
Tested by (SCT)
***************

.. needtable::
   :filter: type == "test_spec" and "SC_PER_UTILS" in tests
   :style: table
   :columns: id;status
   
