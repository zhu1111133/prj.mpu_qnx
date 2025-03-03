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
#include <set>

<#list namespaceList as namespace>
namespace ${namespace.symbol?lower_case} {
</#list> 
namespace ${name?lower_case}_SD {

<#--------------------------SERIALIZER CONFIGURAION ---------------------------------------------------->

<#if events?has_content>
    <#list events as event>
        <@generateSerializerGlobalVariables/>
        <#break>
    </#list>
<#elseif methods?has_content>
    <#assign isBreak = false>
    <#list methods as method>
        <#if method.arguments?has_content>
            <#list method.arguments as methodArg>
                <@generateSerializerGlobalVariables/>
                <#assign isBreak = true>
                <#break>
            </#list>
        </#if>
        <#if isBreak == true>
            <#break>
        </#if>
    </#list>
<#elseif fields?has_content>
    <#list fields as field>
        <@generateSerializerGlobalVariables/>
        <#break>
    </#list>
</#if>

<#--------------------------SERIALIZER CONFIGURAION ---------------------------------------------------->

<#if events?has_content>
    <#list events as event>
        <@GenerateSerializers event.shortName event.type />
    </#list>
</#if>

<#if methods?has_content>
    <#list methods as method>
        <#assign hasOutput = false>
        <#if method.arguments?has_content>
            <#list method.arguments as methodArg>
                <#assign classSufix = "${method.shortName}_${methodArg.shortName}">
                <@GenerateSerializers classSufix methodArg.type />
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
        <@GenerateSerializers field.shortName field.type />
    </#list>
</#if>

} // namespace ${name?lower_case}_SD
<#list revnamespaceList as namespace>
} // namespace ${namespace.symbol?lower_case}
</#list> 

#endif // ${namespaces}${name?upper_case}_SERIALIZER_HPP_INCLUDED

<#macro GenerateSerializers ClassSuffix rootType>
class Serializer_${ClassSuffix} : public ::com::serializer::ISerializer<<@fulltype rootType/>>
{
<#assign direction = "serialize"/>
<#assign GEN_VECTOR_Serializer_list="">
<#assign GEN_MAP_Serializer_list="">
<#assign GEN_VARIANT_Serializer_list="">
<#assign GEN_STRUCTURE_Serializer_list="">
<#assign GEN_ARRAY_Serializer_list="">
<@AnalizeDatatype rootType true />
};

class Deserializer_${ClassSuffix} : public ::com::serializer::IDeserializer<<@fulltype rootType/>>
{
<#assign direction = "deserialize"/>
<#assign GEN_VECTOR_Serializer_list="">
<#assign GEN_MAP_Serializer_list="">
<#assign GEN_VARIANT_Serializer_list="">
<#assign GEN_STRUCTURE_Serializer_list="">
<#assign GEN_ARRAY_Serializer_list="">
<@AnalizeDatatype rootType true />
};

</#macro>

<#macro GenerateMethodOutputSerializers method>
class Serializer_Output_${method.shortName} : public ::com::serializer::ISerializer<Output${method.shortName}> 
{
<#local argnumber=0>
<#list method.arguments as argument>
    <#if argument.direction == "OUT" || argument.direction == "INOUT">
    Serializer_${method.shortName}_${argument.shortName} arg${argnumber}s {};
    <#local argnumber=argnumber+1>
    </#if>
</#list>
public:
    <#--- Tested in Array_Serialization_Deserialization_CT.cpp: ComputeMethodSerializedSize0 - 4 --->
    // clang-format off
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to reference gives compiler error Forming reference to void because for methods that have no return we use serializer with void sampleType, refactor in #72627
    uint32_t computeSerializedSize(const Output${method.shortName}* objectp) override {
    // clang-format on      
        uint32_t size{0U};
        <#local argnumber=0>
        <#list method.arguments as argument>
        <#if argument.direction == "OUT" || argument.direction == "INOUT">
        size += arg${argnumber}s.computeSerializedSize(&(objectp->${argument.shortName}));
        <#local argnumber=argnumber+1>
        </#if>
        </#list>
        return size;
    }

    <#--- Tested in Array_Serialization_Deserialization_CT.cpp: SerializeMethodFailSmallBuffer & SerializeMethodOK0 - 4 --->
    // clang-format off
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to reference gives compiler error Forming reference to void because for methods that have no return we use serializer with void sampleType, refactor in #72627
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const Output${method.shortName}* objectp) override {
    // clang-format on
        // clang-format off
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        // clang-format on
        uint32_t total_written{0U};
        <#local argnumber=0>
        <#list method.arguments as argument>
        <#if argument.direction == "OUT" || argument.direction == "INOUT">
        length = arg${argnumber}s.computeSerializedSize(&(objectp->${argument.shortName}));
        total_written += length;
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t. 
        if(total_written > maxsize)
        // clang-format on
        {
            return false;
        }
        if (!(arg${argnumber}s.serialize(targetbuffer, length, &(objectp->${argument.shortName}))))
        {
            return false;
        }
        
        // rational for the coverity comment below (cpp14_m5_0_15_violation): the potential fix for 
        // the pointer arithmetic would have been consisted of using, as an alternative, the STL arrays
        // or vectors with their iterators methods. But, as they are not currently used, there is no
        // possible workaround for the classic C-style arrays.
        
        // clang-format off
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        // coverity[autosar_cpp14_m5_0_15_violation] There is no workaround using iterators for the C-style arrays.
        targetbuffer += length;
        // clang-format on
        <#local argnumber=argnumber+1>
        </#if>
        </#list>
        return true;
    }
};

class Deserializer_Output_${method.shortName} : public ::com::serializer::IDeserializer<Output${method.shortName}>
{
<#local argnumber=0>
<#list method.arguments as argument>
    <#if argument.direction == "OUT" || argument.direction == "INOUT">
    Deserializer_${method.shortName}_${argument.shortName} arg${argnumber}d {};
    <#local argnumber=argnumber+1>
    </#if>
</#list>
public:
    <#--- Tested in Array_Serialization_Deserialization_CT.cpp: DeserializationMethodReceiveBufferTooSmall0 - 4 & DeserializationMethodArrayOk0 - 4 --->
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to reference gives compiler error Forming reference to void because for methods that have no return we use serializer with void sampleType, refactor in #72627
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, Output${method.shortName}* objectp, uint32_t& readbytes) override {
    // clang-format on
        uint32_t readlength{0U};
        // clang-format off
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subreadbytes{0U};
        // clang-format on
        <#local argnumber=0>
        <#list method.arguments as argument>
        <#if argument.direction == "OUT" || argument.direction == "INOUT">
        // clang-format off
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.            
        if(!arg${argnumber}d.deserialize(receivebuffer + readlength, length - readlength, &(objectp->${argument.shortName}), subreadbytes))
        // clang-format on
        {
            return false;
        }
        readlength += subreadbytes;
        <#local argnumber=argnumber+1>
        </#if>
        </#list>
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation] If deserialization happens successfully, this code block will be reached.
        // coverity[autosar_cpp14_m0_1_2_violation] If deserialization happens successfully, this code block will be reached.
        readbytes = readlength;
        // clang-format on
        return true;
    }
};

</#macro>

<#macro AnalizeDatatype type isRootType>
<#local actualType = getType(type)>
<#switch actualType.category>
    <#case "VALUE"><@ProcessVALUE actualType isRootType/><#break>
    <#case "ARRAY"><@ProcessARRAY actualType isRootType/><#break>
    <#case "VECTOR"><@ProcessVECTOR actualType isRootType/><#break>
    <#case "STRUCTURE">
        <#local tlvEnabled = isTlvEnabled(actualType.shortName)>
        <#if !tlvEnabled>
            <@ProcessSTRUCTURE actualType isRootType/><#break>
        <#else>
            <@ProcessSTRUCTURE_TLV actualType isRootType/><#break>
        </#if>
    <#case "STRING"><@ProcessSTRING actualType isRootType/><#break>
    <#case "ASSOCIATIVE_MAP"><@ProcessMAP actualType isRootType/><#break>
    <#case "VARIANT"><@ProcessVARIANT actualType isRootType/><#break>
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

<#macro ProcessARRAY type isRootType>
    <#if canTypeBeHandledByCpp(type) == false || isRootType == true>
        <@AnalizeDatatype type.templateArguments[0].templateType false/>
        <@codegen_ARRAYfunction type isRootType />
    </#if>
