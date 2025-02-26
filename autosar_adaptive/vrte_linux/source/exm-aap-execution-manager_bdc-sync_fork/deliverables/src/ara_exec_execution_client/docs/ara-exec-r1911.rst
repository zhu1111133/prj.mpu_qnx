##########################
 ARA EXEC R1911
##########################

.. sw_comp::  ARA Exec R1911
    :id: SC_EXM_ARA_EXEC_R1911
    :status: accepted

***************************
Design Decisions
***************************
.. des_dec:: ARA Exec R1911
   :id: DD_EXM_ARA_EXEC_R1911
   :status: accepted
   :relates_to: SC_EXM_ARA_EXEC_R1911

    A write file descriptor of a pipe is inherited from the exmd process (parent) to each spawned processes. - They are made known via a well defined environment variable. - pseudo-PIMPL pattern shall be used, so that the customer doesn’t see the implementation in Execution Client Component

***************************
Satisfies Requirements
***************************

.. needtable::
    :filter: type == "sw_req" and "SC_EXM_ARA_EXEC_R1911" in satisfied_by
    :style: table
    :columns: id;content

***************************
Tested by
***************************
.. needtable::
    :filter: type == "test_spec" and "SC_EXM_ARA_EXEC_R1911" in tests
    :style: table
    :columns: id;status
   