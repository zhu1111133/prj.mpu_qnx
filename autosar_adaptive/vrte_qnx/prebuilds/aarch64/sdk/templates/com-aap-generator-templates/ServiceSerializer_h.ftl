<#include "HelperMacros.ftl" ignore_missing=true>
${licenseHeader} 
/**
 * \\file  ${name?lower_case}_serializer.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief    Header File for service specific serializer
 *
 */

<#assign namespaces><#list namespaceList as namespace>${namespace.symbol?upper_case}_</#list></#assign>
#ifndef ${namespaces}${name?upper_case}_SERIALIZER_HPP_INCLUDED
#define ${namespaces}${name?upper_case}_SERIALIZER_HPP_INCLUDED

#include "<#list namespaceList as namespace>${namespace.symbol?lower_case}/</#list>${name?lower_case}_common.h"

#include "serializer/SerializerUtils.hpp"
#include "serializer/SerializeBasicTypes.hpp"
#include "serializer/DeserializeBasicTypes.hpp"
#include "serializer/IDeserializer.hpp"
#include "serializer/ISerializer.hpp"

#include <cstring>

<#list namespaceList as namespace>
namespace ${namespace.symbol?lower_case} {
</#list> 
namespace ${name?lower_case}_SD {
<#--------------------------SERIALIZER CONFIGURAION ---------------------------------------------------->
<@generateSerializerGlobalVariables/>
<#--------------------------SERIALIZER CONFIGURAION ---------------------------------------------------->

<#if events?has_content>
    <#list events as event>
        <@GenerateSerializers event.shortName event.type event.shortName />
    </#list>
</#if>

<#if methods?has_content>
    <#list methods as method>
        <#assign hasOutput = false>
        <#if method.arguments?has_content>
            <#assign componentName = "${method.shortName}_call_props">
            <#list method.arguments as methodArg>
                <#assign classSufix = "${method.shortName}_${methodArg.shortName}">
                <@GenerateSerializers classSufix methodArg.type componentName />
                <#if methodArg.direction == "OUT" || methodArg.direction == "INOUT">
                    <#assign hasOutput = true>
                </#if>
            </#list>
        </#if>
        <#if hasOutput == true>
            <@GenerateMethodOutputSerializers method />
        </#if>
    </#list>
</#if>

<#if fields?has_content>
    <#list fields as field>
        <@GenerateSerializers field.shortName field.type field.shortName />
    </#list>
</#if>

} // namespace ${name?lower_case}_SD
<#list revnamespaceList as namespace>
} // namespace ${namespace.symbol?lower_case}
</#list> 

#endif // ${namespaces}${name?upper_case}_SERIALIZER_HPP_INCLUDED
<#macro GenerateSerializers ClassSuffix rootType componentName>
class Serializer_${ClassSuffix} : public ::com::serializer::ISerializer<<@fulltype rootType/>>
{
private:
    ::com::serializer::SerializerSettings settings_;
    ara::com::DeploymentType deploymentType_;

public:
    Serializer_${ClassSuffix}(::com::serializer::SerializerSettings settings, ara::com::DeploymentType deploymentType) : ::com::serializer::ISerializer<<@fulltype rootType/>>(), settings_(settings), deploymentType_(deploymentType)
    {
    }

<#assign direction = "serialize"/>
<#assign GEN_VECTOR_Serializer_list="">
<#assign GEN_MAP_Serializer_list="">
<#assign GEN_VARIANT_Serializer_list="">
<#assign GEN_STRUCTURE_Serializer_list="">
<#assign GEN_ARRAY_Serializer_list="">
<@AnalizeDatatype rootType true componentName />
};

class Deserializer_${ClassSuffix} : public ::com::serializer::IDeserializer<<@fulltype rootType/>>
{
private:
    ::com::serializer::SerializerSettings settings_;
    ara::com::DeploymentType deploymentType_;

public:
    Deserializer_${ClassSuffix}(::com::serializer::SerializerSettings settings, ara::com::DeploymentType deploymentType) : ::com::serializer::IDeserializer<<@fulltype rootType/>>(), settings_(settings), deploymentType_(deploymentType)
    {
    }

<#assign direction = "deserialize"/>
<#assign GEN_VECTOR_Serializer_list="">
<#assign GEN_MAP_Serializer_list="">
<#assign GEN_VARIANT_Serializer_list="">
<#assign GEN_STRUCTURE_Serializer_list="">
<#assign GEN_ARRAY_Serializer_list="">
<@AnalizeDatatype rootType true componentName />
};
</#macro>

<#macro GenerateMethodOutputSerializers method>
class Serializer_Output_${method.shortName} : public ::com::serializer::ISerializer<Output${method.shortName}> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    ara::com::DeploymentType deploymentType_;
<#local argnumber = 0>
<#list method.arguments as argument>
    <#if argument.direction == "OUT" || argument.direction == "INOUT">
    Serializer_${method.shortName}_${argument.shortName} arg${argnumber}s;
    <#local argnumber = argnumber + 1>
    </#if>
</#list>

public:
    <#local argnumber = 0>
    <#local classMembers = []>
    <#list method.arguments as argument>
        <#if argument.direction == "OUT" || argument.direction == "INOUT">
            <#local member>arg${argnumber}s(settings, deploymentType)</#local>
            <#local classMembers += [ member ] />
            <#local argnumber = argnumber + 1>
        </#if>
    </#list>
    Serializer_Output_${method.shortName}(::com::serializer::SerializerSettings settings, ara::com::DeploymentType deploymentType) : ::com::serializer::ISerializer<Output${method.shortName}>(), settings_(settings), deploymentType_(deploymentType), ${classMembers?join(", ")}
    {
    }

    <#-- Tested in Array_Serialization_Deserialization_CT.cpp: ComputeMethodSerializedSize0 - 4 -->
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const Output${method.shortName}* objectp) override
    {
        uint32_t size{0U};
        <#local argnumber = 0>
        <#list method.arguments as argument>
        <#if argument.direction == "OUT" || argument.direction == "INOUT">
        <#local tlvDataId = findTlvMethodArgumentDataId(method.shortName, argument.shortName)>
        <#if tlvDataId gte 0>
        <#if argnumber == 0>
        constexpr uint8_t tlvTagLength{2U};
        uint8_t lengthFieldSize{0U};

        </#if>
        size += tlvTagLength;
        size += arg${argnumber}s.computeSerializedSizeTlv(&(objectp->${argument.shortName}), lengthFieldSize);
        <#else>
        size += arg${argnumber}s.computeSerializedSize(&(objectp->${argument.shortName}));
        </#if>
        <#local argnumber = argnumber + 1>
        </#if>
        </#list>

        return size;
    }

    <#-- Tested in Array_Serialization_Deserialization_CT.cpp: SerializeMethodFailSmallBuffer & SerializeMethodOK0 - 4 -->
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const Output${method.shortName}* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        <#local argnumber = 0>
        <#list method.arguments as argument>
        <#if argument.direction == "OUT" || argument.direction == "INOUT">
        <#local tlvDataId = findTlvMethodArgumentDataId(method.shortName, argument.shortName)>
        <#if tlvDataId gte 0>
        <#if argnumber == 0>
        uint8_t lengthFieldSize{0U};
        uint8_t wireType{0U};
        constexpr uint8_t tlvTagLength{2U};
        </#if>

        length = arg${argnumber}s.computeSerializedSizeTlv(&(objectp->${argument.shortName}), lengthFieldSize);
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        wireType = ::com::serializer::computeWireType<decltype(objectp->${argument.shortName})>(settings_, lengthFieldSize);
        if (!::com::serializer::writeTag(targetbuffer, wireType, ${tlvDataId}))
        {
            return false;
        }
        total_written += tlvTagLength;
        targetbuffer += tlvTagLength;
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        if (!arg${argnumber}s.serializeTlv(targetbuffer, length, &(objectp->${argument.shortName})))
        {
            return false;
        }
        <#else>
        length = arg${argnumber}s.computeSerializedSize(&(objectp->${argument.shortName}));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg${argnumber}s.serialize(targetbuffer, length, &(objectp->${argument.shortName})))
        {
            return false;
        }
        </#if>
        // Rationale for the Coverity comment below (cpp14_m5_0_15_violation):
        // A potential fix for the pointer arithmetic issue could involve using STL arrays 
        // or vectors alongside their iterator methods. However, since these are not currently 
        // utilized in the code, there are no suitable workarounds for the existing C-style arrays.
        
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        // coverity[autosar_cpp14_m5_0_15_violation] There is no workaround using iterators for the C-style arrays.
        targetbuffer += length;
        <#local argnumber = argnumber + 1>
        </#if>
        </#list>

        return true;
    }
};

class Deserializer_Output_${method.shortName} : public ::com::serializer::IDeserializer<Output${method.shortName}>
{
private:
    ::com::serializer::SerializerSettings settings_;
    ara::com::DeploymentType deploymentType_;
<#local argnumber = 0>
<#list method.arguments as argument>
    <#if argument.direction == "OUT" || argument.direction == "INOUT">
    Deserializer_${method.shortName}_${argument.shortName} arg${argnumber}d;
    <#local argnumber = argnumber + 1>
    </#if>
</#list>

public:
    <#local argnumber = 0>
    <#local classMembers=[]>
    <#list method.arguments as argument>
        <#if argument.direction == "OUT" || argument.direction == "INOUT">
            <#local member>arg${argnumber}d(settings, deploymentType)</#local>
            <#local classMembers += [ member ] />
            <#local argnumber = argnumber + 1>
        </#if>
    </#list>
    Deserializer_Output_${method.shortName}(::com::serializer::SerializerSettings settings, ara::com::DeploymentType deploymentType) : ::com::serializer::IDeserializer<Output${method.shortName}>(), settings_(settings), deploymentType_(deploymentType), ${classMembers?join(", ")}
    {
    }

    <#-- Tested in Array_Serialization_Deserialization_CT.cpp: DeserializationMethodReceiveBufferTooSmall0 - 4 & DeserializationMethodArrayOk0 - 4 -->
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, Output${method.shortName}* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        <#local argnumber = 0>
        <#list method.arguments as argument>
        <#if argument.direction == "OUT" || argument.direction == "INOUT">
        <#local tlvDataId = findTlvMethodArgumentDataId(method.shortName, argument.shortName)>
        <#if tlvDataId gte 0>
        <#if argnumber == 0>
        <#local totalNumberOfOutputArguments = countTlvMethodOutArgs(method)>
        uint8_t argLengthFieldSize{0U};
        uint8_t argWireType{0U};
        uint16_t argDataId{0U};