</#macro>

<#macro ProcessVECTOR type isRootType>
    <#if canTypeBeHandledByCpp(type) == false || isRootType == true>
        <@AnalizeDatatype type.templateArguments[0].templateType false/>
        <@codegen_VECTORfunction type isRootType />
    </#if>
</#macro>

<#macro ProcessMAP type isRootType>
    <#if canTypeBeHandledByCpp(type) == false || isRootType == true>
        <@AnalizeDatatype type.templateArguments[0].templateType false/>
        <@AnalizeDatatype type.templateArguments[1].templateType false/>
        <@codegen_MAPfunction type isRootType />
    </#if>
</#macro>

<#macro ProcessVARIANT type isRootType>
    <#list type.templateArguments as templateArgument>
        <@AnalizeDatatype templateArgument.templateType false/>
    </#list>
    <@codegen_VARIANTfunction type isRootType />
</#macro>

<#macro ProcessSTRUCTURE type isRootType>
    <#list type.subElements as subElement>
        <@AnalizeDatatype subElement false/>
    </#list>
    <@codegen_STRUCTUREfunction type isRootType />
</#macro>

<#macro ProcessSTRUCTURE_TLV type isRootType>
    <#list type.subElements as subElement>
        <@AnalizeDatatype subElement false/>
    </#list>
    <@codegen_STRUCTURE_TLVfunction type isRootType/>
</#macro>

<#--  Can be tested with rootType string (value, string or enum) -->
<#macro codegen_HandledByCpp type>
<#if direction == "serialize">
public:
    <#--- Tested in String_Serialization_Deserialization_CT.cpp: ComputeSerializedSize1--->
    // clang-format off
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to reference gives compiler error Forming reference to void because for methods that have no return we use serializer with void sampleType, refactor in #72627
    uint32_t computeSerializedSize(const ${type}* objectp) override {
    // clang-format on
        return ::com::serializer::computeSerializedSize(*objectp, settings);
    }

    <#--- Tested in String_Serialization_Deserialization_CT.cpp: SerializeOKStringLengthField1 --->
    // clang-format off
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to reference gives compiler error Forming reference to void because for methods that have no return we use serializer with void sampleType, refactor in #72627
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ${type}* objectp) override {
    // clang-format on
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings);
        // clang-format on
    }
<#else>
public:
    <#--- Tested in String_Serialization_Deserialization_CT.cpp: DeserializationStringOk1--->
    // clang-format off
    /* RULECHECKER_comment(1, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ${type}* objectp, uint32_t& readbytes) override {
    // clang-format on
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings, readbytes);
    }
</#if>
</#macro>

<#--  Can be tested with rootType ara::core::Array<uint8_t, 10> (array) -->
<#macro codegen_ARRAYfunction type isRootType>
<#local templateType=getType(type.templateArguments[0].templateType)>
<#local fullTemplateType><@fulltype templateType/></#local>
<#local arraySize=type.arraySize.mixedText>
<#if !(GEN_VARIANT_Serializer_list?contains(";ara::core::Array<${fullTemplateType}, ${arraySize}U>;"))>
<#assign GEN_VARIANT_Serializer_list=GEN_VARIANT_Serializer_list + ";ara::core::Array<${fullTemplateType}, ${arraySize}U>;">
<#local isArrayHandledByCpp = canTypeBeHandledByCpp(type)>
<#local isTemplateHandledByCpp = canTypeBeHandledByCpp(templateType)>
<#if direction == "serialize">
<#if isRootType == true>public:<#else>private:</#if>
    <#--- Tested in Array_Serialization_Deserialization_CT.cpp: ComputeSerializedSizeFast0 --->
    // clang-format off
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to reference gives compiler error Forming reference to void because for methods that have no return we use serializer with void sampleType, refactor in #72627
    <#if isRootType == false>static </#if>uint32_t computeSerializedSize(const ara::core::Array<${fullTemplateType}, ${arraySize}U>* objectp) <#if isRootType == true>override</#if> {
    // clang-format on
        <#if isArrayHandledByCpp == true>
        return ::com::serializer::computeSerializedSize(*objectp, settings);
        <#else>
        <#--  Tested in Array_Serialization_Deserialization_CT.cpp: ComputeSerializedSize_ArrayOfStructs0 - 4 -->
        uint32_t length{settings.sizeArrayLengthField};
        for(uint32_t i = 0U; i < ${arraySize}U; i++){
            <#if isTemplateHandledByCpp == true>
            // clang-format off
            // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t. 
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            length += ::com::serializer::computeSerializedSize((objectp->data())[i], settings);
            // clang-format on
            <#else>
            // clang-format off
            /* RULECHECKER_comment(3, 1, check_pointer_arithmetic_with_non_final, "the array is not null and the size is not out of bounds, since it keeps the number of the elements of the array. the warning would have been completely eliminated if STL vectors or arrays were used for the underlying object representation.", true); */
            // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            length += computeSerializedSize(&((objectp->data())[i]));
            // clang-format on
            </#if>
        }
        return length;
        </#if>
    }

    <#--- Tested in Array_Serialization_Deserialization_CT.cpp: SerializeOKFast0  --->
    // clang-format off
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to reference gives compiler error Forming reference to void because for methods that have no return we use serializer with void sampleType, refactor in #72627
    <#if isRootType == false>static </#if>bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Array<${fullTemplateType}, ${arraySize}U>* objectp) <#if isRootType == true>override </#if>{
    // clang-format on
        <#if isArrayHandledByCpp == true>
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings);
        // clang-format on
        <#else>
        <#--  Tested in Array_Serialization_Deserialization_CT.cpp: SerializeArrayOfStructsFailSmallBuffer & SerializeArrayOfStructsOK0 - 4-->
        uint32_t total_written{settings.sizeArrayLengthField};
        // clang-format off
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length{0U};
        // clang-format on
        for(uint32_t i = 0U; i < ${arraySize}U; i++){
            <#if isTemplateHandledByCpp == true>
            // clang-format off
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            length = ::com::serializer::computeSerializedSize((objectp->data())[i], settings);
            // clang-format on
            <#else>
            // clang-format off
            /* RULECHECKER_comment(2, 1, check_pointer_arithmetic_with_non_final, "the array is not null and the size is not out of bounds, since it keeps the number of the elements of the array. the warning would have been completely eliminated if STL vectors or arrays were used for the underlying object representation.", true); */
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            length = computeSerializedSize(&((objectp->data())[i]));
            // clang-format on
            </#if>
            // clang-format off
            // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
            if(total_written + length > maxsize)
            // clang-format on
            {
                return false;
            }
            <#if isTemplateHandledByCpp == true>
            // clang-format off
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if(!::com::serializer::serialize((objectp->data())[i], &targetbuffer[total_written], length, settings))
            // clang-format on
            <#else>
            // clang-format off
            /* RULECHECKER_comment(2, 1, check_pointer_arithmetic_with_non_final, "the array is not null and the size is not out of bounds, since it keeps the number of the elements of the array. the warning would have been completely eliminated if STL vectors or arrays were used for the underlying object representation.", true); */
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if(!serialize(&targetbuffer[total_written], length, &((objectp->data())[i])))
            // clang-format on
            </#if>
            {
                return false;
            }
            // clang-format off
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
            total_written += length;
            // clang-format on
        }
        if(settings.sizeArrayLengthField != 0U)
        {
            // substract length field's size from total_written before writing
            // clang-format off
            // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is beyond the min of size_t.
            total_written -= settings.sizeArrayLengthField;
            // clang-format on
            if(!::com::serializer::writeLengthField(settings.sizeArrayLengthField, total_written, &targetbuffer, settings.byteOrder))
            {
                return false;
            }
        }
        return true;
        </#if>
    }
