#########
FVM Dummy
#########

.. sw_comp:: SW_component_FVM
   :id: SC_FVM_DUMMY
   :status: accepted
   :relates_to: 
   
   Contains all Freshness Value Management functionalities. The here provided implementation is only a dummy.
   
   Detailed Design:
   
   - :cpp:class:`ara::com::secoc::FVMImpl`

   Provided Interface:

   - :cpp:class:`ara::com::secoc::FVMImpl`
   - :cpp:class:`ara::com::secoc::FVM`


**********************
Satisfies Requirements
**********************
.. needtable::
   :filter: type == "sw_req" and "SC_FVM_DUMMY" in satisfied_by
   :style: table
   :columns: id;status,title


*********
Tested by
*********

.. needtable::
   :filter: type == "test_spec" and "SC_FVM_DUMMY" in tests
   :style: table
   :columns: id;status