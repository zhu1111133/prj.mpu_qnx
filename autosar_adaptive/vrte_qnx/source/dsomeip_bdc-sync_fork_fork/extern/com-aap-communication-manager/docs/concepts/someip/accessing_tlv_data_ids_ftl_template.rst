***************************************
Accessing TLV Data IDs in FTL Templates
***************************************

Access to TLV Data IDs is made possible by a set of variables provided by the `vrte_fs` tool. For more details, refer to the
`Variables used in com API generator`_ wiki page. This functionality has been available since version 10.9.x.

Data Model Overview
===================

The TLV configuration is available as a tree of maps and lists in the FTL documentation `The Data Model`_. This data
model provides detailed information about all the data types used within the configuration.

.. list-table:: Variables to Access TLV Data IDs
   :header-rows: 1
   :widths: 30 30 40

   * - Variable
     - Corresponding ARXML Type
     - Notes
   * - ``serializer``
     - ``TransformationPropsToServiceInterfaceElementMapping``
     - The association between the current service interface element with transformation settings. Only the first one is made
       available by the tool.
   * - ``serializer.tlvDataIdDefinitionSet``
     - ``TLV-DATA-ID-DEFINITION-SET``
     - List containing all `TlvDataIdDefinitionSets` linked to the ``TransformationPropsToServiceInterfaceElementMapping``.
   * - ``serializer.tlvDataIdDefinitionSet.tlvDataDefinitionMap`` or ``serializer.tlvDataIdDefinitionSet.tlvStructCppDataDefinitionMap``
     - ``<TLV-DATA-ID-DEFINITIONS``
     - Element to map one Data ID to a data type.
   * - ``serializer.tlvDataIdDefinitionSet.tlvStructCppDataDefinitionMap.CppImplementationDataType``
     - ``TLV-IMPLEMENTATION-DATA-TYPE-ELEMENT-REF``
     - The cpp implementation type data element.
   * - ``serializer.tlvDataIdDefinitionSet.tlvStructCppDataDefinitionMap.TlvDataId``
     - ``TLV-DATA-ID-DEFINITION``
     - The Data ID.
   * - ``serializer.tlvDataIdDefinitionSet.tlvMethodArgsDataDefinitionMap``
     - ``<TLV-DATA-ID-DEFINITIONS``
     - Element to map one Data ID to a argument.
   * - ``serializer.tlvDataIdDefinitionSet.tlvMethodArgsDataDefinitionMap.tlvArgument``
     - ``ARGUMENT-DATA-PROTOTYPE-REF``
     - This reference assigns a Data ID to a given argument of method.

Accessing Data IDs Example
==========================

To find the TLV Data IDs for a data type or method argument, one can use a simple function like the ones shown below:

.. code-block:: ftl

  <#function findTlvStructDataId struct member>
      <#-- This condition is for newer versions of the tool APIs [>=10.12.0] -->
      <#if tlvStructCppDataDefinitionMap??>
          <#list tlvStructCppDataDefinitionMap as CppImplementationDataType, TlvDataId>
              <#if CppImplementationDataType.eContainer().shortName == struct.shortName && CppImplementationDataType.shortName == member.shortName>
                  <#return TlvDataId>
              </#if>
          </#list>
          <#return -1>
      <#-- This if condition is used for backward compatibility with old version of the APIs [10.9.1] -->
      <#else>
          <#return (tlvDataDefinitionMap[struct.shortName][member.shortName])!-1>
      </#if>
  </#function>

  <#function findTlvMethodArgumentDataId methodName argumentName>
      <#if tlvMethodArgsDataDefinitionMap??>
          <#list tlvMethodArgsDataDefinitionMap as methodEntry, argumentDataMap>
              <#if methodEntry == methodName>
                  <#list argumentDataMap as argEntry, tlvDataId>
                      <#if argEntry == argumentName>
                          <#return tlvDataId>
                      </#if>
                  </#list>
              </#if>
          </#list>
      </#if>
      <#return -1>
  </#function>

This function can be used to list the TLV IDs for all the member of the root struct:

.. code-block:: ftl

  <#list type.subElements as subelement>
    <#local tlvDataId = findTlvStructDataId(type, subelement)>
    <#if tlvDataId != -1>
      <#-- Do something with the TLV Data ID -->
    </#if>
  </#list>

Example Configuration in HADL File
==================================

Below is an example of how a service interface event with a TLV struct data type can be configured in an HADL file.
This example defines a struct named `StructTlv` with various members, each having an associated TLV ID. The interface
`IStructTlv` is then defined with an event `EStructTlv` using the `StructTlv`.

.. code-block:: hadl

    struct StructTlv {
        a(tlvId:4087) of optional<uint8_t>
        b(tlvId:4088) of optional<uint8_t>
        d(tlvId:4090) of uint8_t
        f(tlvId:4092) of optional<string>
        g(tlvId:4093) of optional<variant<int32_t, uint16_t, uint8_t>>
        h(tlvId:4094) of optional<vector<uint16_t>>
        i(tlvId:4095) of optional<array<uint8_t, 65537>>
    }

    interface IStructTlv namespace com.testing.ct.tlv {
        event EStructTlv of StructTlv
    }

.. _Variables used in com API generator: https://dev.azure.com/bosch-denso-common/VRTE-AdaptiveTooling/_wiki/wikis/VRTE-AdaptiveTooling.wiki/5740/Variables-used-in-com-api-generator
.. _The Data Model: https://freemarker.apache.org/docs/pgui_datamodel.html