<#else>
<#if isRootType == true>public:<#else>private:</#if>
    <#--- Tested in Array_Serialization_Deserialization_CT.cpp: DeserializationArrayOkFast0 --->
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the numeber of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to reference gives compiler error Forming reference to void because for methods that have no return we use serializer with void sampleType, refactor in #72627
    <#if isRootType == false>static </#if>bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Array<${fullTemplateType}, ${arraySize}>* objectp, uint32_t& readbytes) <#if isRootType == true>override </#if>{
    // clang-format on
        <#if isArrayHandledByCpp == true>
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings, readbytes);
        <#else>
        uint32_t readlength{0U};
        // clang-format off
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subreadbytes{0U};
        // clang-format on
        uint32_t lengthField{0U};
        <#if sizeArrayLengthField != "0U">
        if(settings.sizeArrayLengthField > length)
        {
            return false;
        }
        </#if>
        if(settings.sizeArrayLengthField != 0U)
        {
            ::com::serializer::readLengthField(settings.sizeArrayLengthField, lengthField, &receivebuffer, settings.byteOrder);
            // clang-format off
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
            length -= settings.sizeArrayLengthField;
            // clang-format on
        }
        for(uint32_t i = 0U; i < ${arraySize}U; i++)
        {
            <#if isTemplateHandledByCpp == true>
            // clang-format off
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if(!::com::serializer::deserialize((objectp->data())[i], &receivebuffer[readlength], length - readlength, settings, subreadbytes))
            // clang-format on
            <#else>
            // clang-format off
            /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
            /* RULECHECKER_comment(2, 1, check_pointer_arithmetic_with_non_final, "the array is not null and the size is not out of bounds, since it keeps the number of the elements of the array. the warning would have been completely eliminated if STL vectors or arrays were used for the underlying object representation.", true); */
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if(!deserialize(&receivebuffer[readlength], length - readlength, &((objectp->data())[i]), subreadbytes))
            // clang-format on
            </#if>
            {
                return false;
            }
            readlength += subreadbytes;
        }

        if((settings.sizeArrayLengthField != 0U) && (lengthField != readlength))
        {
            return false;
        }
        readbytes = readlength + settings.sizeArrayLengthField;
        return true;
        </#if>
    }
</#if>
</#if>
</#macro>

<#--  Can be tested with rootType ara::core::Vector<uint8_t> (vector) -->
<#macro codegen_VECTORfunction type isRootType>
<#local templateType=getType(type.templateArguments[0].templateType)>
<#local fullTemplateType><@fulltype templateType/></#local>
<#if !(GEN_VECTOR_Serializer_list?contains(";ara::core::Vector<${fullTemplateType}>;"))>
<#assign GEN_VECTOR_Serializer_list=GEN_VECTOR_Serializer_list + ";ara::core::Vector<${fullTemplateType}>;">
<#local isVectorHandledByCpp = canTypeBeHandledByCpp(type)>
<#local isTemplateHandledByCpp = canTypeBeHandledByCpp(templateType)>
<#if direction == "serialize">
<#if isRootType == true>public:<#else>private:</#if>
    <#--- Tested in Vector_Serialization_Deserialization_CT.cpp: computeSerializedSize_u8Vector  --->
    // clang-format off
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to reference gives compiler error Forming reference to void because for methods that have no return we use serializer with void sampleType, refactor in #72627
    <#if isRootType == false>static </#if>uint32_t computeSerializedSize(const ara::core::Vector<${fullTemplateType}>* objectp) <#if isRootType == true>override</#if> {
    // clang-format on
        <#if isVectorHandledByCpp == true>
        return ::com::serializer::computeSerializedSize(*objectp, settings);
        <#else>
        uint32_t length{settings.sizeVectorLengthField};
        for(uint32_t i = 0U; i < objectp->size(); i++){
            <#if isTemplateHandledByCpp == true>

            // rational for the rulechecker comment below (cpp14_m5_0_15_violation): the potential fix for 
            // the pointer arithmetic would have been consisted of using, as an alternative, the STL arrays
            // or vectors with their iterators methods. But, as they are not currently used, there is no
            // possible workaround for the classic C-style arrays.
            
            // clang-format off
            // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
            // coverity[autosar_cpp14_m5_0_15_violation] The pointer is arithmetic happens here in order to facilitate the usage of std::copy, which manages the source and the destination memory areas.
            length += ::com::serializer::computeSerializedSize((objectp->data())[i], settings);
            // clang-format on
            <#else>
            // clang-format off
            /* RULECHECKER_comment(3, 1, check_pointer_arithmetic_with_non_final, "the array is not null and the size is not out of bounds, since it keeps the number of the elements of the array. the warning would have been completely eliminated if STL vectors or arrays were used for the underlying object representation.", true); */
            // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t. 
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.            
            length += computeSerializedSize(&((objectp->data())[i]));
            // clang-format on
            </#if>
        }
        return length;
        </#if>
    }

    <#--- Tested in Vector_Serialization_Deserialization_CT.cpp: serialized_u8Vector_OK --->
    // clang-format off
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to reference gives compiler error Forming reference to void because for methods that have no return we use serializer with void sampleType, refactor in #72627
    <#if isRootType == false>static </#if>bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<${fullTemplateType}>* objectp) <#if isRootType == true>override </#if>{
    // clang-format on
        <#if isVectorHandledByCpp == true>
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings);
        // clang-format on
        <#else>
        uint32_t total_written{settings.sizeVectorLengthField};
        // clang-format off
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length{0U};
        // clang-format on
        for(uint32_t i = 0U; i < objectp->size(); i++){
            <#if isTemplateHandledByCpp == true>
            // clang-format off
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            length = ::com::serializer::computeSerializedSize((objectp->data())[i], settings);
            // clang-format on
            <#else>
            <#--- Tested in Vector_Serialization_Deserialization_CT.cpp: serialized_arrayStringVectorxxx --->
            // clang-format off
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            length = computeSerializedSize(&((objectp->data())[i]));
            // clang-format on
            </#if>
            // clang-format off
            // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
            if(total_written + length > maxsize)
            // clang-format on
            {
                return false;
            }
            <#if isTemplateHandledByCpp == true>
            // clang-format off
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if(!::com::serializer::serialize((objectp->data())[i], &targetbuffer[total_written], length, settings))
            // clang-format on
            <#else>
            <#--- Tested in Vector_Serialization_Deserialization_CT.cpp: serialized_arrayStringVectorxxx --->
            // clang-format off
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if(!serialize(&targetbuffer[total_written], length, &((objectp->data())[i])))
            // clang-format on
            </#if>
            {
                return false;
            }
            // clang-format off
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
            total_written += length;
            // clang-format on
        }
        // substract length field's size from total_written before writing
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is beyond the min of size_t.
        total_written -= settings.sizeVectorLengthField;
        // clang-format on
        if(!::com::serializer::writeLengthField(settings.sizeVectorLengthField, total_written, &targetbuffer, settings.byteOrder))
        {
            return false;
        }
        return true;
        </#if>
    }
<#else>
<#if isRootType == true>public:<#else>private:</#if>
    <#--- Tested in Vector_Serialization_Deserialization_CT.cpp: deserialize_u8VectorSize4_OK --->
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to reference gives compiler error Forming reference to void because for methods that have no return we use serializer with void sampleType, refactor in #72627
    <#if isRootType == false>static </#if>bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<${fullTemplateType}>* objectp, uint32_t& readbytes) <#if isRootType == true>override </#if>{
    // clang-format on
        <#if isVectorHandledByCpp == true>
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings, readbytes);
        <#else>
        // clang-format off
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subreadbytes{0U};
        // clang-format on
        // clang-format off
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t vectorlength{0U};
        // clang-format on
        if(settings.sizeVectorLengthField > length)
        {
            return false;
        }
        ::com::serializer::readLengthField(settings.sizeVectorLengthField, vectorlength, &receivebuffer, settings.byteOrder);
        // clang-format off
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        length -= settings.sizeVectorLengthField;
        // clang-format on
        if(vectorlength > length)
        {
            return false;
        }
        uint32_t totalReadFromVector{0U};
        objectp->clear();
        while(totalReadFromVector < vectorlength)
        {
            ${fullTemplateType} tempObj;
            <#if isTemplateHandledByCpp == true>
            // clang-format off
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if(!::com::serializer::deserialize(tempObj, &receivebuffer[totalReadFromVector], vectorlength - totalReadFromVector, settings, subreadbytes))
            // clang-format on
            <#else>
            <#--- Tested in Vector_Serialization_Deserialization_CT.cpp: deserialize_arrayStringVectorxxx --->
            // clang-format off
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if(!deserialize(&receivebuffer[totalReadFromVector], vectorlength - totalReadFromVector, &tempObj, subreadbytes))
            // clang-format on
            </#if>
            {
                return false;
            }
            objectp->push_back(std::move(tempObj));
            totalReadFromVector += subreadbytes;
        }
        readbytes = vectorlength + settings.sizeVectorLengthField;
        return true;
        </#if>
    }
