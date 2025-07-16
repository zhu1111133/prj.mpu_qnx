#################################
Common
#################################

.. sw_comp:: Common
   :id: SC_BOSCH_VRTE_SAF_COMMON
   :status: accepted

   contains common used functionality (e.g. templates), which is used across the safety software components.

   .. uml:: common.puml

   **Provided Interface**:

   - :cpp:class:`bosch::vrte::saf::common::FixedSizeVector`
   - :cpp:class:`bosch::vrte::saf::common::LockedVector`
   - :cpp:class:`bosch::vrte::saf::common::Observer`
   - :cpp:class:`bosch::vrte::saf::common::Observable`
   - :cpp:class:`bosch::vrte::saf::daemon::PhmSignalHandler`
   - :cpp:class:`bosch::vrte::saf::common::TimeSortingBuffer`

   **Detailed Design**:

   - :cpp:class:`bosch::vrte::saf::common::FixedSizeVector`
   - :cpp:class:`bosch::vrte::saf::common::LockedVector`
   - :cpp:class:`bosch::vrte::saf::common::Observer`
   - :cpp:class:`bosch::vrte::saf::common::Observable`
   - :cpp:class:`bosch::vrte::saf::daemon::PhmSignalHandler`
   - :cpp:class:`bosch::vrte::saf::common::TimeSortingBuffer`

***************************
Design Decisions
***************************

.. des_dec:: CreateCommonSWC
   :id: DD_CREATE_COMMON_SWC
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_COMMON

   Due to the need of utilities Classes and templates, "Common" software component was created
   to cover other SWC's needs to achieve their main functionalities.

   Examples:

   1. Observer Template: As a chain of observer design pattern is used in different SWC's,
   it was needed to create a template of the design pattern to be reused along the chain by other SWC's .

***************************
Satisfies Requirements
***************************

.. needtable::
   :filter: type == "sw_req" and "SC_BOSCH_VRTE_SAF_COMMON" in satisfied_by
   :style: table
   :columns: id;content

***************************
Tested by
***************************

.. needtable::
   :filter: type == "test_spec" and "SC_BOSCH_VRTE_SAF_COMMON" in tests
   :style: table
   :columns: id;status