        constexpr uint8_t tlvTagLength{2U};
        constexpr uint16_t expectedNumArgs{${totalNumberOfOutputArguments}U};
        uint16_t deserializedArgCount{0U};
        ara::core::Array<bool, ${totalNumberOfOutputArguments}U> processedDataIds{false};

        while (readLength < length)
        {
            // Check if there's enough buffer left for a TLV tag
            if (length - readLength < tlvTagLength)
            {
                return false;
            }

            if (!(::com::serializer::readTag(receivebuffer + readLength, argWireType, argDataId, tlvTagLength, subReadBytes)))
            {
                return false;
            }
            readLength += subReadBytes;

            argLengthFieldSize = ::com::serializer::computeSizeOfLengthFieldBasedOnWireType(argWireType);
            if (::com::serializer::INVALID_LENGTH_FIELD_SIZE == argLengthFieldSize)
            {
                return false;
            }

            // Check if the total length is enough for the tag and its data
            if (length - readLength < argLengthFieldSize) {
                return false;
            }

            switch (argDataId)
            {
            </#if>
                case ${tlvDataId}:
                    // Check if the received data ID was already processed to ensure this data ID is handled only once
                    if (processedDataIds[${argnumber}U])
                    {
                        return false;
                    }
                    processedDataIds[${argnumber}U] = true;
                    // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
                    if (!arg${argnumber}d.deserializeTlv(receivebuffer + readLength, length - readLength, &(objectp->${argument.shortName}), subReadBytes, argLengthFieldSize))
                    {
                        return false;
                    }
                    deserializedArgCount++;
                    break;
            <#if argument?is_last>
                default:
                    // Unknown tag, skip it or handle it as an error
                    if (!::com::serializer::skipUnknownMember(receivebuffer, length - readLength, argWireType, argLengthFieldSize, settings_, subReadBytes))
                    {
                        return false;
                    }
            }
            readLength += subReadBytes;
        }

        // If a required argument was not found in the serialized byte stream, the deserialization process shall be aborted
        if (expectedNumArgs != deserializedArgCount)
        {
            return false;
        }
            </#if>
        <#else>
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg${argnumber}d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->${argument.shortName}), subReadBytes))
        {
            return false;
        }
        readLength += subReadBytes;
        </#if>
        <#local argnumber = argnumber + 1>
        </#if>
        </#list>
        // coverity[autosar_cpp14_m0_1_9_violation] If deserialization happens successfully, this code block will be reached.
        // coverity[autosar_cpp14_m0_1_2_violation] If deserialization happens successfully, this code block will be reached.
        readbytes = readLength;
        return true;
    }
};
</#macro>

<#macro AnalizeDatatype type isRootType componentName>
<#local actualType = getType(type)>
<#switch actualType.category>
    <#case "VALUE"><@ProcessVALUE actualType isRootType/><#break>
    <#case "ARRAY"><@ProcessARRAY actualType isRootType componentName/><#break>
    <#case "VECTOR"><@ProcessVECTOR actualType isRootType componentName/><#break>
    <#case "STRUCTURE">
        <#local tlvEnabled = isTlvEnabled(actualType.shortName)>
        <#if !tlvEnabled>
            <@ProcessSTRUCTURE actualType isRootType componentName/><#break>
        <#else>
            <@ProcessSTRUCT_TLV actualType isRootType componentName/><#break>
        </#if>
    <#case "STRING"><@ProcessSTRING actualType isRootType/><#break>
    <#case "ASSOCIATIVE_MAP"><@ProcessMAP actualType isRootType componentName/><#break>
    <#case "VARIANT"><@ProcessVARIANT actualType isRootType componentName/><#break>
    <#case "TYPE_REFERENCE"><@ProcessTYPE_REFERENCE actualType isRootType/><#break>
    <#-- No default case required since all possible values are covered according to constr_1578. -->
</#switch>
</#macro>

<#macro ProcessVALUE type isRootType>
    <#if isRootType == true>
        <#local fullType><@fulltype type/></#local>
        <@codegen_HandledByCpp fullType />
    </#if>
</#macro>

<#macro ProcessSTRING type isRootType>
    <#if isRootType == true>
        <#local fullType><@fulltype type/></#local>
        <@codegen_HandledByCpp fullType />
    </#if>
</#macro>

<#macro ProcessTYPE_REFERENCE type isRootType>
    <#if isRootType == true>
        <#local isBitfieldOrEnum = getTypeReferenceType(type)>
        <#--  SWS_VRTE_TOOLING_ENUM_STOP_CON  -->
        <#if isBitfieldOrEnum == "ENUM">
            <#local fullType><@fulltype type/></#local>
            <@codegen_HandledByCpp fullType/>
        </#if>
    </#if>
</#macro>

<#macro ProcessARRAY type isRootType componentName>
    <#if canTypeBeHandledByCpp(type) == false || isRootType == true>
        <@AnalizeDatatype type.templateArguments[0].templateType false componentName/>
        <@codegen_ARRAYfunction type isRootType />
    </#if>
</#macro>

<#macro ProcessVECTOR type isRootType componentName>
    <#if canTypeBeHandledByCpp(type) == false || isRootType == true>
        <@AnalizeDatatype type.templateArguments[0].templateType false componentName/>
        <@codegen_VECTORfunction type isRootType />
    </#if>
</#macro>

<#macro ProcessMAP type isRootType componentName>
    <#if canTypeBeHandledByCpp(type) == false || isRootType == true>
        <@AnalizeDatatype type.templateArguments[0].templateType false componentName/>
        <@AnalizeDatatype type.templateArguments[1].templateType false componentName/>
        <@codegen_MAPfunction type isRootType />
    </#if>
</#macro>

<#macro ProcessVARIANT type isRootType componentName>
    <#list type.templateArguments as templateArgument>
        <@AnalizeDatatype templateArgument.templateType false componentName/>
    </#list>
    <@codegen_VARIANTfunction type isRootType componentName />
</#macro>

<#macro ProcessSTRUCTURE type isRootType componentName>
    <#list type.subElements as subElement>
        <@AnalizeDatatype subElement false componentName/>
    </#list>
    <@codegen_STRUCTUREfunction type isRootType />
</#macro>

<#macro ProcessSTRUCT_TLV type isRootType componentName>
    <#list type.subElements as subElement>
        <@AnalizeDatatype subElement false componentName/>
    </#list>
    <@codegen_STRUCT_TLVfunction type isRootType/>
</#macro>

<#-- Can be tested with rootType string (value, string or enum) -->
<#macro codegen_HandledByCpp type>
<#if direction == "serialize">
public:
    <#-- Tested in String_Serialization_Deserialization_CT.cpp ComputeSerialiedSize1 -->
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const ${type}* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

    <#-- Overloads for API compatibility -->
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const ${type}* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    uint32_t computeSerializedSizeTlv(const ${type}* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    <#-- Tested in String_Serialization_Deserialization_CT.cpp SerializeOKStringLengthField1 -->
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ${type}* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

    <#-- Overloads for API compatibility -->
    inline bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ${type}* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    inline bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const ${type}* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
<#else>

public:
    <#-- Overloads for API compatibility -->
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ${type}* objectp, uint32_t& readbytes) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, 0U);
    }

    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, ${type}* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes, lengthFieldSize);
    }
</#if>
</#macro>

<#-- Can be tested with rootType ara::core::Array<uint8_t, 10> (array) -->
<#macro codegen_ARRAYfunction type isRootType>
<#local templateType = getType(type.templateArguments[0].templateType)>
<#local fullTemplateType><@fulltype templateType/></#local>
<#local arraySize = type.arraySize.mixedText>
<#if !(GEN_VARIANT_Serializer_list?contains(";ara::core::Array<${fullTemplateType}, ${arraySize}U>;"))>
<#assign GEN_VARIANT_Serializer_list=GEN_VARIANT_Serializer_list + ";ara::core::Array<${fullTemplateType}, ${arraySize}U>;">
<#local isArrayHandledByCpp = canTypeBeHandledByCpp(type)>
<#local isTemplateHandledByCpp = canTypeBeHandledByCpp(templateType)>
<#if direction == "serialize">
private:
    <#-- Tested in Array_Serialization_Deserialization_CT.cpp: ComputeSerializedSizeFast0 -->
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const ara::core::Array<${fullTemplateType}, ${arraySize}U>* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        <#if isArrayHandledByCpp>
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
        <#else>
        <#--  Tested in Array_Serialization_Deserialization_CT.cpp: ComputeSerializedSize_ArrayOfStructs0 - 4 -->
        uint32_t length = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? 0U : settings_.sizeArrayLengthField;

        for (uint32_t i = 0U; i < ${arraySize}U; i++)
        {
            <#if isTemplateHandledByCpp>
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            length += ::com::serializer::computeSerializedSize((objectp->data())[i], settings_, lengthFieldSize, hasTlvTag);
            <#else>
            /* RULECHECKER_comment(3, 1, check_pointer_arithmetic_with_non_final, "the array is not null and the size is not out of bounds, since it keeps the number of the elements of the array. the warning would have been completely eliminated if STL vectors or arrays were used for the underlying object representation.", true); */
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            length += computeSerializedSize(&((objectp->data())[i]), lengthFieldSize, hasTlvTag);
            </#if>
        }

        return length;
        </#if>
    }

    <#-- Overloads for API compatibility -->
<#if isRootType>public:<#else>private:</#if>
    <#-- Tested in Array_Serialization_Deserialization_CT.cpp ComputeSerialiedSizeFast0 -->
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSize(const ara::core::Array<${fullTemplateType}, ${arraySize}U>* objectp)<#if isRootType> override</#if>
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSizeTlv(const ara::core::Array<${fullTemplateType}, ${arraySize}U>* objectp, uint8_t& lengthFieldSizeOut)<#if isRootType> override</#if>
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

