#################
generated_mapping
#################

.. sw_comp:: generated_mapping
    :id: SC_COM_GEN_MAPPING
    :status: accepted
 
    Generated configuration files, which contain **service interface** information.
    Currently, code is located in com-aap-generator-templates

****************
Design Decisions
****************

The Implicit IPC Deployment Configuration is generated every time, independent whether an AdaptiveApplicationSwComponentType Port references a ServiceInterface with a configured ServiceInterfaceDeployment and ServiceInstance or not.
In fact, it is possible to use the generated implicit binding even if a ServiceInterfaceDeployment and ServiceInstance is configured using SOME-IP or Explicit-IPC.
In general, if no ServiceInstanceToPortPrototypeMapping is configured like for SOME-IP and Explicit-IPC and therewith no Deployment is provided, just the Implicit-IPC binding is generated.
The Software Component :need:`SC_COM_GEN_MAPPING` is responsible to generate the Implicit IPC Deployment Configuration.

Requirement :need:`SWS_CM_EXT_00201` specifies that the generated mapping must be stable if the configuration does not change.
Design Decision :need:`DD_COM_GEN_MAPPING_IDS` addresses this aspect.

.. des_dec:: COM Generator Mapping of Service Component IDs
    :id: DD_COM_GEN_MAPPING_IDS
    :status: accepted
    :relates_to: SC_COM_GEN_MAPPING
    
    | **Question:**

    | How to ensure that the generated mapping is stable if the configuration does not change?

    | **Decision:**

    | The approach is to sort all Components of the Service Interface before assigning the IDs.
    | Therewith, without any changes to the number of events and the shortname, it is ensured, that the IDs are assigned in the same order.
    | The order will change if:
    | - the number of events changes, either by adding or removing events
    | - the shortname of an event changes
    | The same applies for methods and fields.

    | Whereas fields are a special case, because the field notifier maps to an event and therewith to an event ID mapping. And the fields getter and setter maps to a method and therewith to a method ID mapping.
    | This is also sorted then by the shortname of the notifier, getter and setter.

    | **Rationale:**
    
    | The implicit IPC deployment is just for prototyping. The mapping is stable as long as a User does not change the Service Interface Configuration, if the User changes the configuration, a regeneration of the provider and consumer of the Service Interface is required to ensure that the subscribe to the Service Components work without failures.


**********************
Satisfies Requirements
**********************

.. needtable::
   :filter: type == "sw_req" and "SC_COM_GEN_MAPPING" in satisfied_by
   :style: table
   :columns: id;content

*********
Tested by
*********

.. needtable::
   :filter: type == "test_spec" and "SC_COM_GEN_MAPPING" in tests
   :style: table
   :columns: id;status
