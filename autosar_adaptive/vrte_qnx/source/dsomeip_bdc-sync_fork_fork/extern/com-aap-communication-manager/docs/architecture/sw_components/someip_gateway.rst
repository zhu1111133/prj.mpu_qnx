##############
someip_gateway
##############

.. sw_comp:: someip_gateway
    :id: SC_COM_SIPGW_GATEWAY
    :status: accepted
 
    Main code of the SOME/IP domain gateway.

    Detailed-design of gateway: :doc:`../../detailed_design/someip/gateway/detailed_design`

    Service Versioning design: :doc:`../../detailed_design/someip/service_versioning/detailed_design`

    **Detailed design:**

    - :cpp:struct:`com::someip::PublisherSecOC`
    - :cpp:struct:`com::someip::SubscriberSecOC`
    - :cpp:type:`com::someip::EventPublisherDelegate`
    - :cpp:type:`com::someip::EventSubscriberDelegate`
    - :cpp:type:`com::someip::FieldNotifierDelegate`
    - :cpp:type:`com::someip::FieldSubscriberDelegate`
    - :cpp:class:`com::someip::Gateway`
    - :cpp:class:`com::someip::MethodClientDelegate`
    - :cpp:class:`com::someip::MethodClientFireForgetDelegate`
    - :cpp:class:`com::someip::MethodClientFireForgetVoidDelegate`
    - :cpp:class:`com::someip::MethodServerDelegate`
    - :cpp:class:`com::someip::MethodServerFireForgetDelegate`
    - :cpp:class:`com::someip::MethodServerFireForgetVoidDelegate`
    - :cpp:class:`com::someip::ProxyDelegate`
    - :cpp:class:`com::someip::Runtime`
    - :cpp:struct:`com::someip::ServiceDeployment`
    - :cpp:class:`com::someip::SkeletonDelegate`
    - :cpp:class:`com::someip::VerificationStatusConfigurationByDataId`
    - :cpp:class:`com::someip::VerificationStatusConfigurationByFreshnessId`

****************
Design Decisions
****************

.. des_dec:: Filtering of minor versions
    :id: DD_SD_FILTERING_MINOR_VERSIONS
    :status: accepted
    :relates_to: SC_COM_SIPGW_GATEWAY
    
    **Question:**

    How to filter minor versions.  

    **Decision:**

    Filtering of minor versions is implemented in the application and not in the GW.
    
    **Rationale:**
    
    Main reasons:

    * Not requiring a configuration in the IPC-daemon for a future IPC-deployment which will have service versioning.
    * Less implementation effort.
    * No big effort to change later when new information might come up.

    Minor reasons:
    
    * Far future point: minor versions are available in the application and might be presented to the user.
    * The reduced message size in case of filtering in the GW is not large.



**********************
Satisfies Requirements
**********************

.. needtable::
   :filter: type == "sw_req" and "SC_COM_SIPGW_GATEWAY" in satisfied_by
   :style: table
   :columns: id;content

*********
Tested by
*********

.. needtable::
   :filter: type == "test_spec" and "SC_COM_SIPGW_GATEWAY" in tests
   :style: table
   :columns: id;status