private:
    <#-- Tested in Array_Serialization_Deserialization_CT.cpp: SerializeOKFast0 -->
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Array<${fullTemplateType}, ${arraySize}U>* objectp, const bool hasTlvTag)
    {
        <#if isArrayHandledByCpp>
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
        <#else>
        <#-- Tested in Array_Serialization_Deserialization_CT.cpp: SerializeArrayOfStructsFailSmallBuffer & SerializeArrayOfStructsOK0 - 4 -->
        uint32_t total_written = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? 0U : settings_.sizeArrayLengthField;
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length{0U};
        uint8_t lengthFieldSize{0U};

        for (uint32_t i = 0U; i < ${arraySize}U; i++)
        {
            <#if isTemplateHandledByCpp>
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            length = ::com::serializer::computeSerializedSize((objectp->data())[i], settings_, lengthFieldSize, hasTlvTag);
            <#else>
            /* RULECHECKER_comment(2, 1, check_pointer_arithmetic_with_non_final, "the array is not null and the size is not out of bounds, since it keeps the number of the elements of the array. the warning would have been completely eliminated if STL vectors or arrays were used for the underlying object representation.", true); */
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            length = computeSerializedSize(&((objectp->data())[i]), lengthFieldSize, hasTlvTag);
            </#if>
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            if (total_written + length > maxsize)
            {
                return false;
            }
            <#if isTemplateHandledByCpp>
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if (!::com::serializer::serialize((objectp->data())[i], &targetbuffer[total_written], length, settings_, hasTlvTag))
            <#else>
            /* RULECHECKER_comment(2, 1, check_pointer_arithmetic_with_non_final, "the array is not null and the size is not out of bounds, since it keeps the number of the elements of the array. the warning would have been completely eliminated if STL vectors or arrays were used for the underlying object representation.", true); */
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if (!serialize(&targetbuffer[total_written], length, &((objectp->data())[i]), hasTlvTag))
            </#if>
            {
                return false;
            }
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
            total_written += length;
        }

        if (settings_.isDynamicLengthFieldSize && hasTlvTag)
        {
            lengthFieldSize = ::com::serializer::computeSizeOfLengthField(total_written);
            // Check if there is enough space to prepend the length field
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            if (lengthFieldSize + total_written > maxsize)
            {
                return false;
            }

            // Shift the serialized data to make space for the length field
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            std::memmove(targetbuffer + lengthFieldSize, targetbuffer, total_written);
            if(!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings_.byteOrder))
            {
                return false;
            }
        }
        else if (0U != settings_.sizeArrayLengthField)
        {
            lengthFieldSize = settings_.sizeArrayLengthField;
            // Subtract the length field size from total_written before writing
            total_written -= lengthFieldSize;
            if(!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings_.byteOrder))
            {
                return false;
            }
        }

        return true;
        </#if>
    }

    <#-- Overloads for API compatibility -->
<#if isRootType>public:<#else>private:</#if>
    <#-- Tested in Array_Serialization_Deserialization_CT.cpp SerializeOKFast0 -->
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Array<${fullTemplateType}, ${arraySize}U>* objectp)<#if isRootType> override</#if>
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Array<${fullTemplateType}, ${arraySize}U>* objectp)<#if isRootType> override</#if>
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
<#else>

private:
    <#-- Tested in Array_Serialization_Deserialization_CT.cpp: DeserializationArrayOkFast0 -->
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the numeber of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Array<${fullTemplateType}, ${arraySize}>* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
    {
        static_cast<void>(lengthFieldSize);
        <#if isArrayHandledByCpp>
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes);
        <#else>
        uint32_t readlength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subreadbytes{0U};
        uint32_t lengthField{0U};
        if (settings_.sizeArrayLengthField > length)
        {
            return false;
        }
        if (settings_.sizeArrayLengthField != 0U)
        {
            ::com::serializer::readLengthField(settings_.sizeArrayLengthField, lengthField, &receivebuffer, settings_.byteOrder);
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
            length -= settings_.sizeArrayLengthField;
        }
        for (uint32_t i = 0U; i < ${arraySize}U; i++)
        {
            <#if isTemplateHandledByCpp>
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if (!::com::serializer::deserialize((objectp->data())[i], &receivebuffer[readlength], length - readlength, settings_, subreadbytes))
            <#else>
            /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
            /* RULECHECKER_comment(2, 1, check_pointer_arithmetic_with_non_final, "the array is not null and the size is not out of bounds, since it keeps the number of the elements of the array. the warning would have been completely eliminated if STL vectors or arrays were used for the underlying object representation.", true); */
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if (!deserialize(&receivebuffer[readlength], length - readlength, &((objectp->data())[i]), subreadbytes))
            </#if>
            {
                return false;
            }
            readlength += subreadbytes;
        }

        if((settings_.sizeArrayLengthField != 0U) && (lengthField != readlength))
        {
            return false;
        }
        readbytes = readlength + settings_.sizeArrayLengthField;
        return true;
        </#if>
    }

    <#-- Overloads for API compatibility -->
<#if isRootType>public:<#else>private:</#if>
    <#--- Tested in Array_Serialization_Deserialization_CT.cpp DeserializationArrayOkFast0 --->
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Array<${fullTemplateType}, ${arraySize}>* objectp, uint32_t& readbytes)<#if isRootType> override</#if>
    {
        uint8_t lengthFieldSize{0U};
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, ara::core::Array<${fullTemplateType}, ${arraySize}>* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)<#if isRootType> override</#if>
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
</#if>
</#if>
</#macro>

<#-- Can be tested with rootType ara::core::Vector<uint8_t> (vector) -->
<#macro codegen_VECTORfunction type isRootType>
<#local templateType=getType(type.templateArguments[0].templateType)>
<#local fullTemplateType><@fulltype templateType/></#local>
<#if !(GEN_VECTOR_Serializer_list?contains(";ara::core::Vector<${fullTemplateType}>;"))>
<#assign GEN_VECTOR_Serializer_list=GEN_VECTOR_Serializer_list + ";ara::core::Vector<${fullTemplateType}>;">
<#local isVectorHandledByCpp = canTypeBeHandledByCpp(type)>
<#local isTemplateHandledByCpp = canTypeBeHandledByCpp(templateType)>
<#if direction == "serialize">
private:
    <#-- Tested in Vector_Serialization_Deserialization_CT.cpp: computeSerializedSize_u8Vector -->
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const ara::core::Vector<${fullTemplateType}>* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        <#if isVectorHandledByCpp>
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
        <#else>
        uint32_t length = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? 0U : settings_.sizeVectorLengthField;

        for (uint32_t i = 0U; i < objectp->size(); i++)
        {
            <#if isTemplateHandledByCpp >

            // rational for the rulechecker comment below (cpp14_m5_0_15_violation): the potential fix for
            // the pointer arithmetic would have been consisted of using, as an alternative, the STL arrays
            // or vectors with their iterators methods. But, as they are not currently used, there is no
            // possible workaround for the classic C-style arrays.
            
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            // coverity[autosar_cpp14_m5_0_15_violation] The pointer is arithmetic happens here in order to facilitate the usage of std::copy, which manages the source and the destination memory areas.
            length += ::com::serializer::computeSerializedSize((objectp->data())[i], settings_, lengthFieldSize, hasTlvTag);
            <#else>
            /* RULECHECKER_comment(3, 1, check_pointer_arithmetic_with_non_final, "the array is not null and the size is not out of bounds, since it keeps the number of the elements of the array. the warning would have been completely eliminated if STL vectors or arrays were used for the underlying object representation.", true); */
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            length += computeSerializedSize(&((objectp->data())[i]), lengthFieldSize, hasTlvTag);
            </#if>
        }

        return length;
        </#if>
    }

    <#-- Overloads for API compatibility -->
<#if isRootType>public:<#else>private:</#if>
    <#-- Tested in Vector_Serialization_Deserialization_CT.cpp computeSerializedSize_u8Vector -->
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSize(const ara::core::Vector<${fullTemplateType}>* objectp)<#if isRootType> override</#if>
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSizeTlv(const ara::core::Vector<${fullTemplateType}>* objectp, uint8_t& lengthFieldSizeOut)<#if isRootType> override</#if>
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<${fullTemplateType}>* objectp, const bool hasTlvTag)
    {
        <#if isVectorHandledByCpp>
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
        <#else>
        uint32_t total_written = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? 0U : settings_.sizeVectorLengthField;
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length{0U};
        uint8_t lengthFieldSize{0U};

        for (uint32_t i = 0U; i < objectp->size(); i++)
        {
            <#if isTemplateHandledByCpp>
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            length = ::com::serializer::computeSerializedSize((objectp->data())[i], settings_, lengthFieldSize, hasTlvTag);
            <#else>
            <#-- Tested in Vector_Serialization_Deserialization_CT.cpp: serialized_arrayStringVectorxxx -->
            /* RULECHECKER_comment(2, 1, check_pointer_arithmetic_with_non_final, "The warning will be completely removed if the underlying object representation will be final (cannot be derived from).", true); */
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            length = computeSerializedSize(&((objectp->data())[i]), lengthFieldSize, hasTlvTag);
            </#if>
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            if (total_written + length > maxsize)
            {
                return false;
            }
            <#if isTemplateHandledByCpp>
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if (!::com::serializer::serialize((objectp->data())[i], &targetbuffer[total_written], length, settings_, hasTlvTag))
            <#else>
            <#-- Tested in Vector_Serialization_Deserialization_CT.cpp: serialized_arrayStringVectorxxx -->
            /* RULECHECKER_comment(2, 1, check_pointer_arithmetic_with_non_final, "The warning will be completely removed if the underlying object representation will be final (cannot be derived from).", true); */
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if (!serialize(&targetbuffer[total_written], length, &((objectp->data())[i]), hasTlvTag))
            </#if>
            {
                return false;
            }
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
            total_written += length;
        }

        if (settings_.isDynamicLengthFieldSize && hasTlvTag)
        {
            lengthFieldSize = ::com::serializer::computeSizeOfLengthField(total_written);
            // Check if there is enough space to prepend the length field
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            if (lengthFieldSize + total_written > maxsize)
            {
                return false;
            }

            // Shift the serialized data to make space for the length field
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            std::memmove(targetbuffer + lengthFieldSize, targetbuffer, total_written);
            if (!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings_.byteOrder))
            {
                return false;
            }
        }
        else if (0U != settings_.sizeVectorLengthField)
        {
            lengthFieldSize = settings_.sizeVectorLengthField;
            // Subtract the length field size from total_written before writing
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            total_written -= lengthFieldSize;
            if(!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings_.byteOrder))
            {
                return false;
            }
        }

        return true;
        </#if>
    }

    <#-- Overloads for API compatibility -->
