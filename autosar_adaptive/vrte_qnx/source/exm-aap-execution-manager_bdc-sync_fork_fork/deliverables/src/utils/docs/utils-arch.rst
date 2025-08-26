#################################
Utilities
#################################

.. sw_comp:: Utils
   :id: SC_EXM_UTILS
   :status: accepted
   
Provide generic utilities for the execution manager implementation.

**Provided Interface:**
    * :cpp:class:`exm::utils::IAppContainer`
    * :cpp:class:`exm::IChannelP`
    * :cpp:class:`exm::IChannel`
    * :cpp:class:`exm::IChannelMessage`
    * :cpp:class:`exm::utils::IMutex`
    * :cpp:class:`exm::utils::ITimeout`
    * :cpp:class:`exm::utils::ISecurityPolicy`
    * :cpp:class:`exm::utils::ITimeoutNotificator`
    * :cpp:class:`exm::utils::ISerialize`
    * :cpp:class:`exm::utils::ITimeoutServer`
    * :cpp:class:`exm::utils::ICondition`
    * :cpp:class:`exm::utils::ITimeoutController`
    * :cpp:class:`exm::utils::ITimeoutServices`
    * :cpp:class:`exm::utils::IMutex`
    * :cpp:class:`exm::utils::IThread`

**Detailed Design**:
    * :cpp:class:`exm::utils::AppContainerElement`
    * :cpp:class:`exm::utils::ApplicationInfo`
    * :cpp:class:`exm::utils::ExecInstanceAttr`
    * :cpp:class:`exm::utils::Expectations`
    * :cpp:class:`exm::utils::IpcChannel`
    * :cpp:class:`exm::utils::IpcClient`
    * :cpp:class:`exm::utils::IpcServer`
    * :cpp:class:`exm::utils::PipcChannelSTM`
    * :cpp:class:`exm::utils::RingBuffer`
    * :cpp:class:`exm::utils::Thread`

***************************
Design Decisions
***************************

.. des_dec:: Utils
    :id: DD_EXM_UTILS
    :status: accepted
    :relates_to: SC_EXM_UTILS

***************************
Satisfies Requirements
***************************
.. needtable::
    :filter: type == "sw_req" and "SC_EXM_UTILS" in satisfied_by
    :style: table
    :columns: id;content
    
***************************
Tested by
***************************

**NOTE:**
    "Utilities" is not viewed as a standalone software component. 
    Rather, it functions as a software unit that is used across several other software components. 
    Therefore, there is no need for targeted component testing specifically for this software unit. 
    Its functionality is adequately addressed by other tests performed within this and other software components.

.. needtable::
    :filter: type == "test_spec" and "SC_EXM_UTILS" in tests
    :style: table
    :columns: id;status