</#if>
</#if>
</#macro>

<#--  Can be tested with struct -->
<#macro codegen_STRUCTUREfunction type isRootType>
<#local structureType><@fulltype type/></#local>
<#if !(GEN_STRUCTURE_Serializer_list?contains(";${structureType};"))>
<#assign GEN_STRUCTURE_Serializer_list=GEN_STRUCTURE_Serializer_list + ";${structureType};">
<#if direction == "serialize">
<#if isRootType>public:<#else>private:</#if>
    <#--- Tested in Struct_Serialization_Deserialization_CT.cpp: ComputeSerializedSizexxx --->
    // clang-format off
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to reference gives compiler error Forming reference to void because for mthods that have no return we use serializer with void sampleType, refactor in #72627
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    <#if !isRootType>static </#if>uint32_t computeSerializedSize(const ${structureType}* objectp, uint32_t& lengthFieldSize<#if !isRootType>, const bool hasTlvTag = false</#if>)
    // clang-format on
    {
        uint32_t length{0U};
        <#list type.subElements as subelement>
        <#if canTypeBeHandledByCpp(subelement) == true>
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
        length += ::com::serializer::computeSerializedSize(objectp->${subelement.shortName}, settings); //${subelement.typeReference.typeReference.category}
        // clang-format on
        <#else>
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        length += computeSerializedSize(&(objectp->${subelement.shortName})); //${subelement.typeReference.typeReference.category}
        // clang-format on
        </#if>
        </#list>
        <#if type.subElements?size == 0>
        static_cast<void>(objectp);
        </#if>
        <#if isRootType>
        // clang-format off
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
        lengthFieldSize = settings.sizeStructLengthField;
        // clang-format on
        <#else>
        // clang-format off
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
        lengthFieldSize = (settings.isDynamicLengthFieldSize && hasTlvTag) ? ::com::serializer::computeSizeOfLengthField(length) : settings.sizeStructLengthField;
        // clang-format on
        </#if>
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
        length += lengthFieldSize;
        // clang-format on
        return length;
    }

    // clang-format off
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used for testing. 
    <#if !isRootType>static </#if>uint32_t computeSerializedSize(const ${structureType}* objectp<#if !isRootType>, const bool hasTlvTag = false</#if>)<#if isRootType> override</#if>
    // clang-format on
    {
        // clang-format off
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is prefered here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        uint32_t lengthFieldSize{0U};
        // clang-format on

        // Call the overloaded function providing the local lengthFieldSize
        return computeSerializedSize(objectp, lengthFieldSize<#if !isRootType>, hasTlvTag</#if>);
    }

    <#--- Tested in Struct_Serialization_Deserialization_CT.cpp: SerializeTargetBufferxxx --->
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to reference gives compiler error Forming reference to void because for methods that have no return we use serializer with void sampleType, refactor in #72627
    <#if !isRootType>static </#if>bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ${structureType}* objectp<#if !isRootType>, const bool hasTlvTag = false</#if>)<#if isRootType> override</#if>
    // clang-format on
    {
        // clang-format off
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length{0U};
        // clang-format on
        uint32_t total_written{0U};
        // clang-format off
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is prefered here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        uint32_t lengthFieldSize{0U};
        // clang-format on

        <#if isRootType>
        total_written = settings.sizeStructLengthField;
        <#else>
        // Ensure that the buffer has enough space for the struct size that we want to prepend at the end
        total_written = (settings.isDynamicLengthFieldSize && hasTlvTag) ? 0U : settings.sizeStructLengthField;
        </#if>
        <#if type.subElements?size == 0>
        static_cast<void>(objectp);
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
        if((length + total_written) > maxsize)
        // clang-format on
        {
            return false;
        }
        </#if>

        <#list type.subElements as subelement>
        <#local subElementCanBeHandledByCpp = canTypeBeHandledByCpp(subelement)>
        //serialize ${subelement.typeReference.typeReference.category} of type ${subelement.typeReference.typeReference.shortName}
        <#if subElementCanBeHandledByCpp == true>
        length = ::com::serializer::computeSerializedSize(objectp->${subelement.shortName}, settings);
        <#else>
        length = computeSerializedSize(&(objectp->${subelement.shortName}));
        </#if>
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
        if((length + total_written) > maxsize)
        // clang-format on
        {
            return false;
        }
        <#if subElementCanBeHandledByCpp == true>
        // clang-format off
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->${subelement.shortName}, &targetbuffer[total_written], length, settings))
        // clang-format on
        <#else>
        // clang-format off
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!serialize(&targetbuffer[total_written], length, &(objectp->${subelement.shortName})))
        // clang-format on
        </#if>
        {
            return false;
        }
        // clang-format off
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // clang-format on
        </#list>

        <#if isRootType>
        if (0U != settings.sizeStructLengthField)
        {
            // substract length field's size from total_written before writing
            // clang-format off
            // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is beyond the min of size_t.
            lengthFieldSize = settings.sizeStructLengthField;
            // clang-format on
            // Subtract the length field size from total_written before writing
            // clang-format off
            // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max or under the min of uint32_t.
            total_written -= lengthFieldSize;
            // clang-format on
            if(!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings.byteOrder))
            {
                return false;
            }
        }
        <#else>
        if (settings.isDynamicLengthFieldSize && hasTlvTag)
        {
            // clang-format off
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            lengthFieldSize = ::com::serializer::computeSizeOfLengthField(total_written);
            // clang-format on
            // Check if there is enough space to prepend the length field
            if (lengthFieldSize + total_written > maxsize)
            {
                return false;
            }

            // Shift the serialized data to make space for the length field
            // clang-format off
            // coverity[autosar_cpp14_m5_0_15_violation] The pointer is managed by std::memmove in this case. No workaround when using C-style pointers.
            std::memmove(targetbuffer + lengthFieldSize, targetbuffer, total_written);
            // clang-format on
            if(!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings.byteOrder))
            {
                return false;
            }
        }
        else if (0U != settings.sizeStructLengthField)
        {
            // clang-format off
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            lengthFieldSize = settings.sizeStructLengthField;
            // clang-format on
            // Subtract the length field size from total_written before writing
            // clang-format off
            // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max or under the min of uint32_t.
            total_written -= lengthFieldSize;
            // clang-format on
            if(!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings.byteOrder))
            {
                return false;
            }
        }
        </#if>

        return true;
    }