<#if isRootType>public:<#else>private:</#if>
    <#-- Tested in Vector_Serialization_Deserialization_CT.cpp serialized_u8Vector_OK -->
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<${fullTemplateType}>* objectp)<#if isRootType> override</#if>
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<${fullTemplateType}>* objectp)<#if isRootType> override</#if>
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
<#else>

private:
    <#-- Tested in Vector_Serialization_Deserialization_CT.cpp: deserialize_u8VectorSize4_OK -->
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<${fullTemplateType}>* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
    {
        static_cast<void>(lengthFieldSize);
        <#if isVectorHandledByCpp>
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes);
        <#else>
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subreadbytes{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t vectorlength{0U};

        if (settings_.sizeVectorLengthField > length)
        {
            return false;
        }

        ::com::serializer::readLengthField(settings_.sizeVectorLengthField, vectorlength, &receivebuffer, settings_.byteOrder);
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        length -= settings_.sizeVectorLengthField;

        if (vectorlength > length)
        {
            return false;
        }

        uint32_t totalReadFromVector{0U};
        objectp->clear();

        while (totalReadFromVector < vectorlength)
        {
            ${fullTemplateType} tempObj;
            <#if isTemplateHandledByCpp>
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if (!::com::serializer::deserialize(tempObj, &receivebuffer[totalReadFromVector], vectorlength - totalReadFromVector, settings_, subreadbytes))
            <#else>
            <#-- Tested in Vector_Serialization_Deserialization_CT.cpp: deserialize_arrayStringVectorxxx -->
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if (!deserialize(&receivebuffer[totalReadFromVector], vectorlength - totalReadFromVector, &tempObj, subreadbytes))
            </#if>
            {
                return false;
            }
            objectp->push_back(std::move(tempObj));
            totalReadFromVector += subreadbytes;
        }
        readbytes = vectorlength + settings_.sizeVectorLengthField;
        return true;
        </#if>
    }

    <#-- Overloads for API compatibility -->
<#if isRootType>public:<#else>private:</#if>
    <#--- Tested in Vector_Serialization_Deserialization_CT.cpp deserialize_u8VectorSize4_OK --->
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<${fullTemplateType}>* objectp, uint32_t& readbytes)<#if isRootType> override</#if>
    {
        uint8_t lengthFieldSize{0U};
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<${fullTemplateType}>* objectp, uint32_t& readbytes,  uint8_t lengthFieldSize)<#if isRootType> override</#if>
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
</#if>
</#if>
</#macro>

<#-- Can be tested with struct -->
<#macro codegen_STRUCTUREfunction type isRootType>
<#local structureType><@fulltype type/></#local>
<#if !(GEN_STRUCTURE_Serializer_list?contains(";${structureType};"))>
<#assign GEN_STRUCTURE_Serializer_list=GEN_STRUCTURE_Serializer_list + ";${structureType};">
<#if direction == "serialize">
private:
    <#-- Tested in Struct_Serialization_Deserialization_CT.cpp: ComputeSerializedSizexxx -->
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const ${structureType}* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        uint32_t length{0U};
        <#list type.subElements as subelement>
        <#if canTypeBeHandledByCpp(subelement) == true>
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->${subelement.shortName}, settings_); // ${subelement.typeReference.typeReference.category}
        <#else>
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        length += computeSerializedSize(&(objectp->${subelement.shortName})); // ${subelement.typeReference.typeReference.category}
        </#if>
        </#list>
        <#if type.subElements?size == 0>
        static_cast<void>(objectp);
        </#if>
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
        lengthFieldSize = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? ::com::serializer::computeSizeOfLengthField(length) : settings_.sizeStructLengthField;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += lengthFieldSize;

        return length;
    }

    <#-- Overloads for API compatibility -->
<#if isRootType>public:<#else>private:</#if>
    <#-- Tested in Struct_Serialization_Deserialization_CT.cpp ComputeSerializedSize0 -->
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const ${structureType}* objectp)<#if isRootType> override</#if>
    {
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSizeTlv(const ${structureType}* objectp, uint8_t &lengthFieldSizeOut)<#if isRootType> override</#if>
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

private:
    // RULECHECKER_comment(4, 1, check_max_cyclomatic_complexity, "Generated code, the number of cyclomatic complexity is not relevant. For understandability, do not modify.", true)
    // RULECHECKER_comment(3, 1, check_max_instructions, "Generated code, the number of instructions is not relevant. For understandability, do not modify.", true)
    // RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true)
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ${structureType}* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length{0U};
        uint32_t total_written{0U};
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        uint8_t lengthFieldSize{0U};

        // Ensure that the buffer has enough space for the struct size that we want to prepend at the end
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        total_written = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? 0U : settings_.sizeStructLengthField;

        <#if type.subElements?size == 0>
        static_cast<void>(objectp);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }

        </#if>
        <#list type.subElements as subelement>
        <#local subElementCanBeHandledByCpp = canTypeBeHandledByCpp(subelement)>
        // serialize ${subelement.typeReference.typeReference.category} of type ${subelement.typeReference.typeReference.shortName}
        <#if subElementCanBeHandledByCpp>
        length = ::com::serializer::computeSerializedSize(objectp->${subelement.shortName}, settings_);
        <#else>
        length = computeSerializedSize(&(objectp->${subelement.shortName}));
        </#if>
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        <#if subElementCanBeHandledByCpp>
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->${subelement.shortName}, &targetbuffer[total_written], length, settings_))
        <#else>
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!serialize(&targetbuffer[total_written], length, &(objectp->${subelement.shortName})))
        </#if>
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        </#list>

        if (settings_.isDynamicLengthFieldSize && hasTlvTag)
        {
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            lengthFieldSize = ::com::serializer::computeSizeOfLengthField(total_written);
            // Check if there is enough space to prepend the length field
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            if (lengthFieldSize + total_written > maxsize)
            {
                return false;
            }

            // Shift the serialized data to make space for the length field
            // coverity[autosar_cpp14_m5_0_15_violation] The pointer is managed by std::memmove in this case. No workaround when using C-style pointers.
            std::memmove(targetbuffer + lengthFieldSize, targetbuffer, total_written);
            if(!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings_.byteOrder))
            {
                return false;
            }
        }
        else if (0U != settings_.sizeStructLengthField)
        {
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            lengthFieldSize = settings_.sizeStructLengthField;
            // Subtract the length field size from total_written before writing
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            total_written -= lengthFieldSize;
            if (!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings_.byteOrder))
            {
                return false;
            }
        }

        return true;
    }

    <#-- Overloads for API compatibility -->
<#if isRootType>public:<#else>private:</#if>
    <#-- Tested in Struct_Serialization_Deserialization_CT.cpp SerializeTargetBufferOK4 -->
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ${structureType}* objectp)<#if isRootType> override</#if>
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const ${structureType}* objectp)<#if isRootType> override</#if>
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
<#else>

private:
    <#-- Tested in Struct_Serialization_Deserialization_CT.cpp: DeserializeBufferxxx -->
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ${structureType}* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subreadbytes{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t structLength{0U};
        <#if type.subElements?size == 0>
        static_cast<void>(subreadbytes);
        static_cast<void>(objectp);
        static_cast<void>(lengthFieldSize);
        </#if>

        if (0U == lengthFieldSize)
        {
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            lengthFieldSize = settings_.sizeStructLengthField;
        }

        if (lengthFieldSize > length)
        {
            return false;
        }
        // coverity[autosar_cpp14_m0_1_9_violation] The else case for no length field not needed: The static length field size must be non-zero for TLV during configuration.
        // coverity[autosar_cpp14_m0_1_2_violation] The else case for no length field not needed: The static length field size must be non-zero for TLV during configuration.
        if (0U != lengthFieldSize)
        {
            ::com::serializer::readLengthField(lengthFieldSize, structLength, &receivebuffer, settings_.byteOrder);
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] The variable is used.
            length -= lengthFieldSize;
        }
        
        <#list type.subElements as subelement>
        <#local subElementCanBeHandledByCpp = canTypeBeHandledByCpp(subelement)>
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        <#if subElementCanBeHandledByCpp>
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->${subelement.shortName}, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        <#else>
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!deserialize(&receivebuffer[readLength], length - readLength, &(objectp->${subelement.shortName}), subreadbytes))
        </#if>
        {
            return false;
        }
        readLength += subreadbytes;
        </#list>
        if (0U != lengthFieldSize)
        {
            /* If there is any additional data at the end of the struct that the receiver does not recognize,
             * the data will be discarded and the deserialize function will return true (SWS_CM_10219).
             * If there is not enough data to deserialize, the deserialize function will return false. */
            if (readLength > structLength)
            {
                // coverity[autosar_cpp14_m0_1_2_violation] The code is reachable when there is not enough data to deserialize.
                return false;
            }
            readbytes = structLength + lengthFieldSize;
        }
        else
        {
            // coverity[autosar_cpp14_m0_1_9_violation] If the length of the field or struct field is 0, this code block will be reached.
            // coverity[autosar_cpp14_m0_1_2_violation] If deserialization happens successfully, this code block will be reached.
            readbytes = readLength;
        }

        return true;
    }

    <#-- Overloads for API compatibility -->
<#if isRootType>public:<#else>private:</#if>
    <#-- Tested in Struct_Serialization_Deserialization_CT.cpp DeserializeBufferOK4 -->
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ${structureType}* objectp, uint32_t& readbytes)<#if isRootType> override</#if>
    {
        return deserialize(receivebuffer, length, objectp, readbytes, 0U);
    }

    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, ${structureType}* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)<#if isRootType> override</#if>
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
</#if>
</#if>
</#macro>

<#-- TLV Helper Macros / Functions Section -->
<#--
computeSerializationSizeCall Macro:

Constructs a code snippet for computing the serialized size of a given subelement.
This function does not perform serialization but prepares the code required to
calculate the size for buffer allocation purposes.

