#####################
generated_serializers
#####################

.. sw_comp:: generated_serializers
    :id: SC_COM_GEN_SERIALIZERS
    :status: accepted
    
    Generated serializers/deserializer for all types defined in **service interface definitions**.
    Currently, code is located in com-aap-generator-templates

****************
Design Decisions
****************

.. des_dec:: Support struct without members as data type.
    :id: DD_COM_GEN_SERIALIZERS_EMPTY_STRUCT
    :status: accepted
    :relates_to: SC_COM_GEN_SERIALIZERS

    | **Question:**

    | Why to support struct without members as data type and how ?

    | **Decision:**

    | Empty structs will use the same serialization/deserialization template functions like structs with members. Because empty structs don't have sub-elements, some variables from the serialization/deserialization functions will not be used. In order to avoid unused parameters errors, static_cast<void> will be used on those variables.

    | **Rationale:**

    | Necessity to support empty structs as such structs are configurable using hadl/arxml. They can be used for communications where the content is not relevant.


**********************
Satisfies Requirements
**********************

.. needtable::
   :filter: type == "sw_req" and "SC_COM_GEN_SERIALIZERS" in satisfied_by
   :style: table
   :columns: id;content

*********
Tested by
*********

.. needtable::
   :filter: type == "test_spec" and "SC_COM_GEN_SERIALIZERS" in tests
   :style: table
   :columns: id;status