<#else>
<#if isRootType == true>public:<#else>private:</#if>
    <#--- Tested in Struct_Serialization_Deserialization_CT.cpp: DeserializeBufferxxx --->
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to reference gives compiler error Forming reference to void because for methods that have no return we use serializer with void sampleType, refactor in #72627
    <#if !isRootType>static </#if>bool deserialize(const uint8_t* receivebuffer, uint32_t length, ${structureType}* objectp, uint32_t& readbytes<#if !isRootType>, uint32_t lengthFieldSize = 0U</#if>) <#if isRootType>override </#if>
    // clang-format on
    {
        uint32_t readLength{0U};
        // clang-format off
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subreadbytes{0U};
        // clang-format on
        // clang-format off
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t structLength{0U};
        // clang-format on
        <#if type.subElements?size == 0>
        static_cast<void>(subreadbytes);
        static_cast<void>(objectp);
        </#if>

        <#if isRootType>
        <#if sizeStructLengthField != "0U">
        if(settings.sizeStructLengthField > length)
        {
            return false;
        }
        <#elseif type.subElements?size == 0>
        static_cast<void>(length);
        </#if>
        if(settings.sizeStructLengthField != 0U)
        {
            ::com::serializer::readLengthField(settings.sizeStructLengthField, structLength, &receivebuffer, settings.byteOrder);
            <#if type.subElements?size != 0>
            length -= settings.sizeStructLengthField;
            </#if>
        }
        <#else>
        if (0U == lengthFieldSize)
        {
        // clang-format off
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            lengthFieldSize = settings.sizeStructLengthField;
        // clang-format on
        }
        if (lengthFieldSize > length)
        {
            return false;
        }
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation] The else case for no length field not needed: The static length field size must be non-zero for TLV during configuration.
        // coverity[autosar_cpp14_m0_1_2_violation] The else case for no length field not needed: The static length field size must be non-zero for TLV during configuration.
        if (0U != lengthFieldSize)
        // clang-format on
        {
            ::com::serializer::readLengthField(lengthFieldSize, structLength, &receivebuffer, settings.byteOrder);
            // clang-format off
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] The variable is used.
            length -= lengthFieldSize;
            // clang-format on
        }
        </#if>
        
        <#list type.subElements as subelement>
        <#local subElementCanBeHandledByCpp = canTypeBeHandledByCpp(subelement)>
        // clang-format off
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        <#if subElementCanBeHandledByCpp>
        // clang-format off
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->${subelement.shortName}, &receivebuffer[readLength], length - readLength, settings, subreadbytes))
        // clang-format on
        <#else>
        // clang-format off
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!deserialize(&receivebuffer[readLength], length - readLength, &(objectp->${subelement.shortName}), subreadbytes))
        // clang-format on
        </#if>
        // clang-format on
        {
            return false;
        }
        readLength += subreadbytes;
        </#list>
        <#if isRootType>
        if (0U != settings.sizeStructLengthField)
        {
            /* If there is any additional data at the end of the struct that the receiver does not recognize,
             * the data will be discarded and the deserialize function will return true (SWS_CM_10219).
             * If there is not enough data to deserialize, the deserialize function will return false. */
            if (readLength > structLength)
            {
                return false;
            }
            readbytes = structLength + settings.sizeStructLengthField;
        } 
        <#else>
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation] The else case for no length field not needed: The static length field size must be non-zero for TLV during configuration.
        // coverity[autosar_cpp14_m0_1_2_violation] The else case for no length field not needed: The static length field size must be non-zero for TLV during configuration.
        if (0U != lengthFieldSize)
        // clang-format on
        {
            /* If there is any additional data at the end of the struct that the receiver does not recognize,
             * the data will be discarded and the deserialize function will return true (SWS_CM_10219).
             * If there is not enough data to deserialize, the deserialize function will return false. */
            if (readLength > structLength)
            {
                return false;
            }
            readbytes = structLength + lengthFieldSize;
        }
        </#if>
        else
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation] If the length of the field or struct field is 0, this code block will be reached.
            // coverity[autosar_cpp14_m0_1_2_violation] If deserialization happens successfully, this code block will be reached.
            readbytes = readLength;
            // clang-format on
        }

        return true;
    }
</#if>
</#if>
</#macro>

<#--  Can be tested with struct -->
<#macro codegen_STRUCTURE_TLVfunction type isRootType>
<#local structureType><@fulltype type/></#local>
<#if !(GEN_STRUCTURE_Serializer_list?contains(";${structureType};"))>
<#assign GEN_STRUCTURE_Serializer_list=GEN_STRUCTURE_Serializer_list + ";${structureType};">
<#if direction == "serialize">
<#if isRootType>public:<#else>private:</#if>
    <#--- Tested in Struct_TLV_CT.cpp: ComputeSerializedSizexxx --->
    // clang-format off
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    <#if !isRootType>static </#if>uint32_t computeSerializedSize(const ${structureType}* objectp, uint32_t& lengthFieldSize<#if !isRootType>, const bool hasTlvTag = false</#if>)
    // clang-format on
    {
        uint32_t length{0U};
        constexpr uint8_t tlvTagLength{2U};

        <#-- Iterate over each subelement and generate the serialization code -->
        <#list type.subElements as subelement>
        <#local subElementCanBeHandledByCpp = canTypeBeHandledByCpp(subelement)>
        <#local subElementIsStruct = (subelement.typeReference.typeReference.category == "STRUCTURE")>
        <#local tlvDataId = findTlvStructDataId(type, subelement)>
        <#if tlvDataId gte 0>
        <#if subelement.isOptional>
        // This is an optional member, check if it has a value
        if (objectp->${subelement.shortName}.has_value())
        {
            // clang-format off
            // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
            length += tlvTagLength;
            // clang-format on
            // clang-format off
            // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
            length += ${computeSerializationSizeCall("*objectp->" + subelement.shortName, subElementCanBeHandledByCpp, subElementIsStruct)}
            // clang-format on
        }
        <#else>
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
        length += tlvTagLength;
        // clang-format on
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
        length += ${computeSerializationSizeCall("objectp->" + subelement.shortName, subElementCanBeHandledByCpp, subElementIsStruct)}
        // clang-format on
        </#if>
        </#if>
        </#list>
        <#if type.subElements?size == 0>
        static_cast<void>(objectp);
        </#if>

        <#if isRootType>
        // clang-format off
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
        lengthFieldSize = settings.sizeStructLengthField;
        // clang-format on
        <#else>
        // clang-format off
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
        lengthFieldSize = (settings.isDynamicLengthFieldSize && hasTlvTag) ? ::com::serializer::computeSizeOfLengthField(length) : settings.sizeStructLengthField;
        // clang-format on
        </#if>
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
        length += lengthFieldSize;
        // clang-format on 
        return length;
    }

    <#--- Tested in Struct_TLV_CT.cpp: ComputeSerializedSizexxx --->
    // clang-format off
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used for testing.
    <#if !isRootType>static </#if>uint32_t computeSerializedSize(const ${structureType}* objectp<#if !isRootType>, const bool hasTlvTag = false</#if>)<#if isRootType> override</#if>
    // clang-format on
    {
        // clang-format off
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is prefered here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        uint32_t lengthFieldSize{0U};
        // clang-format on

        // Call the overloaded function providing the local lengthFieldSize
        return computeSerializedSize(objectp, lengthFieldSize<#if !isRootType>, hasTlvTag</#if>);
    }

    <#--- Tested in Struct_TLV_CT.cpp: SerializeTargetBufferxxx --->
    // clang-format off
    /* RULECHECKER_comment(5, 1, check_max_maintainable_code_lines, "Machine-generated code, the complexity is not relevant.", true); */
    /* RULECHECKER_comment(4, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
    /* RULECHECKER_comment(3, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to reference gives compiler error Forming reference to void because for methods that have no return we use serializer with void sampleType, refactor in #72627
    <#if !isRootType>static </#if>bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ${structureType}* objectp<#if !isRootType>, const bool hasTlvTag = false</#if>)<#if isRootType> override</#if>
    // clang-format on
    {
        // clang-format off
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length{0U};
        // clang-format on
        uint32_t total_written{0U};
        // clang-format off
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is prefered here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        uint32_t lengthFieldSize{0U};
        // clang-format on
        // clang-format off
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
        uint8_t wireType{0U};
        // clang-format on
        constexpr uint8_t tlvTagLength{2U};

        <#if isRootType>
        total_written = settings.sizeStructLengthField;
        <#else>
        // Ensure that the buffer has enough space for the struct size that we want to prepend at the end
        total_written = (settings.isDynamicLengthFieldSize && hasTlvTag) ? 0U : settings.sizeStructLengthField;
        </#if>
        <#if type.subElements?size == 0>
        static_cast<void>(objectp);
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t. 
        if ((length + total_written) > maxsize)
        // clang-format on
        {
            return false;
        }
        </#if>

        <#-- Iterate over each subelement and generate the serialization code -->
        <#list type.subElements as subelement>
        <#local subElementCanBeHandledByCpp = canTypeBeHandledByCpp(subelement)>
        /* subelement.typeReference.typeReference.category: ${subelement.typeReference.typeReference.category} */
        <#local subElementHasTlvArgs = (subelement.typeReference.typeReference.category == "STRUCTURE" || subelement.typeReference.typeReference.category == "VARIANT")>
        <#local tlvDataId = findTlvStructDataId(type, subelement)>
        <#if tlvDataId gte 0>
        <#assign wireTypeFunc = "::com::serializer::computeWireType<decltype(objectp->" + (subelement.isOptional?then(subelement.shortName + ")::value_type", subelement.shortName + ")")) + ">">
        <#-- Generate the serialization code for the subelement -->
        <@serializeStructElement "objectp->" + subelement.shortName subelement.isOptional subElementCanBeHandledByCpp subElementHasTlvArgs tlvDataId wireTypeFunc />
        </#if>
        </#list>

        <#if isRootType>
        if (0U != settings.sizeStructLengthField)
        {
            // clang-format off
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            lengthFieldSize = settings.sizeStructLengthField;
            // clang-format on
            // Subtract the length field size from total_written before writing
            // clang-format off
            // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max or under the min of uint32_t.
            total_written -= lengthFieldSize;
            // clang-format on
            if (!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings.byteOrder))
            {
                return false;
            }
        }
        <#else>
        if (settings.isDynamicLengthFieldSize && hasTlvTag)
        {
            // clang-format off
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            lengthFieldSize = ::com::serializer::computeSizeOfLengthField(total_written);
            // clang-format on
            // Check if there is enough space to prepend the length field
            if (lengthFieldSize + total_written > maxsize)
            {
                return false;
            }

            // Shift the serialized data to make space for the length field
            // clang-format off
            // coverity[autosar_cpp14_m5_0_15_violation] There is no workaround using iterators for the C-style arrays.
            std::memmove(targetbuffer + lengthFieldSize, targetbuffer, total_written);
            // clang-format on
            if (!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings.byteOrder))
            {
                return false;
            }
        }
        else if (0U != settings.sizeStructLengthField)
        {
            // clang-format off
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            lengthFieldSize = settings.sizeStructLengthField;
            // clang-format on
            // Subtract the length field size from total_written before writing
            // clang-format off
            // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is beyond the min of size_t.
            total_written -= lengthFieldSize;
            // clang-format on
            if (!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings.byteOrder))
            {
                return false;
            }
        }
        </#if>

        return true;
    }