Parameters:
    - subelementName: The name or expression representing the subelement whose size is to be computed.
    - isCppHandled: Boolean indicating whether the size computation is handled by C++ library functions.

Returns a string representing the code to compute the serialized size of the subelement.
The returned code snippet will vary depending on whether the subelement is handled by C++,
or requires a default size computation call.
-->
<#function computeSerializationSizeCall subelementName isCppHandled>
    <#if isCppHandled>
        <#return "::com::serializer::computeSerializedSize(" + subelementName + ", settings_, lengthFieldSize, true);">
    <#else>
        <#return "computeSerializedSize(&(" + subelementName + "), lengthFieldSize, true);">
    </#if>
</#function>

<#--
serializeStructElement Macro:

Generates the C++ code required to serialize a given subelement. If the subelement is optional
and does not have a value, the function will skip serialization and return early. Otherwise,
it will compute the serialized size, check buffer capacity, write the appropriate TLV tag, and
serialize the subelement's content into the target buffer.

Parameters:
    - subelementName: The name or expression representing the subelement to be serialized.
    - isOptional: Boolean indicating whether the subelement is optional (i.e., it may or may not have a value).
    - isCppHandled: Boolean indicating whether the serialization logic is handled by a C++ library function.
    - tlvDataId: The TLV Data ID associated with the subelement, used for creating the TLV tag.
    - wireTypeFunc: A function or expression that computes the wire type for the subelement.
-->
<#macro serializeStructElement subelementName isOptional isCppHandled tlvDataId wireTypeFunc>
    <#if isOptional>
        if (${subelementName}.has_value())
        <#-- Dereference the optional subelement -->
        <#local dereference = "*" + subelementName>
    <#else>
        <#-- Use the subelement name directly -->
        <#local dereference = subelementName>
    </#if>
        {
        <#if isCppHandled>
            length = ::com::serializer::computeSerializedSize(${dereference}, settings_, lengthFieldSize, true);
        <#else>
            length = computeSerializedSize(&(${dereference}), lengthFieldSize, true);
        </#if>
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            if ((total_written + length + tlvTagLength) > maxsize)
            {
                return false;
            }
            wireType = ${wireTypeFunc}(settings_, lengthFieldSize);

            // Rationale for the Coverity comments (m5-0-15) below:
            // The use of STL iterators and operations would eliminate the warning;
            // however, they result in suboptimal performance for the current use case.

            // coverity[autosar_cpp14_m5_0_15_violation] Pointer arithmetic is used for performance reasons. Refer to the rationale above.
            if (!::com::serializer::writeTag(targetbuffer + total_written, wireType, ${tlvDataId}U))
            {
                return false;
            }
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
            total_written += tlvTagLength;
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            if ((length + total_written) > maxsize)
            {
                return false;
            }
        <#if isCppHandled>
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if (!::com::serializer::serialize(${dereference}, &targetbuffer[total_written], length, settings_, true))
        <#else>
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if (!serialize(&targetbuffer[total_written], length, &(${dereference}), true))
        </#if>
            {
                return false;
            }
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
            total_written += length;
        }
</#macro>

<#-- Can be tested with struct -->
<#macro codegen_STRUCT_TLVfunction type isRootType>
<#local structureType><@fulltype type/></#local>
<#if !(GEN_STRUCTURE_Serializer_list?contains(";${structureType};"))>
<#assign GEN_STRUCTURE_Serializer_list=GEN_STRUCTURE_Serializer_list + ";${structureType};">
<#if direction == "serialize">
private:
    <#-- Tested in Struct_TLV_CT.cpp: Serializer_* -->
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const ${structureType}* objectp, uint8_t& lengthFieldSizeOut, const bool hasTlvTag)
    {
        uint32_t length{0U};
        constexpr uint8_t tlvTagLength{2U};

        <#-- Iterate over each subelement and generate the serialization code -->
        <#list type.subElements as subelement>
        <#local subElementCanBeHandledByCpp = canTypeBeHandledByCpp(subelement)>
        <#local tlvDataId = findTlvStructMemberDataId(type, subelement)>
        <#if tlvDataId gte 0>
        <#if subelement.isOptional>
        // This is an optional member, check if it has a value
        if (objectp->${subelement.shortName}.has_value())
        {
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            length += tlvTagLength;
            {
                // RULECHECKER_comment(1, 1, check_single_use_pod_variable, "This variable is required for computeSerializedSize.", true)
                uint8_t lengthFieldSize; // Output variable for member length field
                // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
                length += ${computeSerializationSizeCall("*objectp->" + subelement.shortName, subElementCanBeHandledByCpp)}
            }
        }
        <#else>
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += tlvTagLength;
        {
            // RULECHECKER_comment(1, 1, check_single_use_pod_variable, "This variable is required for computeSerializedSize.", true)
            uint8_t lengthFieldSize; // Output variable for member length field
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            length += ${computeSerializationSizeCall("objectp->" + subelement.shortName, subElementCanBeHandledByCpp)}
        }
        </#if>
        </#if>
        </#list>

        if (deploymentType_ == ara::com::DeploymentType::SOME_IP)
        {
            lengthFieldSizeOut = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? ::com::serializer::computeSizeOfLengthField(length) : settings_.sizeStructLengthField;
        }
        else
        {
            lengthFieldSizeOut = 4U; // Overwrite to 4 bytes for TLV-enabled IPC deployments to include a length field for handling optional members.
        }
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += lengthFieldSizeOut;

        return length;
    }

    <#-- Overloads for API compatibility -->
