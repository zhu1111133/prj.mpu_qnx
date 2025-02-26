#################################
Utilities
#################################

.. sw_comp:: Utils
   :id: SC_EXM_UTILS
   :status: accepted

.. uml:: ./diagrams/ClassDiagram-utils.puml   

**Detailed Design**: :cpp:class:`exm::utils::AllocObjPtr`, :cpp:class:`exm::utils::LinearObjAllocator`, :cpp:class:`exm::utils::AppContainerElement`, :cpp:class:`exm::utils::AppContainer`, :cpp:class:`exm::utils::ApplicationInfo`, 
                     :cpp:class:`exm::utils::AppRole`, :cpp:class:`exm::utils::Credentials`, :cpp:class:`exm::utils::Dependency`, :cpp:class:`exm::utils::ExecInstanceAttr`, :cpp:class:`exm::utils::ICondition`,
                     :cpp:class:`exm::utils::Expectations`, :cpp:class:`exm::utils::IAppContainer`, :cpp:class:`exm::utils::ISecurityPolicy`, :cpp:class:`exm::utils::ITimeout`, :cpp:class:`exm::utils::ITimeoutNotificator`,
                     :cpp:class:`exm::utils::ITimeoutServer`, :cpp:class:`exm::utils::placed_ptr`, :cpp:class:`exm::utils::Mutex`, :cpp:class:`exm::utils::MutexGuard`, :cpp:class:`exm::utils::NumCores`,
                     :cpp:class:`exm::utils::ProcessLimit`, :cpp:class:`exm::utils::ProcessStaticAttributes`, :cpp:class:`exm::utils::ResourceGroup`, :cpp:class:`exm::utils::SchedulingParameters`, :cpp:class:`exm::utils::IThread`,
                     :cpp:class:`exm::utils::Thread`, :cpp:class:`exm::utils::Time`, :cpp:class:`exm::utils::Timeout`, :cpp:class:`exm::utils::TimeoutServer`
***************************
Design Decisions
***************************

.. des_dec:: Utils
    :id: DD_EXM_UTILS
    :status: accepted
    :relates_to: SC_EXM_UTILS

    Provide generic utilities for the execution manager implementation.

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
.. needtable::
    :filter: type == "test_spec" and "SC_EXM_UTILS" in tests
    :style: table
    :columns: id;status