<#else>
<#if isRootType == true>public:<#else>private:</#if>
    <#--- Tested in Struct_TLV_CT.cpp: SerializeTargetBufferxxx --->
    // clang-format off
    /* RULECHECKER_comment(5, 1, check_max_maintainable_code_lines, "Machine-generated code, the complexity is not relevant.", true); */
    /* RULECHECKER_comment(4, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
    /* RULECHECKER_comment(3, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    <#if !isRootType>static </#if>bool deserialize(const uint8_t* receivebuffer, uint32_t length, ${structureType}* objectp, uint32_t& readbytes<#if !isRootType>, uint32_t lengthFieldSize = 0U</#if>) <#if isRootType>override </#if>
    // clang-format on
    {
        uint32_t readLength{0U};
        // clang-format off
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // clang-format on
        // clang-format off
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t structLength{length}; // Default to the total length of the buffer
        // clang-format on
        <#if type.subElements?size == 0>
        static_cast<void>(subReadBytes);
        static_cast<void>(objectp);
        </#if>
        std::set<uint16_t> processedDataId;
        // clang-format off
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
        uint16_t nonOptionalCounter{0U};
        // clang-format on
        <#local totalNumberOfNonOptional = 0>
        <#list type.subElements as subelement>
            <#if !subelement.isOptional>
                <#local totalNumberOfNonOptional++>
            </#if>
        </#list>
        // clang-format off
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
        const uint16_t totalNumberOfNonOptional{${totalNumberOfNonOptional}U};
        // clang-format on
        <#if isRootType>

        if (0U != settings.sizeStructLengthField)
        {
            if (settings.sizeStructLengthField > length)
            {
                return false;
            }
            ::com::serializer::readLengthField(settings.sizeStructLengthField, structLength, &receivebuffer, settings.byteOrder);
            length -= settings.sizeStructLengthField;
            <#--- Check whether length from length field is valid --->
            if (structLength > length)
            {
                return false;
            }
        }
        <#else>

        if (0U == lengthFieldSize)
        {
        // clang-format off
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            lengthFieldSize = settings.sizeStructLengthField;
        // clang-format on
        }
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation] The else case for no length field not needed: The static length field size must be non-zero for TLV during configuration.
        // coverity[autosar_cpp14_m0_1_2_violation] The else case for no length field not needed: The static length field size must be non-zero for TLV during configuration.
        if (0U != lengthFieldSize)
        // clang-format on
        {
            if (lengthFieldSize > length)
            {
                return false;
            }
            ::com::serializer::readLengthField(lengthFieldSize, structLength, &receivebuffer, settings.byteOrder);
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] The variable is used.
            length -= lengthFieldSize;
            // clang-format on
            <#--- Check whether length from length field is valid --->
            if (structLength > length)
            {
                return false;
            }
        }
        </#if>
        <#--- else case for no length field not needed: The static length field size must be non-zero for TLV during configuration. --->

        while (readLength < structLength)
        {
            uint8_t subStructWireType{0U};
            uint16_t subStructDataId{0U};
            // clang-format off
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            // coverity[autosar_cpp14_m3_4_1_violation] The declaration is prefered here for better readability and maintainance.
            // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
            uint8_t subStructLengthFieldSize{0U};
            // clang-format on
            // clang-format off
            // coverity[autosar_cpp14_m5_0_15_violation] There is no workaround using iterators for the C-style arrays.
            if (!(::com::serializer::readTag(receivebuffer + readLength, subStructWireType, subStructDataId, 2U, subReadBytes)))
            // clang-format on
            { 
                return false;
            }
            if (std::get<1>(processedDataId.insert(subStructDataId)) == false)
            {
                // In case of duplicated Data IDs in the received buffer.
                return false;
            }
            readLength += subReadBytes;

            subStructLengthFieldSize = ::com::serializer::computeSizeOfLengthFieldBasedOnWireType(subStructWireType);

            if (::com::serializer::invalidLengthfielSize == subStructLengthFieldSize)
            {
                return false;
            }

            switch (subStructDataId)
            {
        <#list type.subElements as subelement>
            <#local subElementCanBeHandledByCpp = canTypeBeHandledByCpp(subelement)>
            <#local subElementDataId = findTlvStructDataId(type, subelement)>
            <#local actualType = getType(subelement)>
                case ${subElementDataId}U:
            <#if subelement.isOptional>
                    // deserialize ${actualType.category} of type ${subelement.typeReference.typeReference.shortName}: This is an optional member.
                    objectp->${subelement.shortName}.emplace();
                <#if "VALUE" == actualType.category || "TYPE_REFERENCE" == actualType.category>
                    // clang-format off
                    // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
                    if (!::com::serializer::deserialize(*objectp->${subelement.shortName}, &receivebuffer[readLength], structLength - readLength, settings, subReadBytes))
                <#elseif subElementCanBeHandledByCpp>
                    // clang-format off
                    // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
                    if (!::com::serializer::deserialize(*objectp->${subelement.shortName}, &receivebuffer[readLength], structLength - readLength, settings, subReadBytes, subStructLengthFieldSize))
                    // clang-format on
                <#elseif "VARIANT" == actualType.category>
                    // clang-format off
                    // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
                    if (!deserialize(&receivebuffer[readLength], structLength - readLength, &(*objectp->${subelement.shortName}), subReadBytes, true, subStructLengthFieldSize))
                    // clang-format on
                <#else>
                    // clang-format off
                    // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
                    if (!deserialize(&receivebuffer[readLength], structLength - readLength, &(*objectp->${subelement.shortName}), subReadBytes, subStructLengthFieldSize))
                    // clang-format on
                </#if>
                    {
                       return false;
                    }
            <#else>
                    // deserialize ${actualType.category} of type ${subelement.typeReference.typeReference.shortName}
                <#if "VALUE" == actualType.category || "TYPE_REFERENCE" == actualType.category>
                    // clang-format off
                    // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
                    if (!::com::serializer::deserialize(objectp->${subelement.shortName}, &receivebuffer[readLength], structLength - readLength, settings, subReadBytes))
                <#elseif subElementCanBeHandledByCpp>
                    // clang-format off
                    // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
                    if (!::com::serializer::deserialize(objectp->${subelement.shortName}, &receivebuffer[readLength], structLength - readLength, settings, subReadBytes, subStructLengthFieldSize))
                <#elseif "VARIANT" == actualType.category>
                    // clang-format off
                    // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
                    if (!deserialize(&receivebuffer[readLength], structLength - readLength, &(objectp->${subelement.shortName}), subReadBytes, true, subStructLengthFieldSize))
                <#else>
                    // clang-format off
                    // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
                    if (!deserialize(&receivebuffer[readLength], structLength - readLength, &(objectp->${subelement.shortName}), subReadBytes, subStructLengthFieldSize))
                </#if>
                    // clang-format on
                    {
                       return false;
                    }
                    nonOptionalCounter++;
            </#if>
                    readLength += subReadBytes;
                    break;
        </#list>

                default:
                    if(!::com::serializer::skipUnknownMember(receivebuffer, structLength - readLength, subStructWireType, subStructLengthFieldSize, settings, subReadBytes))
                    {
                        return false;
                    }
                    readLength += subReadBytes;
                    break;
            };
        }

        if (nonOptionalCounter != totalNumberOfNonOptional)
        {
            return false;<#-- see PRS_SOMEIP_00218__COM -->
        }

        <#if isRootType>
        readbytes = structLength + settings.sizeStructLengthField;
        <#else>
        readbytes = structLength + lengthFieldSize;
        </#if>

        return true;
    }
</#if>
</#if>
</#macro>

<#--  Can be tested with ara::core::Map<uint8_t, uint32_t> (map) -->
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
<#if isKeyHandledByCpp == false>
    <#-- TODO: Remove this condition once https://dev.azure.com/bosch-denso-common/VRTE-Adaptive/_workitems/edit/64277 is closed -->
    <#stop "Only primitive or string keys are supported for maps!">
</#if>
<#if direction == "serialize">
<#if isRootType == true>public:<#else>private:</#if>
    <#--- Tested in Map_Serialization_Deserialization_CT.cpp: computeSerializedSize_simpleMap --->
    // clang-format off
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to reference gives compiler error Forming reference to void because for methods that have no return we use serializer with void sampleType, refactor in #72627
    <#if isRootType == false>static </#if>uint32_t computeSerializedSize(const ara::core::Map<${keyFullType}, ${valueFullType}>* objectp) <#if isRootType == true>override </#if>{
    // clang-format on
        <#if isMapHandledByCpp == true>
        return ::com::serializer::computeSerializedSize(*objectp, settings);
        <#else>
        uint32_t length{settings.sizeMapLengthField};
        for(auto it = objectp->begin(); it != objectp->end(); it++)
        {
            // clang-format off
            // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
            length += ::com::serializer::computeSerializedSize(it->first, settings);
            // clang-format on
            <#if isValueHandledByCpp == true>
            <#--- Tested in Map_Serialization_Deserialization_CT.cpp: computeSerializedSize_MapString --->
            // clang-format off
            // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
            length += ::com::serializer::computeSerializedSize(it->second, settings);
            // clang-format on
            <#else>
            // clang-format off
            // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
            length += computeSerializedSize(&it->second);
            // clang-format on
            </#if>
        }
        return length;
        </#if>
    }

    <#--- Tested in Map_Serialization_Deserialization_CT.cpp: serialize_simpleMap_OK --->
    // clang-format off
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to reference gives compiler error Forming reference to void because for methods that have no return we use serializer with void sampleType, refactor in #72627
    <#if isRootType == false>static </#if>bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Map<${keyFullType}, ${valueFullType}>* objectp) <#if isRootType == true>override </#if>{
    // clang-format on
        <#if isMapHandledByCpp == true>
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings);
        // clang-format on
        <#else>
        // clang-format off
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length{0U};
        // clang-format on
        uint32_t total_written{settings.sizeMapLengthField};
        //[SWS_CM_10265]  The individual elements of the associative map shall be serialized as a sequence of key-value pairs without any additional intermediate padding.
        for(auto it = objectp->begin(); it != objectp->end(); it++)
        {
            //serialize key
            length = ::com::serializer::computeSerializedSize(it->first, settings);
            // clang-format off
            // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
            if((total_written + length) > maxsize)
            // clang-format on
            {
                return false;
            }
            // clang-format off
            // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if(!::com::serializer::serialize(it->first, &targetbuffer[total_written], length, settings))
            // clang-format on
            {
                return false;
            }
            total_written +=length;

            //serialize value
            <#if isValueHandledByCpp == true>
            <#--- Tested in Map_Serialization_Deserialization_CT.cpp: serializeDeserialize_stringMapxxx --->
            length = ::com::serializer::computeSerializedSize(it->second, settings);
            <#else>
            <#--- Tested in Map_Serialization_Deserialization_CT.cpp: serializeDeserialize_complexMapxxx --->
            length = computeSerializedSize(&it->second);
            </#if>
            // clang-format off
            // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max or under the min of uint32_t.
            if((total_written + length) > maxsize)
            // clang-format on
            {
                return false;
            }
            <#if isValueHandledByCpp == true>
            <#--- Tested in Map_Serialization_Deserialization_CT.cpp: serializeDeserialize_stringMapxxx --->
            // clang-format off
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if(!::com::serializer::serialize(it->second, &targetbuffer[total_written], length, settings))
            // clang-format on
            <#else>
            <#--- Tested in Map_Serialization_Deserialization_CT.cpp: serializeDeserialize_complexMapxxx --->
            // clang-format off
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if(!(serialize(&targetbuffer[total_written], length, &it->second)))
            // clang-format on
            </#if>
            {
                return false;
            }
            total_written +=length;
        }
        // substract length field's size from total_written before writing
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is beyond the min of size_t.
        total_written -= settings.sizeMapLengthField;
        // clang-format on
        if(!::com::serializer::writeLengthField(settings.sizeMapLengthField, total_written, &targetbuffer, settings.byteOrder))
        {
            return false;
        }
        return true;
        </#if>
    }
<#else>
<#if isRootType == true>public:<#else>private:</#if>
    <#--- Tested in Map_Serialization_Deserialization_CT.cpp: deserialize_simpleMap_OK --->
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to reference gives compiler error Forming reference to void because for methods that have no return we use serializer with void sampleType, refactor in #72627
    <#if isRootType == false>static </#if>bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Map<${keyFullType}, ${valueFullType}>* objectp, uint32_t& readbytes) <#if isRootType == true>override </#if>{
    // clang-format on
        <#if isMapHandledByCpp == true>
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings, readbytes);
        <#else>
        // clang-format off
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subreadbytes{0U};
        // clang-format on
        uint32_t maplength{0U};
        if(settings.sizeMapLengthField > length)
        {
            return false;
        }
        ::com::serializer::readLengthField(settings.sizeMapLengthField, maplength, &receivebuffer, settings.byteOrder);
        // clang-format off
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        length -= settings.sizeMapLengthField;
        // clang-format on
        if(maplength > length)
        {
            return false;
        }
        uint32_t totalReadFromMap{0U};
        objectp->clear();
        while(totalReadFromMap < maplength)
        {
            ${keyFullType} tempKey;
            ${valueFullType} tempValue;
            // clang-format off
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if(!::com::serializer::deserialize(tempKey, &receivebuffer[totalReadFromMap], maplength - totalReadFromMap, settings, subreadbytes))
            // clang-format on
            {
                return false;
            }
            totalReadFromMap += subreadbytes;
            
            <#if isValueHandledByCpp == true>
            <#--- Tested with ara::core::Map<string, string> in Map_Serialization_Deserialization_CT.cpp: serializeDeserialize_stringMapxxx --->
            // clang-format off
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if(!::com::serializer::deserialize(tempValue, &receivebuffer[totalReadFromMap], maplength - totalReadFromMap, settings, subreadbytes))
            // clang-format on
            <#else>
            <#--- Tested with map<string, variant<uint8_t, uint32_t, StringVector>> in Map_Serialization_Deserialization_CT.cpp: serializeDeserialize_ComplexMapxxx --->
            // clang-format off
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if(!deserialize(&receivebuffer[totalReadFromMap], maplength - totalReadFromMap, &tempValue, subreadbytes))
            // clang-format on
            </#if>
            {
                return false;
            }
            totalReadFromMap += subreadbytes;
            static_cast<void>(objectp->emplace(std::move(tempKey), std::move(tempValue)));
        }
        readbytes = maplength + settings.sizeMapLengthField;
        return true;
        </#if>
    }
</#if>
</#if>
</#macro>

<#--  Tested with ara::core::Variant<uint8_t, uint32_t, StringVector> (variant) -->
<#macro codegen_VARIANTfunction type isRootType>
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
<#if isRootType>public:<#else>private:</#if>
    <#--- Tested in Variant_Serialization_Deserialization_CT.cpp: ComputeSerializedSize1 --->
    // clang-format off
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to reference gives compiler error Forming reference to void because for methods that have no return we use serializer with void sampleType, refactor in #72627
    <#if !isRootType>static </#if>uint32_t computeSerializedSize(const ara::core::Variant<${mergedTemplate}>* objectp, uint32_t& lengthFieldSize, const bool isTlv=false)
    // clang-format on
    {
        static_cast<void>(isTlv);
        uint32_t length = settings.sizeUnionLengthField + sizeUnionTypeField;
        lengthFieldSize = static_cast<uint8_t>(settings.sizeUnionLengthField + sizeUnionTypeField);
        // +1 because we need to satisfy SWS_CM_10098
        size_t actualType{objectp->index() + 1U};
        
        <#local templateIndex=1>
        <#list type.templateArguments as templateArgument>
        if(actualType == ${templateIndex}U)
        {
            <#local actualTemplateType = getType(templateArgument.templateType)>
            <#local isTemplateHandledByCpp = canTypeBeHandledByCpp(actualTemplateType)>
            <#local templateFullType><@fulltype actualTemplateType/></#local>
            if(objectp->get<${templateFullType}>() != nullptr)
            {
                <#if isTemplateHandledByCpp == true>
                // clang-format off
                // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint32_t.
                length += ::com::serializer::computeSerializedSize(*(objectp->get<${templateFullType}>()), settings);
		        // clang-format on
                <#else>
		        // clang-format off
	            // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint32_t.
                length += computeSerializedSize(objectp->get<${templateFullType}>());
                // clang-format on
                </#if>
            }
        }
        <#local templateIndex += 1>
        </#list>
        return length;
    }

    <#--
    The purpose of this overloaded function is to provide a simplified interface for computing the serialized size of
    an ara::core::Variant object.
    The function internally delegates the task to another version of computeSerializedSize, passing the
    ara::core::Variant object pointer and a reference to lengthFieldSize. By using this overload, the serialized size
    of an ara::core::Variant object can be determined without the need to provide the lengthFieldSize.
    -->
    <#--- Tested in Variant_Serialization_Deserialization_CT.cpp ComputeSerialiedSize1 --->
    // clang-format off
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    <#if !isRootType>static </#if>uint32_t computeSerializedSize(const ara::core::Variant<${mergedTemplate}>* objectp)<#if isRootType> override</#if>
    // clang-format on
    {
        // clang-format off
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is prefered here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        uint32_t lengthFieldSize{0U};
        // clang-format on

        // Call the overloaded function providing the local lengthFieldSize
        return computeSerializedSize(objectp, lengthFieldSize);
    }

    <#--- Tested in Variant_Serialization_Deserialization_CT.cpp: SerializeBufferOk1 --->
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to reference gives compiler error Forming reference to void because for methods that have no return we use serializer with void sampleType, refactor in #72627
    <#if isRootType == false>static </#if>bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Variant<${mergedTemplate}>* objectp<#if !isRootType>, const bool isTlv = false</#if>) <#if isRootType == true>override </#if>{
    // clang-format on
        // +1 because we need to satisfy SWS_CM_10098
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint32_t.
        uint32_t actualType = static_cast<uint32_t>(objectp->index()) + 1U;
        // clang-format on
        // clang-format off
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
        uint32_t serializedSize = computeSerializedSize(objectp);
        // clang-format on
        const uint32_t sizeOfVariantHeader = settings.sizeUnionLengthField + sizeUnionTypeField;
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max or under the min of uint32_t.
        const uint32_t lengthFieldValue = serializedSize - (<#if !isRootType>isTlv ? settings.sizeUnionLengthField : </#if>sizeOfVariantHeader);
        // clang-format on 
        if(serializedSize > maxsize)
        {
            return false;
        }
        
        <#local templateIndex=1>
        <#list type.templateArguments as templateArgument>
        if(actualType == ${templateIndex}U)
        {
            <#local actualTemplateType = getType(templateArgument.templateType)>
            <#local isTemplateHandledByCpp = canTypeBeHandledByCpp(actualTemplateType)>
            <#local templateFullType><@fulltype actualTemplateType/></#local>
            auto actualTypePtr{objectp->get<${templateFullType}>()};
            if(actualTypePtr != nullptr)
            {
            <#if isTemplateHandledByCpp == true>
                // clang-format off
                // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint32_t.
                // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
                if(!::com::serializer::serialize(*actualTypePtr, &targetbuffer[sizeOfVariantHeader], serializedSize - sizeOfVariantHeader, settings))
                // clang-format on
            <#else>
                // clang-format off
                // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint32_t. 
                // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
                if(!serialize(&targetbuffer[sizeOfVariantHeader], serializedSize - sizeOfVariantHeader, actualTypePtr))
                // clang-format on
            </#if>
                {
                    return false;
                }
            }
            else
            {
                return false;
            }
        }
        <#local templateIndex += 1>
        </#list>
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is beyond the min of size_t.
        if(!::com::serializer::writeLengthField(settings.sizeUnionLengthField, lengthFieldValue, &targetbuffer, settings.byteOrder))
        // clang-format on
        {
            return false;
        }
        if(!::com::serializer::writeLengthField(sizeUnionTypeField, actualType, &targetbuffer, settings.byteOrder))
        {
            return false;
        }
        return true;
    }

<#else>
<#if isRootType == true>public:<#else>private:</#if>
    <#--- Tested in Variant_Serialization_Deserialization_CT.cpp: DeserializeBufferOk1 --->
    //clang-format off
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to reference gives compiler error Forming reference to void because for methods that have no return we use serializer with void sampleType, refactor in #72627
    <#if isRootType == false>static </#if>bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Variant<${mergedTemplate}>* objectp, uint32_t &readbytes<#if !isRootType>, const bool isTlv = false, uint32_t lengthFieldSize = 0U</#if>) <#if isRootType>override </#if>{
    //clang-format on
        uint32_t actualType{0U};
        uint32_t variantLength{0U};

    <#if isRootType>
        // clang-format off
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
        const uint32_t lengthFieldSize = settings.sizeUnionLengthField;
        // clang-format on
    <#else>
        if (0U == lengthFieldSize)
        {
            // clang-format off
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            lengthFieldSize = settings.sizeUnionLengthField;
            // clang-format on
        }
    </#if>
        const uint32_t sizeOfVariantHeader = lengthFieldSize + sizeUnionTypeField;
        
        if(sizeOfVariantHeader > length)
        {
            return false;
        }
        ::com::serializer::readLengthField(lengthFieldSize, variantLength, &receivebuffer, settings.byteOrder);
        ::com::serializer::readLengthField(sizeUnionTypeField, actualType, &receivebuffer, settings.byteOrder);
        // clang-format off
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        length -= sizeOfVariantHeader;
        // clang-format on
        <#if !isRootType>
        if (isTlv)
        {
            // clang-format off
            // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max or under the min of uint32_t.
            variantLength -= sizeUnionTypeField;
            // clang-format on
        }
        </#if>
        if(variantLength > length)
        {
            return false;
        }
        if(actualType == 0U)
        {
            return false;
        }
        // Check if actualType is in template range
        if(actualType > ${type.templateArguments?size}U)
        {
            return false;
        }
        
        <#local templateIndex=1>
        <#list type.templateArguments as templateArgument>
        if(actualType == ${templateIndex}U)
        {
            <#local actualTemplateType = getType(templateArgument.templateType)>
            <#local isTemplateHandledByCpp = canTypeBeHandledByCpp(actualTemplateType)>
            <#local templateFullType><@fulltype actualTemplateType/></#local>
            ${templateFullType} tmp;
            // clang-format off
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
            uint32_t subreadbytes{0U};
            // clang-format on
            <#if isTemplateHandledByCpp == true>
            if(!::com::serializer::deserialize(tmp, receivebuffer, variantLength, settings, subreadbytes))
            <#else>
            if(!deserialize(receivebuffer, variantLength, &tmp, subreadbytes))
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
                // clang-format off
                // RULECHECKER_comment(2, 1, check_reinterpret_cast, "Reinterpret cast is needed and used for serialization of the objects.", true)
                // clang-format on
                uint16_t convert_object{::com::serializer::swap16(*(reinterpret_cast<const uint16_t*>(objectp)))};
                static_cast<void>(memcpy(targetbuffer, &convert_object, typeSize));
            }
            else if (typeSize <= 4U)
            {
                // clang-format off
                // RULECHECKER_comment(2, 1, check_reinterpret_cast, "Reinterpret cast is needed and used for serialization of the objects.", true)
                // clang-format on                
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