<#if isRootType>public:<#else>private:</#if>
    <#-- Tested in Struct_TLV_CT.cpp: Serializer_* -->
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This method is an overloaded function and is, therefore, utilized in the implementation.
    uint32_t computeSerializedSize(const ${structureType}* objectp)<#if isRootType> override</#if>
    {
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        uint8_t lengthFieldSize{0U};
        // Call the overloaded function providing the local lengthFieldSize
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    <#-- Tested in Struct_TLV_CT.cpp: Serializer_* -->
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This method is an overloaded function and is, therefore, utilized in the implementation.
    uint32_t computeSerializedSizeTlv(const ${structureType}* objectp, uint8_t& lengthFieldSizeOut)<#if isRootType> override</#if>
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

private:
    <#-- Tested in Struct_TLV_CT.cpp: Serializer_* -->
    /* RULECHECKER_comment(5, 1, check_max_maintainable_code_lines, "Machine-generated code, the complexity is not relevant.", true); */
    /* RULECHECKER_comment(4, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
    /* RULECHECKER_comment(3, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ${structureType}* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length{0U};
        uint32_t total_written{0U};
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        uint8_t lengthFieldSize{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
        uint8_t wireType{0U};
        constexpr uint8_t tlvTagLength{2U};

        // Ensure that the buffer has enough space for the struct size that we want to prepend at the end
        if (deploymentType_ == ara::com::DeploymentType::SOME_IP)
        {
            total_written = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? 0U : settings_.sizeStructLengthField;
        }
        else
        {
            total_written = 4U; // Overwrite to 4 bytes for TLV-enabled IPC deployments to include a length field for handling optional members.
        }

        <#-- Iterate over each subelement and generate the serialization code -->
        <#list type.subElements as subelement>
        <#local subElementCanBeHandledByCpp = canTypeBeHandledByCpp(subelement)>
        <#local tlvDataId = findTlvStructMemberDataId(type, subelement)>
        <#if tlvDataId gte 0>
        <#assign wireTypeFunc = "::com::serializer::computeWireType<decltype(objectp->" + (subelement.isOptional?then(subelement.shortName + ")::value_type", subelement.shortName + ")")) + ">">
        <#-- Generate the serialization code for the subelement -->
        <@serializeStructElement "objectp->" + subelement.shortName subelement.isOptional subElementCanBeHandledByCpp tlvDataId wireTypeFunc />
        </#if>
        </#list>

        if (settings_.isDynamicLengthFieldSize && hasTlvTag)
        {
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            lengthFieldSize = ::com::serializer::computeSizeOfLengthField(total_written);
            // Check if there is enough space to prepend the length field
            if (lengthFieldSize + total_written > maxsize)
            {
                return false;
            }

            // Shift the serialized data to make space for the length field
            // coverity[autosar_cpp14_m5_0_15_violation] There is no workaround available for using iterators with C-style arrays.
            std::memmove(targetbuffer + lengthFieldSize, targetbuffer, total_written);
            if (!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings_.byteOrder))
            {
                return false;
            }
        }
        else if (0U != settings_.sizeStructLengthField)
        {
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            lengthFieldSize = settings_.sizeStructLengthField;
            // Subtract the length field size from total_written before writing
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            total_written -= lengthFieldSize;
            if (!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings_.byteOrder))
            {
                return false;
            }
        }
        else if (deploymentType_ == ara::com::DeploymentType::IPC)
        {
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            lengthFieldSize = 4U; // Overwrite to 4 bytes for TLV-enabled IPC deployments to include a length field for handling optional members.
            // Subtract the length field size from total_written before writing
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            total_written -= lengthFieldSize;
            if (!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings_.byteOrder))
            {
                return false;
            }
        }

        return true;
    }

    <#-- Overloads for API compatibility -->
<#if isRootType>public:<#else>private:</#if>
    <#-- Tested in Struct_TLV_CT.cpp: Serializer_* -->
    /* RULECHECKER_comment(6, 1, check_max_maintainable_code_lines, "Machine-generated code, the complexity is not relevant.", true); */
    /* RULECHECKER_comment(5, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
    /* RULECHECKER_comment(4, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This method is an overloaded function and is, therefore, utilized in the implementation.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ${structureType}* objectp)<#if isRootType> override</#if>
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    <#-- Tested in Struct_TLV_CT.cpp: Serializer_* -->
    /* RULECHECKER_comment(6, 1, check_max_maintainable_code_lines, "Machine-generated code, the complexity is not relevant.", true); */
    /* RULECHECKER_comment(5, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
    /* RULECHECKER_comment(4, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This method is an overloaded function and is, therefore, utilized in the implementation.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const ${structureType}* objectp)<#if isRootType> override</#if>
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
<#else>

private:
    <#-- Tested in Struct_TLV_CT.cpp: Deserializer_* -->
    /* RULECHECKER_comment(5, 1, check_max_maintainable_code_lines, "Machine-generated code, the complexity is not relevant.", true); */
    /* RULECHECKER_comment(4, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
    /* RULECHECKER_comment(3, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ${structureType}* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t structLength{length}; // Default to the total length of the buffer
        <#local totalNumberOfMembers = 0>
        <#local totalNumberOfNonOptionalMembers = 0>
        <#list type.subElements as subelement>
            <#local totalNumberOfMembers++>
            <#if !subelement.isOptional>
                <#local totalNumberOfNonOptionalMembers++>
            </#if>
        </#list>
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
        ara::core::Array<bool, ${totalNumberOfMembers}U> processedDataIds{false};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
        uint16_t nonOptionalMembersCounter{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
        const uint16_t totalNumberOfNonOptionalMembers{${totalNumberOfNonOptionalMembers}U};

        if (0U == lengthFieldSize)
        {
            // Overwrite to 4 bytes for TLV-enabled IPC deployments to include a length field for handling optional members.
            lengthFieldSize = (deploymentType_ == ara::com::DeploymentType::IPC) ? 4U : settings_.sizeStructLengthField;
        }

        // coverity[autosar_cpp14_m0_1_9_violation] The else condition for the absence of a length field is unnecessary, as the static length field size must be non-zero during TLV configuration.
        // coverity[autosar_cpp14_m0_1_2_violation] The else condition for the absence of a length field is unnecessary, as the static length field size must be non-zero during TLV configuration.
        if (0U != lengthFieldSize)
        {
            if (lengthFieldSize > length)
            {
                return false;
            }
            ::com::serializer::readLengthField(lengthFieldSize, structLength, &receivebuffer, settings_.byteOrder);
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] The variable is used.
            length -= lengthFieldSize;
            if (structLength > length)
            {
                return false;
            }
        }

        while (readLength < structLength)
        {
            uint8_t memberWireType{0U};
            uint16_t memberDataId{0U};
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
            // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
            uint8_t memberLengthFieldSize{0U};
            // coverity[autosar_cpp14_m5_0_15_violation] There is no workaround available for using iterators with C-style arrays.
            if (!(::com::serializer::readTag(receivebuffer + readLength, memberWireType, memberDataId, 2U, subReadBytes)))
            { 
                return false;
            }

            readLength += subReadBytes;
            memberLengthFieldSize = ::com::serializer::computeSizeOfLengthFieldBasedOnWireType(memberWireType);

            if (::com::serializer::INVALID_LENGTH_FIELD_SIZE == memberLengthFieldSize)
            {
                return false;
            }

            switch (memberDataId)
            {
        <#list type.subElements as subelement>
            <#local subElementCanBeHandledByCpp = canTypeBeHandledByCpp(subelement)>
            <#local subElementDataId = findTlvStructMemberDataId(type, subelement)>
            <#local actualType = getType(subelement)>
                case ${subElementDataId}U:
                    // Check if the received data ID was already processed to ensure this data ID is handled only once
                    if (processedDataIds[${subelement?index}U])
                    {
                        return false;
                    }
                    processedDataIds[${subelement?index}U] = true;
            <#if subelement.isOptional>
                    objectp->${subelement.shortName}.emplace();
                    // deserialize ${actualType.category} of type ${subelement.typeReference.typeReference.shortName}: This is an optional member.
                <#if "VALUE" == actualType.category || "TYPE_REFERENCE" == actualType.category>
                    // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
                    if (!::com::serializer::deserialize(*objectp->${subelement.shortName}, &receivebuffer[readLength], structLength - readLength, settings_, subReadBytes))
                <#elseif subElementCanBeHandledByCpp>
                    // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
                    if (!::com::serializer::deserialize(*objectp->${subelement.shortName}, &receivebuffer[readLength], structLength - readLength, settings_, subReadBytes, memberLengthFieldSize))
                <#elseif "VARIANT" == actualType.category>
                    // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
                    if (!deserialize(&receivebuffer[readLength], structLength - readLength, &(*objectp->${subelement.shortName}), subReadBytes, memberLengthFieldSize, true))
                <#else>
                    // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
                    if (!deserialize(&receivebuffer[readLength], structLength - readLength, &(*objectp->${subelement.shortName}), subReadBytes, memberLengthFieldSize))
                </#if>
                    {
                       return false;
                    }
            <#else>
                    // deserialize ${actualType.category} of type ${subelement.typeReference.typeReference.shortName}
                <#if "VALUE" == actualType.category || "TYPE_REFERENCE" == actualType.category>
                    // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
                    if (!::com::serializer::deserialize(objectp->${subelement.shortName}, &receivebuffer[readLength], structLength - readLength, settings_, subReadBytes))
                <#elseif subElementCanBeHandledByCpp>
                    // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
                    if (!::com::serializer::deserialize(objectp->${subelement.shortName}, &receivebuffer[readLength], structLength - readLength, settings_, subReadBytes, memberLengthFieldSize))
                <#elseif "VARIANT" == actualType.category>
                    // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
                    if (!deserialize(&receivebuffer[readLength], structLength - readLength, &(objectp->${subelement.shortName}), subReadBytes, memberLengthFieldSize, true))
                <#else>
                    // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
                    if (!deserialize(&receivebuffer[readLength], structLength - readLength, &(objectp->${subelement.shortName}), subReadBytes, memberLengthFieldSize))
                </#if>
                    {
                       return false;
                    }
                    // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint16_t, the calculation will not cause wrap-around.
                    nonOptionalMembersCounter++;
            </#if>
                    readLength += subReadBytes;
                    break;
        </#list>
                default:
                    if (!::com::serializer::skipUnknownMember(receivebuffer, structLength - readLength, memberWireType, memberLengthFieldSize, settings_, subReadBytes))
                    {
                        return false;
                    }
                    readLength += subReadBytes;
                    break;
            };
        }

        <#-- see PRS_SOMEIP_00218__COM -->
        if (nonOptionalMembersCounter != totalNumberOfNonOptionalMembers)
        {
            return false;
        }

        readbytes = structLength + lengthFieldSize;
        return true;
    }

    <#-- Overloads for API compatibility -->
<#if isRootType>public:<#else>private:</#if>
    <#-- Tested in Struct_TLV_CT.cpp: Deserializer_* -->
    /* RULECHECKER_comment(6, 1, check_max_maintainable_code_lines, "Machine-generated code, the complexity is not relevant.", true); */
    /* RULECHECKER_comment(5, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
    /* RULECHECKER_comment(4, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This method is an overloaded function and is, therefore, utilized in the implementation.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ${structureType}* objectp, uint32_t& readbytes)<#if isRootType> override</#if>
    {
        return deserialize(receivebuffer, length, objectp, readbytes, 0U);
    }

    <#-- Tested in Struct_TLV_CT.cpp: Deserializer_* -->
    /* RULECHECKER_comment(6, 1, check_max_maintainable_code_lines, "Machine-generated code, the complexity is not relevant.", true); */
    /* RULECHECKER_comment(5, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
    /* RULECHECKER_comment(4, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This method is an overloaded function and is, therefore, utilized in the implementation.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, ${structureType}* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)<#if isRootType> override</#if>
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
</#if>
</#if>
</#macro>

<#-- Can be tested with ara::core::Map<uint8_t, uint32_t> (map) -->
<#macro codegen_MAPfunction type isRootType>
<#local keyType = getType(type.templateArguments[0].templateType)>
<#local valueType = getType(type.templateArguments[1].templateType)>
<#local keyFullType><@fulltype keyType /></#local>
<#local valueFullType><@fulltype valueType /></#local>
<#if !(GEN_MAP_Serializer_list?contains(";ara::core::Map<${keyFullType}, ${valueFullType}>;"))>
<#assign GEN_MAP_Serializer_list=GEN_MAP_Serializer_list + ";ara::core::Map<${keyFullType}, ${valueFullType}>;">
<#local isMapHandledByCpp = canTypeBeHandledByCpp(type)>
<#local isKeyHandledByCpp = canTypeBeHandledByCpp(keyType)>
<#local isValueHandledByCpp = canTypeBeHandledByCpp(valueType)>
<#--  SWS_VRTE_TOOLING_VALIDATIONCONSTRAINTS_CMPLX_TYPE_KEY  -->
<#if direction == "serialize">
private:
    <#-- Tested in Map_Serialization_Deserialization_CT.cpp: computeSerializedSize_simpleMap -->
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const ara::core::Map<${keyFullType}, ${valueFullType}>* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        <#if isMapHandledByCpp>
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
        <#else>
        uint32_t length = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? 0U : settings_.sizeMapLengthField;

        for (auto it = objectp->begin(); it != objectp->end() ; it++)
        {
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            length += ::com::serializer::computeSerializedSize(it->first, settings_, lengthFieldSize);
            <#if isValueHandledByCpp>
            <#-- Tested in Map_Serialization_Deserialization_CT.cpp: computeSerializedSize_MapString -->
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            length += ::com::serializer::computeSerializedSize(it->second, settings_, lengthFieldSize);
            <#else>
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            length += computeSerializedSize(&it->second);
            </#if>
        }

        return length;
        </#if>
    }

    <#-- Overloads for API compatibility -->
<#if isRootType>public:<#else>private:</#if>
    <#-- Tested in Map_Serialization_Deserialization_CT.cpp: computeSerializedSize_simpleMap -->
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSize(const ara::core::Map<${keyFullType}, ${valueFullType}>* objectp)<#if isRootType> override</#if>
    {
        uint8_t lengthFieldSize{0U};
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    <#-- Tested in Map_Serialization_Deserialization_CT.cpp: computeSerializedSize_simpleMap -->
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSizeTlv(const ara::core::Map<${keyFullType}, ${valueFullType}>* objectp, uint8_t& lengthFieldSizeOut)<#if isRootType> override</#if>
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

private:
    <#-- Tested in Map_Serialization_Deserialization_CT.cpp: serialize_simpleMap_OK -->
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Map<${keyFullType}, ${valueFullType}>* objectp, const bool hasTlvTag)
    {
        <#if isMapHandledByCpp>
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
        <#else>
        uint32_t total_written = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? 0U : settings_.sizeMapLengthField;
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length{0U};
        uint8_t lengthFieldSize{0U};

        // [SWS_CM_10265]  The individual elements of the associative map shall be serialized as a sequence of key-value pairs without any additional intermediate padding.
        for (auto it = objectp->begin(); it != objectp->end(); it++)
        {
            // serialize key
            length = ::com::serializer::computeSerializedSize(it->first, settings_, lengthFieldSize, hasTlvTag);
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            if ((total_written + length) > maxsize)
            {
                return false;
            }
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if (!::com::serializer::serialize(it->first, &targetbuffer[total_written], length, settings_, hasTlvTag))
            {
                return false;
            }
            total_written +=length;

            // serialize value
            <#if isValueHandledByCpp>
            <#-- Tested in Map_Serialization_Deserialization_CT.cpp: serializeDeserialize_stringMapxxx -->
            length = ::com::serializer::computeSerializedSize(it->second, settings_, lengthFieldSize, hasTlvTag);
            <#else>
            <#-- Tested in Map_Serialization_Deserialization_CT.cpp: serializeDeserialize_complexMapxxx -->
            length = computeSerializedSize(&it->second);
            </#if>
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            if ((total_written + length) > maxsize)
            {
                return false;
            }
            <#if isValueHandledByCpp>
            <#-- Tested in Map_Serialization_Deserialization_CT.cpp: serializeDeserialize_stringMapxxx -->
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if (!::com::serializer::serialize(it->second, &targetbuffer[total_written], length, settings_, hasTlvTag))
            <#else>
            <#-- Tested in Map_Serialization_Deserialization_CT.cpp: serializeDeserialize_complexMapxxx -->
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if (!(serialize(&targetbuffer[total_written], length, &it->second, hasTlvTag)))
            </#if>
            {
                return false;
            }
            total_written +=length;
        }

        if (settings_.isDynamicLengthFieldSize && hasTlvTag)
        {
            lengthFieldSize = ::com::serializer::computeSizeOfLengthField(total_written);
            // Check if there is enough space to prepend the length field
            if (lengthFieldSize + total_written > maxsize)
            {
                return false;
            }

            // Shift the serialized data to make space for the length field
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            std::memmove(targetbuffer + lengthFieldSize, targetbuffer, total_written);
            if (!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings_.byteOrder))
            {
                return false;
            }
        }
        else if (0U != settings_.sizeMapLengthField)
        {
            lengthFieldSize = settings_.sizeMapLengthField;
            // Subtract the length field size from total_written before writing
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            total_written -= lengthFieldSize;
            if(!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings_.byteOrder))
            {
                return false;
            }
        }

        return true;
        </#if>
    }

    <#-- Overloads for API compatibility -->
<#if isRootType>public:<#else>private:</#if>
    <#-- Tested in Map_Serialization_Deserialization_CT.cpp: serialize_simpleMap_OK -->
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Map<${keyFullType}, ${valueFullType}>* objectp)<#if isRootType> override</#if>
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    <#-- Tested in Map_Serialization_Deserialization_CT.cpp: serialize_simpleMap_OK -->
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Map<${keyFullType}, ${valueFullType}>* objectp)<#if isRootType> override</#if>
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
<#else>

private:
    <#-- Tested in Map_Serialization_Deserialization_CT.cpp: deserialize_simpleMap_OK -->
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Map<${keyFullType}, ${valueFullType}>* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
    {
        static_cast<void>(lengthFieldSize);
        <#if isMapHandledByCpp>
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes);
        <#else>
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subreadbytes{0U};
        uint32_t maplength{0U};

        if (settings_.sizeMapLengthField > length)
        {
            return false;
        }

        ::com::serializer::readLengthField(settings_.sizeMapLengthField, maplength, &receivebuffer, settings_.byteOrder);
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        length -= settings_.sizeMapLengthField;
        if (maplength > length)
        {
            return false;
        }

        uint32_t totalReadFromMap{0U};
        objectp->clear();

        while (totalReadFromMap < maplength)
        {
            ${keyFullType} tempKey;
            ${valueFullType} tempValue;

            <#-- Tested with ara::core::Map<string, string> in Map_Serialization_Deserialization_CT.cpp: serializeDeserialize_stringMapxxx -->
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if (!::com::serializer::deserialize(tempKey, &receivebuffer[totalReadFromMap], maplength - totalReadFromMap, settings_, subreadbytes))
            {
                return false;
            }
            totalReadFromMap += subreadbytes;
            
            <#if isValueHandledByCpp>
            <#-- Tested with ara::core::Map<string, string> in Map_Serialization_Deserialization_CT.cpp: serializeDeserialize_stringMapxxx -->
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if (!::com::serializer::deserialize(tempValue, &receivebuffer[totalReadFromMap], maplength - totalReadFromMap, settings_, subreadbytes))
            <#else>
            <#--- Tested with map<string, variant<uint8_t, uint32_t, StringVector>> in Map_Serialization_Deserialization_CT.cpp: serializeDeserialize_ComplexMapxxx --->
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if (!deserialize(&receivebuffer[totalReadFromMap], maplength - totalReadFromMap, &tempValue, subreadbytes))
            </#if>
            {
                return false;
            }
            totalReadFromMap += subreadbytes;
            static_cast<void>(objectp->emplace(std::move(tempKey), std::move(tempValue)));
        }
        readbytes = maplength + settings_.sizeMapLengthField;
        return true;
        </#if>
    }

    <#-- Overloads for API compatibility -->
<#if isRootType>public:<#else>private:</#if>
    <#-- Tested in Map_Serialization_Deserialization_CT.cpp: deserialize_simpleMap_OK -->
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Map<${keyFullType}, ${valueFullType}>* objectp, uint32_t& readbytes)<#if isRootType> override</#if>
    {
        return deserialize(receivebuffer, length, objectp, readbytes, 0U);
    }

    <#-- Tested in Map_Serialization_Deserialization_CT.cpp: deserialize_simpleMap_OK -->
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, ara::core::Map<${keyFullType}, ${valueFullType}>* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)<#if isRootType> override</#if>
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
</#if>
</#if>
</#macro>

<#-- Tested with ara::core::Variant<uint8_t, uint32_t, StringVector> (variant) -->
<#macro codegen_VARIANTfunction type isRootType componentName>
<#local templateList = []>
<#list type.templateArguments as templateArgument>
    <#local variantType = getType(templateArgument.templateType)>
    <#local variantFullType><@fulltype variantType /></#local>
    <#local templateList=templateList + [ variantFullType ] >
</#list>
<#local mergedTemplate=templateList?join(", ")>
<#if !(GEN_VARIANT_Serializer_list?contains(";ara::core::Variant<${mergedTemplate}>;"))>
<#assign GEN_VARIANT_Serializer_list=GEN_VARIANT_Serializer_list + ";ara::core::Variant<${mergedTemplate}>;">
<#if direction == "serialize">
private:
    <#-- Tested in Variant_Serialization_Deserialization_CT.cpp: ComputeSerializedSize1 -->
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const ara::core::Variant<${mergedTemplate}>* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        uint32_t length{${getComponentSizeUnionTypeField(componentName)}};
        // +1 because we need to satisfy SWS_CM_10098
        size_t actualType{objectp->index() + 1U};

    <#local templateIndex = 1>
    <#list type.templateArguments as templateArgument>
        if (actualType == ${templateIndex}U)
        {
    <#local actualTemplateType = getType(templateArgument.templateType)>
    <#local isTemplateHandledByCpp = canTypeBeHandledByCpp(actualTemplateType)>
    <#local templateFullType><@fulltype actualTemplateType/></#local>
    <#if isTemplateHandledByCpp>
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            length += ::com::serializer::computeSerializedSize(ara::core::get<${templateFullType}>(*objectp), settings_, lengthFieldSize, hasTlvTag);
            // For Varaiant types without TLV tag and lengthFieldSize is 0, i.e., Variant that holds an alternative of
            // primitive type, the length field must be present in the serialized byte stream and thus length must be
            // incremented by sizeUnionLengthField.
            if (lengthFieldSize == 0U)
            {
                lengthFieldSize = settings_.sizeUnionLengthField;
            }

            if (settings_.isDynamicLengthFieldSize && hasTlvTag)
            {
                lengthFieldSize = ::com::serializer::computeSizeOfLengthField(length);
            }
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            length += lengthFieldSize;
    <#else>
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            length += computeSerializedSize(&ara::core::get<${templateFullType}>(*objectp), lengthFieldSize, hasTlvTag);
            if (settings_.isDynamicLengthFieldSize && hasTlvTag)
            {
                lengthFieldSize = ::com::serializer::computeSizeOfLengthField(length);
            }
            else
            {
                lengthFieldSize = settings_.sizeUnionLengthField;
            }
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            length += lengthFieldSize;
    </#if>
        }
    <#local templateIndex += 1>
    </#list>
        return length;
    }

    <#-- Overloads for API compatibility -->
<#if isRootType>public:<#else>private:</#if>
    <#-- Tested in Variant_Serialization_Deserialization_CT.cpp ComputeSerialiedSize1 -->
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSize(const ara::core::Variant<${mergedTemplate}>* objectp)<#if isRootType> override</#if>
    {
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    <#-- Tested in Variant_Serialization_Deserialization_CT.cpp ComputeSerialiedSize1 -->
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    uint32_t computeSerializedSizeTlv(const ara::core::Variant<${mergedTemplate}>* objectp, uint8_t& lengthFieldSizeOut)<#if isRootType> override</#if>
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

private:
    <#-- Tested in Variant_Serialization_Deserialization_CT.cpp: SerializeBufferOk1 -->
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Variant<${mergedTemplate}>* objectp, const bool hasTlvTag)
    {
        // +1 because we need to satisfy SWS_CM_10098
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        uint32_t actualType = static_cast<uint32_t>(objectp->index()) + 1U;
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is prefered here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        uint8_t lengthFieldSize{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
        uint32_t serializedSize = computeSerializedSize(objectp, lengthFieldSize, hasTlvTag);
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation cannot overflow uint32_t.
        const uint32_t sizeOfVariantHeader = lengthFieldSize + ${getComponentSizeUnionTypeField(componentName)};
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        const uint32_t lengthFieldValue = serializedSize - (!hasTlvTag ? sizeOfVariantHeader : lengthFieldSize);

        if (serializedSize > maxsize)
        {
            return false;
        }

    <#local templateIndex = 1>
    <#list type.templateArguments as templateArgument>
        if (actualType == ${templateIndex}U)
        {
    <#local actualTemplateType = getType(templateArgument.templateType)>
    <#local isTemplateHandledByCpp = canTypeBeHandledByCpp(actualTemplateType)>
    <#local templateFullType><@fulltype actualTemplateType/></#local>
            auto actualTypePtr = &ara::core::get<${templateFullType}>(*objectp);
    <#if isTemplateHandledByCpp>
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            // coverity[cert_exp34_c_violation] nullptr access is prevented by checking the value of actualType before reads the value of the variant given the type.
            if (!::com::serializer::serialize(*actualTypePtr, &targetbuffer[sizeOfVariantHeader], serializedSize - sizeOfVariantHeader, settings_, hasTlvTag))
    <#else>
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            // coverity[cert_exp34_c_violation] nullptr access is prevented by checking the value of actualType before reads the value of the variant given the type.
            if (!serialize(&targetbuffer[sizeOfVariantHeader], serializedSize - sizeOfVariantHeader, actualTypePtr, hasTlvTag))
    </#if>
            {
                return false;
            }
        }
    <#local templateIndex += 1>
    </#list>

        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (!::com::serializer::writeLengthField(lengthFieldSize, lengthFieldValue, &targetbuffer, settings_.byteOrder))
        {
            return false;
        }
        if (!::com::serializer::writeLengthField(${getComponentSizeUnionTypeField(componentName)}, actualType, &targetbuffer, settings_.byteOrder))
        {
            return false;
        }

        return true;
    }

    <#-- Overloads for API compatibility -->
<#if isRootType>public:<#else>private:</#if>
    <#-- Tested in Variant_Serialization_Deserialization_CT.cpp: SerializeBufferOk1 -->
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Variant<${mergedTemplate}>* objectp)<#if isRootType> override</#if>
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    <#-- Tested in Variant_Serialization_Deserialization_CT.cpp: SerializeBufferOk1 -->
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Variant<${mergedTemplate}>* objectp)<#if isRootType> override</#if>
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }

<#else>
private:
    <#-- Tested in Variant_Serialization_Deserialization_CT.cpp: DeserializeBufferOk1 -->
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Variant<${mergedTemplate}>* objectp, uint32_t &readbytes, uint8_t lengthFieldSize, const bool hasTlvTag)
    {
        uint32_t actualType{0U};
        uint32_t variantLength{0U};

        if (0U == lengthFieldSize)
        {
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            lengthFieldSize = settings_.sizeUnionLengthField;
        }

        // coverity[autosar_cpp14_a4_7_1_violation] This calculation cannot overflow uint32_t.
        uint32_t sizeOfVariantHeader = lengthFieldSize + ${getComponentSizeUnionTypeField(componentName)};
        if (sizeOfVariantHeader > length)
        {
            return false;
        }

        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        length -= sizeOfVariantHeader;

        ::com::serializer::readLengthField(lengthFieldSize, variantLength, &receivebuffer, settings_.byteOrder);
        if (hasTlvTag)
        {
            // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max or under the min of uint32_t.
            variantLength -= ${getComponentSizeUnionTypeField(componentName)};
        }

        if (variantLength > length)
        {
            return false;
        }

        ::com::serializer::readLengthField(${getComponentSizeUnionTypeField(componentName)}, actualType, &receivebuffer, settings_.byteOrder);
        if (actualType == 0U)
        {
            return false;
        }

        // Check if actualType is in template range
        if (actualType > ${type.templateArguments?size}U)
        {
            return false;
        }

    <#local templateIndex=1>
    <#list type.templateArguments as templateArgument>
        if (actualType == ${templateIndex}U)
        {
    <#local actualTemplateType = getType(templateArgument.templateType)>
    <#local isTemplateHandledByCpp = canTypeBeHandledByCpp(actualTemplateType)>
    <#local templateFullType><@fulltype actualTemplateType/></#local>
            ${templateFullType} tmp;
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
            uint32_t altTypeReadBytes{0U};
    <#if isTemplateHandledByCpp>
            if (!::com::serializer::deserialize(tmp, receivebuffer, variantLength, settings_, altTypeReadBytes))
    <#else>
            if (!deserialize(receivebuffer, variantLength, &tmp, altTypeReadBytes))
    </#if>
            {
                return false;
            }
            *objectp = std::move(tmp);
        }
    <#local templateIndex += 1>
    </#list>

        readbytes = sizeOfVariantHeader + variantLength;
        return true;
    }

    <#-- Overloads for API compatibility -->
<#if isRootType>public:<#else>private:</#if>
    <#--- Tested in Variant_Serialization_Deserialization_CT.cpp DeserializeBufferOk1 --->
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Variant<${mergedTemplate}>* objectp, uint32_t& readbytes)<#if isRootType> override</#if>
    {
        return deserialize(receivebuffer, length, objectp, readbytes, settings_.sizeUnionLengthField, false);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, ara::core::Variant<${mergedTemplate}>* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)<#if isRootType> override</#if>
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize, true);
    }
</#if>
</#if>
</#macro>

<#--
/****************************************************************************/
/** IMPORTANT: THIS SECTION IS NOT GENERATED AS BITFIELDS ARE NOT SUPPORTED.*/
/****************************************************************************/
-->
<#-- <#macro codegen_BITFIELDfunction BITFIELD_name><#if DEBUG!="ONLY">
// BITFIELD of type ${BITFIELD_name} <#if SHORTNAME != "">and Shortname ${SHORTNAME}</#if>
<#if TRANSFORMATIONDIRECTION=="serializer">
    <#if !(GEN_VALUE_Serializer_list?contains(";${BITFIELD_name};"))>
    <#assign GEN_VALUE_Serializer_list=GEN_VALUE_Serializer_list + ";${BITFIELD_name};">

    uint32_t computeSerializedSize(const ${BITFIELD_name}*){
        return static_cast<uint32_t>(sizeof(${BITFIELD_name}));
    }

    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ${BITFIELD_name}* objectp){
        const uint32_t typeSize{static_cast<uint32_t>(sizeof(${BITFIELD_name}))};

        if(typeSize > maxsize)
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed"/>
            return false;
        }

        if(::com::serializer::judgeByteOrder(${byteOrder}))
        {
            if (typeSize == 1U)
            {
                static_cast<void>(memcpy(targetbuffer, objectp, typeSize));
            }
            else if (typeSize == 2U)
            {
                // RULECHECKER_comment(1, 1, check_reinterpret_cast, "Reinterpret cast is needed and used for serialization of the objects.", true)
                uint16_t convert_object{::com::serializer::swap16(*(reinterpret_cast<const uint16_t*>(objectp)))};
                static_cast<void>(memcpy(targetbuffer, &convert_object, typeSize));
            }
            else if (typeSize <= 4U)
            {
                // RULECHECKER_comment(1, 1, check_reinterpret_cast, "Reinterpret cast is needed and used for serialization of the objects.", true)                
                uint32_t convert_object{::com::serializer::swap32(*(reinterpret_cast<const uint32_t*>(objectp)))};
                static_cast<void>(memcpy(targetbuffer, &convert_object, typeSize));
            }
            else if (typeSize <= 8U)
            {
                uint64_t convert_object{::com::serializer::swap64(*(reinterpret_cast<const uint64_t*>(objectp)))};
                static_cast<void>(memcpy(targetbuffer, &convert_object, typeSize));
            }
            else
            {
                // Bitfields with more than 64 fields are not supported.
                return false;
            }
        }
        else
        {
            if (typeSize <= 8U)
            {
                static_cast<void>(memcpy(targetbuffer, objectp, typeSize));
            }
            else
            {
                // Bitfields with more than 64 fields are not supported.
                return false;
            }
        }

        // TODO if this gets uncommented then please check for SCAs that might occur
        
        //targetbuffer += typeSize;
        //total_written += typeSize;

        //only for debugging std::cout<< "SERIALIZE"<<"${BITFIELD_name}"<< std::endl;
        return true;
    }
    </#if>

<#elseif TRANSFORMATIONDIRECTION=="deserializer">
    <#if !(GEN_VALUE_Deserializer_list?contains(";${BITFIELD_name};"))>
    <#assign GEN_VALUE_Deserializer_list=GEN_VALUE_Deserializer_list + ";${BITFIELD_name};">
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ${BITFIELD_name}* objectp, uint32_t &readbytes){
        const uint32_t typeSize{static_cast<uint32_t>(sizeof(${BITFIELD_name}))};
        
        if(length < typeSize)
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed"/>
            return false;
        }

        if(::com::serializer::judgeByteOrder(${byteOrder}))
        {
            if (typeSize == 1U)
            {
                static_cast<void>(memcpy(objectp, receivebuffer, typeSize));
            }
            else if (typeSize == 2U)
            {
                uint16_t data{0U};
                static_cast<void>(memcpy(&data, receivebuffer, typeSize));
                data = ::com::serializer::swap16(data);
                static_cast<void>(memcpy(objectp, &data, typeSize);
            }
            else if (typeSize <= 4U)
            {
                uint32_t data{0U};
                static_cast<void>(memcpy(&data, receivebuffer, typeSize));
                data = ::com::serializer::swap32(data);
                static_cast<void>(memcpy(objectp, &data, typeSize));
            }
            else if (typeSize <= 8U)
            {
                uint64_t data{0U};
                static_cast<void>(memcpy(&data, receivebuffer, typeSize));
                data = ::com::serializer::swap64(data);
                static_cast<void>(memcpy(objectp, &data, typeSize));
            }
            else
            {
                // Bitfields with more than 64 fields are not supported.
                return false;
            }
        }
        else
        {
            if(typeSize <= 8U)
            {
                static_cast<void>(memcpy(objectp, receivebuffer, typeSize));
            }
            else
            {
                // Bitfields with more than 64 fields are not supported.
                return false;
            }
        }

        //only for debugging std::cout << "DESERIALIZE " << "${BITFIELD_name}" << std::endl;
        readbytes = typeSize;
        return true;
    }
    </#if>
 </#if>
</#if>
</#macro> -->
