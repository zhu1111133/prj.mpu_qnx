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
#include "serializer/IDeserializer.hpp"
#include "serializer/ISerializer.hpp"

#include <cstring>


<#--------------------------OLD SERIALIZER CONFIGURAION ---------------------------------------------------->
#define LENGTH_FIELD_SIZE 4
<#assign length_field_size = "LENGTH_FIELD_SIZE">
<#--------------------------OLD SERIALIZER CONFIGURAION ---------------------------------------------------->

<#list namespaceList as namespace>
namespace ${namespace.symbol?lower_case} {
</#list> 
namespace ${name?lower_case}_SD {

<#--------------------------SERIALIZER CONFIGURAION ---------------------------------------------------->
<#if serializer??>
    <#if someipTransformationProps.sizeOfStringLengthField == 1>
        <#assign sizeStringLengthField=1>
    <#elseif someipTransformationProps.sizeOfStringLengthField == 2>
        <#assign sizeStringLengthField=2>
    <#elseif someipTransformationProps.sizeOfStringLengthField == 4 || someipTransformationProps.sizeOfStringLengthField == 0>
        <#assign sizeStringLengthField=4>
    <#else>
        <#stop "Invalid string length field value!">
    </#if>
    
    <#if !someipTransformationProps.isSetSizeOfArrayLengthField()>
    	<#assign sizeArrayLengthField=4>
		<#assign sizeVectorLengthField=4>
        <#assign sizeMapLengthField=4>
    <#elseif someipTransformationProps.sizeOfArrayLengthField == 0>
		<#assign sizeArrayLengthField=0>
		<#assign sizeVectorLengthField=4>
        <#assign sizeMapLengthField=4>
    <#elseif someipTransformationProps.sizeOfArrayLengthField == 1>
		<#assign sizeArrayLengthField=1>
		<#assign sizeVectorLengthField=1>
        <#assign sizeMapLengthField=1>
    <#elseif someipTransformationProps.sizeOfArrayLengthField == 2>
		<#assign sizeArrayLengthField=2>
		<#assign sizeVectorLengthField=2>
        <#assign sizeMapLengthField=2>
    <#elseif someipTransformationProps.sizeOfArrayLengthField == 4>
		<#assign sizeArrayLengthField=4>
		<#assign sizeVectorLengthField=4>
        <#assign sizeMapLengthField=4>
    <#else>
        <#stop "Invalid value for array length field!">
    </#if>
    
    <#if someipTransformationProps.sizeOfStructLengthField == 0>
        <#assign sizeStructLengthField=0>
    <#elseif someipTransformationProps.sizeOfStructLengthField == 1>
        <#assign sizeStructLengthField=1>
    <#elseif someipTransformationProps.sizeOfStructLengthField == 2>
        <#assign sizeStructLengthField=2>
    <#elseif someipTransformationProps.sizeOfStructLengthField == 4>
        <#assign sizeStructLengthField=4>
    <#else>
        <#stop "Invalid struct length field value!">
    </#if>
    
    <#if someipTransformationProps.sizeOfUnionLengthField == 1>
        <#assign sizeUnionLengthField=1>
    <#elseif someipTransformationProps.sizeOfUnionLengthField == 2>
        <#assign sizeUnionLengthField=2>
    <#elseif someipTransformationProps.sizeOfUnionLengthField == 4 || someipTransformationProps.sizeOfUnionLengthField == 0>
        <#assign sizeUnionLengthField=4>
    <#else>
        <#stop "Invalid union length field value!">
    </#if>
    
    <#if someipTransformationProps.sizeOfUnionTypeSelectorField == 1 || someipTransformationProps.sizeOfUnionTypeSelectorField == 0>
        <#assign sizeUnionTypeSelectorField=1>
    <#elseif someipTransformationProps.sizeOfUnionTypeSelectorField == 2>
        <#assign sizeUnionTypeSelectorField=2>
    <#elseif someipTransformationProps.sizeOfUnionTypeSelectorField == 4>
        <#assign sizeUnionTypeSelectorField=4>
    <#else>
        <#stop "Invalid union type selector field value!">
    </#if>
    
<#else>
    <#assign sizeStringLengthField=4>
    <#assign sizeArrayLengthField=4>
    <#assign sizeVectorLengthField=4>
    <#assign sizeMapLengthField=4>
    <#assign sizeStructLengthField=0>
    <#assign sizeUnionLengthField=4>
    <#assign sizeUnionTypeSelectorField=1>
</#if>

#ifndef UNIT_TESTING
static constexpr const uint32_t sizeStringLengthField = ${sizeStringLengthField};
static constexpr const uint32_t sizeArrayLengthField = ${sizeArrayLengthField};
static constexpr const uint32_t sizeMapLengthField = ${sizeMapLengthField};
static constexpr const uint32_t sizeVectorLengthField = ${sizeVectorLengthField};
static constexpr const uint32_t sizeStructLengthField = ${sizeStructLengthField};

// It is not specified in SWS_CM what is the default value. It is assumed to be 4.
// Also, it is not specified what to do if the sizeOfUnionLengthField is 0
static constexpr const uint32_t sizeUnionLengthField = ${sizeUnionLengthField};

// In the SWS_CM it is mentioned that this value can be 0, 1, 2 or 4, but it is not 
// mentioned based on what transformation props setting
// There is also a desyncronization between SWS_CM and SOMEIP protocol. In the SOMEIP 
// protocol the type selector field can have the values 1, 2 or 4.
static constexpr const uint32_t sizeUnionTypeField = ${sizeUnionTypeSelectorField};
#else
static uint32_t sizeStringLengthField = ${sizeStringLengthField};
static uint32_t sizeArrayLengthField = ${sizeArrayLengthField};
static uint32_t sizeVectorLengthField = ${sizeVectorLengthField};
static uint32_t sizeMapLengthField = ${sizeMapLengthField};
static uint32_t sizeStructLengthField = ${sizeStructLengthField};
static uint32_t sizeUnionLengthField = ${sizeUnionLengthField};
static uint32_t sizeUnionTypeField = ${sizeUnionTypeSelectorField};
#endif

<#if someipTransformationProps??>
    <#if someipTransformationProps.byteOrder??>
        <#if someipTransformationProps.byteOrder == "MOST-SIGNIFICANT-BYTE-FIRST">
            <#assign byteOrder="::com::serializer::bigEndianConfig">
        <#elseif someipTransformationProps.byteOrder == "MOST-SIGNIFICANT-BYTE-LAST">
            <#assign byteOrder="::com::serializer::littleEndianConfig">
        <#elseif someipTransformationProps.byteOrder == "OPAQUE">
            <#assign byteOrder="::com::serializer::opaqueConfig">
        <#else>
            <#stop "unknown byte order ${someipTransformationProps.byteOrder}!">
        </#if>
    <#else>
        <#assign byteOrder="::com::serializer::bigEndianConfig">
    </#if>
<#else>
    <#assign byteOrder="::com::serializer::bigEndianConfig">
</#if>

//Write the length to the length field
inline void writeLengthField(uint32_t sizeLengthField, uint32_t length, uint8_t* targetbuffer)
{
    if(sizeLengthField == 1U)
    {
        static_cast<void>(memcpy(targetbuffer, &length, sizeLengthField));
    }
    else if(sizeLengthField == 2U)
    {
        if(::com::serializer::judgeByteOrder(${byteOrder}))
        {
            uint16_t data = ::com::serializer::swap16(static_cast<uint16_t>(length));
            static_cast<void>(memcpy(targetbuffer, &data, sizeLengthField));
        }
        else
        {
            static_cast<void>(memcpy(targetbuffer, &length, sizeLengthField));
        }
    }
    else
    {
        if(::com::serializer::judgeByteOrder(${byteOrder}))
        {
            uint32_t data = ::com::serializer::swap32(length);
            static_cast<void>(memcpy(targetbuffer, &data, sizeLengthField));
        }
        else
        {
            static_cast<void>(memcpy(targetbuffer, &length, sizeLengthField));
        }
    }
}

//Read the length from the length field
inline void readLengthField(uint32_t sizeLengthField, uint32_t& length, const uint8_t* receivebuffer)
{
    if(sizeLengthField == 1U)
    {
        length = *receivebuffer;
    }
    else if(sizeLengthField == 2U)
    {
        if(::com::serializer::judgeByteOrder(${byteOrder}))
        {
            uint16_t data = 0;
            static_cast<void>(memcpy(&data, receivebuffer, sizeLengthField));
            length = ::com::serializer::swap16(data);
        }
        else
        {
            static_cast<void>(memcpy(&length, receivebuffer, sizeLengthField));
        }
    }
    else
    {
        if(::com::serializer::judgeByteOrder(${byteOrder}))
        {
            uint32_t data = 0;
            static_cast<void>(memcpy(&data, receivebuffer, sizeLengthField));
            length = ::com::serializer::swap32(data);
        }
        else
        {
            static_cast<void>(memcpy(&length, receivebuffer, sizeLengthField));
        }
    }
}

<#--------------------------SERIALIZER CONFIGURAION ---------------------------------------------------->

<#assign _Whitespace=10>
<#macro inc10WS><#assign _Whitespace=_Whitespace+10></#macro>
<#macro dec10WS><#assign _Whitespace=_Whitespace-10></#macro>

<#assign DEBUG="OFF">
<#macro addShortName input>
<#lt>${""?left_pad(_Whitespace)}//--------------------------------------
<#lt>${""?left_pad(_Whitespace)}//${input.shortName}
</#macro>
<#---------------------------------------------------------------------------------------------------------------------------------------------- 
--  ProcessVALUE                                                                                                                        
--
--    generic function to analyse VALUE
----------------------------------------------------------------------------------------------------------------------------------------------->
<#macro ProcessVALUE input><@inc10WS/>
<#if DEBUG=="ON"><#lt>${""?left_pad(_Whitespace)}/*VALUE Type:${input.shortName}*/ </#if>
<#assign VALUE_type_name=input.shortName>
<#if input.typeReference?has_content>
  <#assign BASE_type=input.typeReference.shortName>
<#else>
  <#assign BASE_type=input.shortName>
</#if>
<#assign locType><@checkdefaultBasetype input.shortName/></#assign>
<#assign VALUE_type><@fulltype input/></#assign><#--ToDo"Userdefined" "${locType}"-->   
        <#lt><#if DEBUG=="ON">/*VALUE_type ${VALUE_type} category ${input.category} +  VALUE_type_name ${VALUE_type_name} category ${input.category}*/</#if>
        <#lt><@codegen_VALUEfunction VALUE_type VALUE_type_name/>
<@dec10WS/></#macro>
<#---------------------------------------------------------------------------------------------------------------------------------------------- 
--  ProcessSTRING                                                                                                                        
--
--    generic function to analyse STRING
----------------------------------------------------------------------------------------------------------------------------------------------->
<#macro ProcessSTRING input><@inc10WS/>
<#if DEBUG=="ON"><#lt>${""?left_pad(_Whitespace)}/*STRING Type:${input.shortName}*/</#if>
        <#lt><#if DEBUG=="ON">/*STRING_type ${input.shortName} category ${input.category}*/</#if>
        <#local STRING_type><@fulltype input/></#local>
        <#lt><@codegen_STRINGfunction STRING_type input.shortName/>
<@dec10WS/></#macro>
<#---------------------------------------------------------------------------------------------------------------------------------------------- 
--  ProcessARRAY                                                                                                                        
--
--    generic function to analyse ARRAY
----------------------------------------------------------------------------------------------------------------------------------------------->
<#macro ProcessARRAY input><@inc10WS/><#assign ISBASETYPE="NO">
        <#list input.templateArguments as templateArgument>
                <#local array_category=templateArgument.templateType.category>
                <#local array_templatetype><@fulltype templateArgument.templateType/></#local>
                <#if DEBUG=="ON"><#lt>${""?left_pad(_Whitespace)}/*ARRAY*/ /*${input.shortName} Size: ${input.arraySize.mixedText} Category: ${templateArgument.templateType.category} Type: ${templateArgument.templateType.shortName}*/</#if>
            <@Analyse_Datatype templateArgument/>
        </#list>
    <#local array_type><@fulltype input/></#local>
    <#local array_size=input.arraySize.mixedText>
    <#lt><@codegen_ARRAYfunction array_size array_type array_category array_templatetype/>
<@dec10WS/></#macro>
<#---------------------------------------------------------------------------------------------------------------------------------------------- 
--  ProcessVECTOR                                                                                                                        
--
--    generic function to analyse VECTOR
----------------------------------------------------------------------------------------------------------------------------------------------->
<#macro ProcessVECTOR input><@inc10WS/><#assign ISBASETYPE="NO">
        <#list input.templateArguments as templateArgument>
                <#local vector_category=templateArgument.templateType.category>
                <#local vector_templatetype><@fulltype templateArgument.templateType/></#local>
                <#if DEBUG=="ON"><#lt>${""?left_pad(_Whitespace)}/*VECTOR*/ /*${input.shortName} Category: ${templateArgument.templateType.category} Type: ${templateArgument.templateType.shortName}*/</#if>
            <@Analyse_Datatype templateArgument/>
        </#list>
    <#local vector_type><@fulltype input/></#local>
    <#lt><@codegen_VECTORfunction vector_type vector_category vector_templatetype/>
<@dec10WS/></#macro>
<#---------------------------------------------------------------------------------------------------------------------------------------------- 
--  ProcessMAP                                                                                                                        
--
--    generic function to analyse ASSOCIATIVE_MAP
----------------------------------------------------------------------------------------------------------------------------------------------->
<#macro ProcessMAP input><@inc10WS/><#assign ISBASETYPE="NO">
        <#local map_templatetype= []>
        <#list input.templateArguments as templateArgument>
                <#local map_tmp><@fulltype templateArgument.templateType/></#local>
                <#local map_templatetype=map_templatetype + [ map_tmp ] >
                <#if DEBUG=="ON"><#lt>${""?left_pad(_Whitespace)}/*MAP*/ /*${input.shortName} Category: ${templateArgument.templateType.category} Type: ${templateArgument.templateType.shortName}*/</#if>
            <@Analyse_Datatype templateArgument/>
        </#list>
    <#local map_type><@fulltype input/></#local>
    <#lt><@codegen_MAPfunction map_type map_templatetype/>   
<@dec10WS/></#macro>
<#---------------------------------------------------------------------------------------------------------------------------------------------- 
--  ProcessVARIANT                                                                                                                        
--
--    generic function to analyse VARIANT
----------------------------------------------------------------------------------------------------------------------------------------------->
<#macro ProcessVARIANT input><@inc10WS/><#assign ISBASETYPE="NO">
        <#local variant_templatetype= []>
        <#list input.templateArguments as templateArgument>
                <#local variant_tmp><@fulltype templateArgument.templateType/></#local>
                <#local variant_templatetype=variant_templatetype + [ variant_tmp ] >
                <#if DEBUG=="ON"><#lt>${""?left_pad(_Whitespace)}/*VARIANT*/ /*${input.shortName} Category: ${templateArgument.templateType.category} Type: ${templateArgument.templateType.shortName}*/</#if>
            <@Analyse_Datatype templateArgument/>
        </#list>
    <#local variant_type><@fulltype input/></#local>
    <#lt><@codegen_VARIANTfunction variant_type variant_templatetype/>
<@dec10WS/></#macro>
<#---------------------------------------------------------------------------------------------------------------------------------------------- 
--  ProcessSTRUCTURE                                                                                                                        
--
--    generic function to analyse STRUCTURE
----------------------------------------------------------------------------------------------------------------------------------------------->
<#macro ProcessSTRUCTURE input><@inc10WS/><#assign ISBASETYPE="NO">
    <#if DEBUG=="ON"><#lt>${""?left_pad(_Whitespace)}/*STRUCTURE ${input.shortName}*/</#if>
        <#list input.subElements as subElement>
            <@Analyse_Datatype subElement/>
        </#list>
    <#assign STRUCTURE_subelements=input.subElements>
    <#assign STRUCTURE_type><@fulltype input/></#assign><#--ToDo"Userdefined" "${locType}"-->
    <#lt><@codegen_STRUCTUREfunction STRUCTURE_type STRUCTURE_subelements/>
<@dec10WS/></#macro>
<#---------------------------------------------------------------------------------------------------------------------------------------------- 
--  ProcessTYPE_REFERENCE                                                                                                                        
--
--    generic function to analyse TYPE-REFERENCE
--    the function redirects to codegen_Value
----------------------------------------------------------------------------------------------------------------------------------------------->
<#macro ProcessTYPE_REFERENCE input><@inc10WS/>
    <#assign isBitfieldOrEnum = getTypeReferenceType(input)>
    <#if DEBUG=="ON"><#lt>${""?left_pad(_Whitespace)}/*TYPE_REFERENCE Type:${input.shortName} IsEnumOrBitfield: ${isBitfieldOrEnum}*/ </#if>
    <#if isBitfieldOrEnum == "BITFIELD">
        <#--  <#assign BITFIELD_name=input.shortName>
        <#assign BASE_type=input.shortName>
        <#lt><@codegen_BITFIELDfunction BITFIELD_name/>  -->
        <#stop ", BITFIELDs ${input.shortName} are not supported.">
    <#elseif isBitfieldOrEnum == "ENUM">
        <#assign VALUE_type_name=input.shortName>
        <#if input.typeReference?has_content>
            <#assign BASE_type=input.typeReference.shortName>
        <#else>
            <#stop ", ENUM ${input.shortName} must reference a basetype.">
        </#if>
        <#assign VALUE_type = input.shortName>
        <#lt><@codegen_VALUEfunction VALUE_type VALUE_type_name/>
    <#elseif isBitfieldOrEnum == "ERROR">
        <#stop ", Datatype ${input.shortName} Error: Detected ENUM or BITFIELD configuration which is not valid or not supported.">
    </#if>
<@dec10WS/></#macro>
<#---------------------------------------------------------------------------------------------------------------------------------------------- 
--  Analyse_Datatype                                                                                                                        
--
--    generic function to analyse elements iteratively
--      - step 1: identifying data model type to get access to category/type
--      - step 2: get category                  
--      - step 3: process category specific macro
--      (if current datatype is not of simple VALUE type, 
--      category specific macros will call Analyse_Datatype with complex datatype again
--      until simple VALUE type is reached)
----------------------------------------------------------------------------------------------------------------------------------------------->
<#macro Analyse_Datatype input parentname="">
<#assign locListElements=input><#assign SHORTNAME=""><#assign ISBASETYPE="YES">
<#if input.typeReference?has_content>
    <#assign locListElements=getType(input) >
<#elseif input.templateType?has_content>
    <#if input.templateType.typeReference?has_content>
        <#assign locListElements=getType(input.templateType)>
    <#else>
        <#assign locListElements=input.templateType>
    </#if>
</#if>

<#switch locListElements.category>
    <#case "VALUE"><@ProcessVALUE locListElements/><#break>
    <#case "ARRAY"><@ProcessARRAY locListElements/><#break>
    <#case "VECTOR"><@ProcessVECTOR locListElements/><#break>
    <#case "STRUCTURE"><@ProcessSTRUCTURE locListElements/><#break>
    <#case "STRING"><@ProcessSTRING locListElements/><#break>
    <#case "ASSOCIATIVE_MAP"><@ProcessMAP locListElements/><#break>
    <#case "VARIANT"><@ProcessVARIANT locListElements/><#break>
    <#case "TYPE_REFERENCE"><@ProcessTYPE_REFERENCE locListElements/><#break>
    <#default> # Analyse_Datatype - unsupported unknown type category "${locListElements.category}" <#break>
</#switch>
</#macro>
<#---------------------------------------------------------------------------------------------------------------------------------------------- 
--  ProcessAllElements                                                                                                                        
--
--    generic function to process all element types (events, method arguments, fields)
--    -   single class created for each element event/method/field
--    -   seperate classes for serializer/deserializer                                                          
--
-----------------------------------------------------------------------------------------------------------------------------------------------> 
<#macro ProcessAllElements elements>
    <#list elements as element>
    <#if PARENTNAME!=""><#assign CLASSNAME="${PARENTNAME}" + "_" + "${element.shortName}"><#else><#assign CLASSNAME="${element.shortName}"></#if>
    <#-- create (de-)serializer lists to avoid deduplication (de-)serializer classes -->
    <#assign GEN_VALUE_Serializer_list=""><#assign GEN_VALUE_Deserializer_list="">
    <#assign GEN_VECTOR_Serializer_list=""><#assign GEN_VECTOR_Deserializer_list="">
    <#assign GEN_MAP_Serializer_list=""><#assign GEN_MAP_Deserializer_list="">
    <#assign GEN_VARIANT_Serializer_list=""><#assign GEN_VARIANT_Deserializer_list="">
    <#assign GEN_STRUCTURE_Serializer_list=""><#assign GEN_STRUCTURE_Deserializer_list="">
    <#assign GEN_ARRAY_Serializer_list=""><#assign GEN_ARRAY_Deserializer_list="">
    <#assign GEN_STRING_Serializer_list=""><#assign GEN_STRING_Deserializer_list="">
    <#-- set global Variable to "serializer" -->
    <#assign TRANSFORMATIONDIRECTION="serializer">
        <#lt>//_____________________________________
        <#lt>// Serializer for ${element.shortName}
        <#-- Serializer Class Header-->
        <#local element_fulltype><@fulltype element.type/></#local>
        <#lt><@codegen_classheader CLASSNAME element_fulltype/> <#--//Parameter Datentyp benoetigt fuer das Template, benutzt Variable TRANSFORMATIONDIRECTION, noch nicht implementiert, Problem: der Datentyp ist eine volle C++Spezifikation durch alle Ebenen der Template-Paramter-->
        <#--TODO initialisiere leere Liste zur Vermeidung der doppel-Generierung von Funktionen-->
        <@Analyse_Datatype element.type /> <#-- //sub-Makros benutzen die Variable TRANSFORMATIONDIRECTION -->
        <#lt><@codegen_classfooter/>
        <#lt>//_____________________________________
    <#-- set global Variable to "deserializer"  -->
    <#assign TRANSFORMATIONDIRECTION="deserializer">
        <#lt>//_____________________________________
        <#lt>// Deserializer for ${element.shortName}
        <#-- Deserializer Class Header-->
        <#local element_fulltype><@fulltype element.type/></#local>
        <#lt><@codegen_classheader CLASSNAME element_fulltype/> <#--//Parameter Datentyp benoetigt fuer das Template, benutzt Variable TRANSFORMATIONDIRECTION, noch nicht implementiert, Problem: der Datentyp ist eine volle C++Spezifikation durch alle Ebenen der Template-Paramter-->
        <#--TODO initialisiere leere Liste zur Vermeidung der doppel-Generierung von Funktionen-->
        <@Analyse_Datatype element.type /> <#--//sub-Makros benutzen die Variable TRANSFORMATIONDIRECTION-->
        <#lt><@codegen_classfooter/>
        <#lt>//_____________________________________
    </#list> 
</#macro>
//_____________________________________________________________________________________________________________________
// EVENTS
//
<#if events?has_content>
<#assign PARENTNAME="">
<@ProcessAllElements events/>
</#if><#--<#if events?has_content>-->
//_____________________________________________________________________________________________________________________
// METHODS
//
<#if methods?has_content><#list methods as method><#if method.arguments?has_content>
<#assign PARENTNAME="${method.shortName}">
<@ProcessAllElements method.arguments/>
</#if></#list></#if><#--<#if methods?has_content><#list methods as method><#if methods.arguments?has_content>-->
//_____________________________________________________________________________________________________________________
// METHODS Output-structures serializer/deserializer
//
<#if methods?has_content><#list methods as method>
<#assign hasOutputStructure="false">
<#list method.arguments as argument><#if argument.direction == "OUT"><#assign hasOutputStructure="true"></#if></#list>
<#if hasOutputStructure=="true">
<#-- current method needs OutputStructure as it has output parameters -->
/** Output structure Serializer/Deserializer for ${method.shortName} (structure called Output${method.shortName}) **/
class Serializer_Output_${method.shortName} : public ::com::serializer::ISerializer<Output${method.shortName}>{
//Argument-Serializer classes as member-variables:
<#assign argnumber=0>
<#list method.arguments as argument><#if argument.direction == "OUT">
    Serializer_${method.shortName}_${argument.shortName} arg${argnumber}s;
    <#assign argnumber=argnumber+1>
</#if></#list>
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const Output${method.shortName}* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        <#assign argnumber=0>
        <#list method.arguments as argument><#if argument.direction == "OUT">
        size += arg${argnumber}s.computeSerializedSize(&(objectp->${argument.shortName}));
        <#assign argnumber=argnumber+1>
        </#if></#list>
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const Output${method.shortName}* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;

        <#assign argnumber=0>
        <#list method.arguments as argument><#if argument.direction == "OUT">
        length = arg${argnumber}s.computeSerializedSize(&(objectp->${argument.shortName}));
        if((length + total_written) > maxsize)
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed"/>
            return false;
        }
        if (!(arg${argnumber}s.serialize(targetbuffer, length, &(objectp->${argument.shortName}))))
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed"/>
            return false;
        }
        total_written += length;
        targetbuffer += length;
        <#assign argnumber=argnumber+1>
        </#if></#list>
        //only for debugging std::cout << "SERIALIZE " << "Output${method.shortName}" << std::endl;

        return true;
    }
};

class Deserializer_Output_${method.shortName} : public ::com::serializer::IDeserializer<Output${method.shortName}>{
//Argument-Deserializer classes as member-variables:
<#assign argnumber=0>
<#list method.arguments as argument><#if argument.direction == "OUT">
    Deserializer_${method.shortName}_${argument.shortName} arg${argnumber}d;
    <#assign argnumber=argnumber+1>
</#if></#list>
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, Output${method.shortName}* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        
        <#assign argnumber=0>
        <#list method.arguments as argument><#if argument.direction == "OUT">
        if(!arg${argnumber}d.deserialize(receivebuffer + readlength, length - readlength, &(objectp->${argument.shortName}), &subreadbytes))
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed"/>
            return false;
        }
        readlength += subreadbytes;
        <#assign argnumber=argnumber+1>
        </#if></#list>
        //only for debugging std::cout << "DESERIALIZE " << "Output${method.shortName}" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

</#if><#-- END current method needs OutputStructure as it has output parameters -->
</#list></#if>
//_____________________________________________________________________________
// Fields
//
<#if fields?has_content>
<#assign PARENTNAME="">
<@ProcessAllElements fields/>
</#if><#--<#if fields?has_content>-->
<#------------------------------------------------------------------------------------------------------------------ -->
} // namespace ${name?lower_case}
<#list revnamespaceList as namespace>
} // namespace ${namespace.symbol?lower_case}
</#list> 


#endif //SERVICE_${name?upper_case}_SERIALIZER_HPP_INCLUDED
<#---------------------------------------------------------------------------------------------------------------------------------------------- 
--  codegen_classheader                                                                                                                        
--
--    
----------------------------------------------------------------------------------------------------------------------------------------------->
<#macro codegen_classheader ShortName Type><#if DEBUG!="ONLY">
<#if TRANSFORMATIONDIRECTION=="serializer">
<#--class Serializer_${name}_${element_shortName} : public ::com::serializer::ISerializer<<#if type=="noType">${element_shortName}<#else>${type}</#if>>-->

class Serializer_${ShortName} : public ::com::serializer::ISerializer<${Type}>
{
public:
<#elseif TRANSFORMATIONDIRECTION=="deserializer">
<#--class Deserializer_${name}_${element_shortName} : public ::com::serializer::IDeserializer<<#if type=="noType">${element_shortName}<#else>${type}</#if>>-->

class Deserializer_${ShortName} : public ::com::serializer::IDeserializer<${Type}>
{
public:
</#if>
</#if></#macro>

<#---------------------------------------------------------------------------------------------------------------------------------------------- 
--  codegen_classfooter                                                                                                                        
--
--    
----------------------------------------------------------------------------------------------------------------------------------------------->
<#macro codegen_classfooter><#if DEBUG!="ONLY">
<#if TRANSFORMATIONDIRECTION=="serializer">
};
<#elseif TRANSFORMATIONDIRECTION=="deserializer">
};
 </#if>
</#if></#macro>
<#---------------------------------------------------------------------------------------------------------------------------------------------- 
--  codegen_VALUEfunction                                                                                                                     
--
--    
----------------------------------------------------------------------------------------------------------------------------------------------->
<#macro codegen_VALUEfunction VALUE_type VALUE_type_name><#if DEBUG!="ONLY">

//VALUE of type ${VALUE_type_name} with value type ${VALUE_type} <#if SHORTNAME != "">and Shortname ${SHORTNAME}</#if> 
<#if TRANSFORMATIONDIRECTION=="serializer">
<#if !(GEN_VALUE_Serializer_list?contains(";${VALUE_type};"))>
<#assign GEN_VALUE_Serializer_list=GEN_VALUE_Serializer_list + ";${VALUE_type};">
    
    uint32_t computeSerializedSize(const ${VALUE_type}* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(${VALUE_type}));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ${VALUE_type}* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(${VALUE_type}));

        if((typeSize + total_written) > maxsize)
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed"/>
            return false;
        }
      <#if VALUE_type = "bool">
        if (*objectp){   
            *targetbuffer = 1U;
            targetbuffer++;
        }else{
            *targetbuffer = 0U;
            targetbuffer++;
        }
      <#else>
        <#if BASE_type != "int8_t" && BASE_type != "uint8_t">
        if(::com::serializer::judgeByteOrder(${byteOrder}))
        {
          <#if BASE_type == "int16_t" || BASE_type == "uint16_t">
            uint16_t convert_object = ::com::serializer::swap16(*(reinterpret_cast<const uint16_t*>(objectp)));
            static_cast<void>(memcpy(targetbuffer, &convert_object, typeSize));
          <#elseif BASE_type == "int32_t" || BASE_type == "uint32_t" || BASE_type == "float">
            uint32_t convert_object = ::com::serializer::swap32(*(reinterpret_cast<const uint32_t*>(objectp)));
            static_cast<void>(memcpy(targetbuffer, &convert_object, typeSize));
          <#elseif BASE_type == "int64_t" || BASE_type == "uint64_t" || BASE_type == "double">
            uint64_t convert_object = ::com::serializer::swap64(*(reinterpret_cast<const uint64_t*>(objectp)));
            static_cast<void>(memcpy(targetbuffer, &convert_object, typeSize));
          </#if>
        }
        else
        {
            static_cast<void>(memcpy(targetbuffer, objectp, typeSize));
        }
        <#else>
        static_cast<void>(memcpy(targetbuffer, objectp, typeSize));
        </#if>
        //targetbuffer += typeSize;
        //total_written += typeSize;
      </#if>

        //only for debugging std::cout<< "SERIALIZE"<<"${VALUE_type_name}"<< std::endl;
        return good;
    }
    </#if>

<#elseif TRANSFORMATIONDIRECTION=="deserializer">
    <#if !(GEN_VALUE_Deserializer_list?contains(";${VALUE_type};"))>
    <#assign GEN_VALUE_Deserializer_list=GEN_VALUE_Deserializer_list + ";${VALUE_type};">

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ${VALUE_type}* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(${VALUE_type}));
        
        if(length < typeSize)
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed"/>
            return false;
        }
        <#if VALUE_type=="bool">
        <#-- special handling for bool type needed -->
        if(*receivebuffer & static_cast<uint8_t>(1)){
            *objectp = true;
        }else{
            *objectp = false;
        }
        <#else>
        <#if BASE_type != "int8_t" && BASE_type != "uint8_t">
        if(::com::serializer::judgeByteOrder(${byteOrder}))
        {
          <#if BASE_type == "int16_t" || BASE_type == "uint16_t">
            uint16_t data = 0;
            static_cast<void>(memcpy(&data, receivebuffer, typeSize));
            data = ::com::serializer::swap16(data);
            static_cast<void>(memcpy(objectp, &data, typeSize));
          <#elseif BASE_type == "int32_t" || BASE_type == "uint32_t" || BASE_type == "float">
            uint32_t data = 0;
            static_cast<void>(memcpy(&data, receivebuffer, typeSize));
            data = ::com::serializer::swap32(data);
            static_cast<void>(memcpy(objectp, &data, typeSize));
          <#elseif BASE_type == "int64_t" || BASE_type == "uint64_t" || BASE_type == "double">
            uint64_t data = 0;
            static_cast<void>(memcpy(&data, receivebuffer, typeSize));
            data = ::com::serializer::swap64(data);
            static_cast<void>(memcpy(objectp, &data, typeSize));
          </#if>
        }
        else
        {
            static_cast<void>(memcpy(objectp, receivebuffer, typeSize));
        }
        <#else>
        static_cast<void>(memcpy(objectp, receivebuffer, typeSize));
        </#if>
        </#if>
        //only for debugging std::cout << "DESERIALIZE " << "${VALUE_type}" << std::endl;
        *readbytes = typeSize;
        return true;
    }
    </#if>
 </#if>
</#if></#macro>

<#---------------------------------------------------------------------------------------------------------------------------------------------- 
--  codegen_STRINGfunction                                                                                                                     
--
--    Only utf8-strings supported!, Only dynamic length supported! Length limit from data type definition not supported yet!
-- Following send-checks are still to be implemented: length > 0, null-termination
----------------------------------------------------------------------------------------------------------------------------------------------->
<#macro codegen_STRINGfunction STRING_type STRING_type_name><#if DEBUG!="ONLY">

//STRING of type ${STRING_type_name} <#if SHORTNAME != "">and Shortname ${SHORTNAME}</#if> 
<#if TRANSFORMATIONDIRECTION=="serializer">
<#if !(GEN_STRING_Serializer_list?contains(";${STRING_type};"))>
<#assign GEN_STRING_Serializer_list=GEN_STRING_Serializer_list + ";${STRING_type};">
    
    uint32_t computeSerializedSize(const ${STRING_type}* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //string length field size 
        length += sizeStringLengthField;
        
        <#switch STRING_type>
            <#case "String">        length += 3U; //utf-8 BOM (2/4 for other coding types)<#break>
            <#case "string">        length += 3U; //utf-8 BOM (2/4 for other coding types)<#break>
            <#default> <@error> unsupported string type: "${STRING_type}"</@> 
                <#stop ", please see above"> 
            <#break>
        </#switch>
        
        //data length
        length = length + static_cast<uint32_t>(objectp->size()) + 1U; //terminating 0-byte added (check for other coding types)

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ${STRING_type}* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;

        length = static_cast<uint32_t>(objectp->size()) + 1U; //this length will later be used, thus compare it with the available buffer-size, terminating 0-byte added
        <#switch STRING_type>
            <#case "String">        //utf-8:
            <#case "string">        //utf-8:
        uint32_t bomsize = 3U;<#break>
            <#default> <@error> unsupported string type: "${STRING_type}"</@>
                <#stop ", please see above"> 
            <#break>
        </#switch>
        
        length += bomsize; //bomsize is included in the length
        if((length + sizeStringLengthField) > maxsize)
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed - targetbuffer is not large enough"/>
            return false;
        }
        if (length > (0xFFFFFFFFUL >> (32U - (sizeStringLengthField * 8U))))
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed - size of string does not fit in lengthField"/>
            return false;
        }

        writeLengthField(sizeStringLengthField, length, targetbuffer);
        targetbuffer += sizeStringLengthField;
        total_written += sizeStringLengthField;
        
        //utf-8 BOM
        *targetbuffer = 239U;
        targetbuffer = &targetbuffer[1];
        total_written++;
        *targetbuffer = 187U;
        targetbuffer = &targetbuffer[1];
        total_written++;
        *targetbuffer = 191U;
        targetbuffer = &targetbuffer[1];
        total_written++;
        
        static_cast<void>(memcpy(targetbuffer, objectp->data(), (length - bomsize)));
        targetbuffer += (length - bomsize);
        total_written += (length - bomsize);

        //only for debugging std::cout<< "SERIALIZE "<<"${STRING_type_name}"<< std::endl;
        return good;
    }
    </#if>

<#elseif TRANSFORMATIONDIRECTION=="deserializer">
    <#if !(GEN_STRING_Deserializer_list?contains(";${STRING_type};"))>
    <#assign GEN_STRING_Deserializer_list=GEN_STRING_Deserializer_list + ";${STRING_type};">

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ${STRING_type}* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        
        <#switch STRING_type>
            <#case "String">        //utf-8:
            <#case "string">        //utf-8:
        uint32_t bomsize = 3U;<#break>
            <#default> <@error> unsupported string type: "${STRING_type}"</@> 
                <#stop ", please see above"> 
            <#break>
        </#switch>
        
        if(length < (sizeStringLengthField + bomsize + 1U))
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed"/>
            return false;
        }
        uint32_t stringlength = 0U;
        readLengthField(sizeStringLengthField, stringlength, receivebuffer);
        readlength += sizeStringLengthField;
        
        //check utf-8 BOM:
        if((receivebuffer[readlength] != 239U)||(receivebuffer[readlength + 1U] != 187U)||(receivebuffer[readlength + 2U] != 191U))
        {
            std::cout << "utf-8 BOM wrong.\n";
            return false;
        }
        
        readlength += bomsize;
        stringlength -= bomsize; //bomsize is included in the length
        
        //Check if string-length fits into buffer:
        if(length < (readlength + stringlength))
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed"/>
            return false;
        }
        
        //check null-termination utf-8 (encoding-specific, one or two null-characters needed)
        if((receivebuffer[stringlength + readlength - 1U]) != 0U)
        {
            std::cout << "Received string not properly terminated.\n";
            return false;
        }
        
        //We already know that there is a null-termination within buffer size string might be shorter if there is an earlier \0
        static_cast<void>(objectp->assign(static_cast<const char*>(static_cast<const void*>(&receivebuffer[readlength]))));
        readlength += stringlength;
        
        //only for debugging std::cout << "DESERIALIZE " << "${STRING_type_name}" << std::endl;
        *readbytes = readlength;
        return true;
    }
    </#if>
 </#if>
</#if></#macro>
<#---------------------------------------------------------------------------------------------------------------------------------------------- 
--  codegen_ARRAYfunction                                                                                                                     
--
--   
----------------------------------------------------------------------------------------------------------------------------------------------->
<#macro codegen_ARRAYfunction ARRAY_size ARRAY_type ARRAY_category ARRAY_templatetype>
<#if DEBUG!="ONLY">
    //ARRAY of type ${ARRAY_type} and size ${ARRAY_size} with template type ${ARRAY_templatetype} of category ${ARRAY_category}
    <#if TRANSFORMATIONDIRECTION=="serializer">
        <#if !(GEN_ARRAY_Serializer_list?contains(";${ARRAY_size},${ARRAY_templatetype};"))>
            <#assign GEN_ARRAY_Serializer_list=GEN_ARRAY_Serializer_list + ";${ARRAY_size},${ARRAY_templatetype};">
            <#if ARRAY_templatetype == "uint8_t">        
    // ==> Serializer fast path in use
    //The return value is the success of the serialization (true = success, false = something went wrong)
    uint32_t computeSerializedSize(const ara::core::Array<${ARRAY_templatetype}, ${ARRAY_size}>* objectp){
        static_cast<void>(objectp);
        return (${ARRAY_size}U + sizeArrayLengthField);
    }
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Array<${ARRAY_templatetype}, ${ARRAY_size}>* objectp)
    {
        static_cast<void>(objectp);
    	constexpr uint32_t arraySize = ${ARRAY_size}U;
    	
        if((${ARRAY_size}U + sizeArrayLengthField) > maxsize)
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed; target buffer too small"/>
            return false;
        }
        
        if(sizeArrayLengthField != 0U)
        {
            if (arraySize > (0xFFFFFFFFUL >> (32U - (sizeArrayLengthField * 8U))))
            {
                <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed; Length field size too small"/>
                return false;
            }
            else
            {
                writeLengthField(sizeArrayLengthField, arraySize, targetbuffer);
            }
        }
        
        // copy the array         
    	static_cast<void>(memcpy(&targetbuffer[sizeArrayLengthField], objectp, ${ARRAY_size}U));
        
        //only for debugging std::cout<< "SERIALIZE"<<"ara::core::Array<${ARRAY_templatetype}, ${ARRAY_size}>"<<std::endl;
        return true;
    }
            <#else>
    // ==> Serializer fast path not in use
    //uint32_t computeSerializedSize(const ${ARRAY_type}* objectp){
    uint32_t computeSerializedSize(const ara::core::Array<${ARRAY_templatetype}, ${ARRAY_size}>* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;
        
        // add array length field size 
		length += sizeArrayLengthField;
		
        // add array size
        for(uint32_t i=0U; i<${ARRAY_size}U; i++){
            length += computeSerializedSize(&((objectp->data())[i]));
        }
        
        return length;
    }


    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Array<${ARRAY_templatetype}, ${ARRAY_size}>* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = sizeArrayLengthField; // skip length field to be written later
        bool good = true;
        
        for(uint32_t i=0U; i<${ARRAY_size}U; i++){
            length = computeSerializedSize(&((objectp->data())[i]));
            if((total_written + length) > maxsize)
            {
                <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed"/>
                return false;
            }
            //only for debugging std::cout<< "serialize"<<"${ARRAY_templatetype}"<<std::endl;
            if(!(serialize(&targetbuffer[total_written], length, &((objectp->data())[i]))))
            {
                <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed"/>
                return false;
            }
            //only for debugging std::cout<< "serialize"<<"${ARRAY_templatetype}"<<good<<std::endl;
            total_written += length;
        }
        
        // substract length field's size from length
        total_written -= sizeArrayLengthField;
        
        if(sizeArrayLengthField != 0U)
        {	
            if (total_written > (0xFFFFFFFFUL >> (32U - (sizeArrayLengthField * 8U))))
            {
                <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed; Length field size too small"/>
                return false;
            }
            else
            {
                writeLengthField(sizeArrayLengthField, total_written, targetbuffer);
            }
        }
        
        //only for debugging std::cout<< "SERIALIZE"<<"ara::core::Array<${ARRAY_templatetype}, ${ARRAY_size}>"<<std::endl;
        return good;
    };
            </#if>
        </#if>
    <#elseif TRANSFORMATIONDIRECTION=="deserializer">
        <#if !(GEN_ARRAY_Deserializer_list?contains(";${ARRAY_size},${ARRAY_templatetype};"))>
            <#assign GEN_ARRAY_Deserializer_list=GEN_ARRAY_Deserializer_list + ";${ARRAY_size},${ARRAY_templatetype};">
            <#if ARRAY_templatetype == "uint8_t">
    // ==> Serializer fast path in use
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Array<${ARRAY_templatetype}, ${ARRAY_size}>* objectp, uint32_t* readbytes)
    {              
        static_cast<void>(objectp);
        //only for debugging std::cout << "DESERIALIZE ARRAY of TYPE" << "${ARRAY_templatetype}" << " and SIZE " << "${ARRAY_size}" << std::endl;
    	uint32_t lengthField = 0U;
        
        if(length < (sizeArrayLengthField + ${ARRAY_size}U))
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed; received buffer length too small"/>
            return false;
        }

        if (sizeArrayLengthField)
        {
            readLengthField(sizeArrayLengthField, lengthField, receivebuffer);
            if(lengthField != ${ARRAY_size}U)
            {
                <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed; received buffer length mismatch"/>
                return false;
            }
        }
        
        static_cast<void>(memcpy(objectp, &receivebuffer[sizeArrayLengthField], ${ARRAY_size}U));

        *readbytes = sizeArrayLengthField + ${ARRAY_size}U;
        
        return true;
    }
            <#else>
    // ==> Serializer fast path not in use
    //bool deserialize(const uint8_t* receivebuffer, uint32_t length, ${ARRAY_type}* objectp, uint32_t* readbytes){
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Array<${ARRAY_templatetype}, ${ARRAY_size}>* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        uint32_t lengthField = 0U;

        if(length < (sizeArrayLengthField + ${ARRAY_size}U))
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed; received buffer size too small"/>
            return false;
        }
        
        if (sizeArrayLengthField)
        {
            readLengthField(sizeArrayLengthField, lengthField, receivebuffer);
            readlength += sizeArrayLengthField;
        }
        
        for(uint32_t i=0U; i<${ARRAY_size}U; i++)
        {
            if(!deserialize(&receivebuffer[readlength], length - readlength, &((objectp->data())[i]), &subreadbytes))
            {
                <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed"/>
                return false;
            }
            readlength += subreadbytes;
        }
        
        if((sizeArrayLengthField != 0U) && (lengthField != (readlength - sizeArrayLengthField)))
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed; received buffer length mismatch"/>
            return false;
        }
            
    	//only for debugging std::cout << "DESERIALIZE ARRAY of TYPE" << "${ARRAY_templatetype}" << " and SIZE " << "${ARRAY_size}" << std::endl;
	    *readbytes = readlength;
	    return true;
	}
            </#if>
        </#if>
    </#if>
</#if>
</#macro>
<#---------------------------------------------------------------------------------------------------------------------------------------------- 
--  codegen_VECTORfunction                                                                                                                     
--
--    
----------------------------------------------------------------------------------------------------------------------------------------------->
<#macro codegen_VECTORfunction  VECTOR_type VECTOR_category VECTOR_templatetype><#if DEBUG!="ONLY">
    //VECTOR with template type ${VECTOR_templatetype} of category ${VECTOR_category}
<#if TRANSFORMATIONDIRECTION=="serializer">
    <#if !(GEN_VECTOR_Serializer_list?contains(";${VECTOR_templatetype};"))>
    <#assign GEN_VECTOR_Serializer_list=GEN_VECTOR_Serializer_list + ";${VECTOR_templatetype};">
    <#if VECTOR_templatetype == "uint8_t">
    //Serializer fast path in use for vector
    uint32_t computeSerializedSize(const <@TYPE_araCoreVector/><${VECTOR_templatetype}>* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //vector length field size
        length += sizeVectorLengthField;
        
        //data size is number of elements of the vector (uint8_t has a size of 1)
        length += static_cast<uint32_t>(objectp->size());

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const <@TYPE_araCoreVector/><${VECTOR_templatetype}>* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;
        
        if(sizeVectorLengthField > maxsize)
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed"/>
            return false;
        }
		
        length = static_cast<uint32_t>(objectp->size());
        writeLengthField(sizeVectorLengthField, length, targetbuffer);
        targetbuffer += sizeVectorLengthField; 
        total_written += sizeVectorLengthField;
        
        if((total_written + objectp->size()) > maxsize)
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed"/>
            return false;
        }
        static_cast<void>(memcpy(targetbuffer, objectp->data(), objectp->size()));
        
        return good;
    }
    <#else>
    //Serializer fast path not in use for vector
    uint32_t computeSerializedSize(const <@TYPE_araCoreVector/><${VECTOR_templatetype}>* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //vector length field size 
        length += sizeVectorLengthField;

		for(uint32_t i=0U; i<(objectp->size()); i++){
				length += computeSerializedSize(&((objectp->data())[i]));
		}
        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const <@TYPE_araCoreVector/><${VECTOR_templatetype}>* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;
        
        if(sizeVectorLengthField > maxsize)
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed"/>
            return false;
        }
		
        //TODO: Warning the following line only works for (little endian or 4 byte values) and (the endianess of the machine has to match the one on the network)

        total_written += sizeVectorLengthField;

        for(uint32_t i=0U; i<(objectp->size()); i++){
            length = computeSerializedSize(&((objectp->data())[i]));
			if((total_written + length) > maxsize)
            {
                <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed"/>
                return false;
            }
            //only for debugging std::cout<< "serialize"<<"${VECTOR_type}"<<std::endl;
            if(!(serialize(&targetbuffer[total_written], length, &((objectp->data())[i]))))
            {
                <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed"/>
                return false;
            }
            //only for debugging std::cout<< "serialize"<<"${VECTOR_type}"<<good<<std::endl;
            total_written += length;
        }
        
        // substract length field's size from length
        total_written -= sizeVectorLengthField;


        if (total_written > (0xFFFFFFFFUL >> (32U - (sizeVectorLengthField * 8U))))
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed; Length field size too small"/>
            return false;
        }
        else
        {
            writeLengthField(sizeVectorLengthField, total_written, targetbuffer);
        }
       
        
        return good;
    }
    </#if>
    </#if>
<#elseif TRANSFORMATIONDIRECTION=="deserializer">
    <#if !(GEN_VECTOR_Deserializer_list?contains(";${VECTOR_templatetype};"))>
    <#assign GEN_VECTOR_Deserializer_list=GEN_VECTOR_Deserializer_list + ";${VECTOR_templatetype};">
    <#if VECTOR_templatetype == "uint8_t">
    //Serializer fast path in use for vector
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, <@TYPE_araCoreVector/><${VECTOR_templatetype}>* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        
        if(length < sizeVectorLengthField)
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed"/>
            return false;
        }
        uint32_t vectorlength = 0U;
        readLengthField(sizeVectorLengthField, vectorlength, receivebuffer);
        readlength += sizeVectorLengthField;
        
        objectp->resize(vectorlength);
        if(length < (readlength + vectorlength))
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed"/>
            return false;
        }
        static_cast<void>(memcpy(objectp->data(), &receivebuffer[readlength], vectorlength));
        readlength += vectorlength;
        
        *readbytes = readlength;
        return true;
    }
    <#else>
    //Serializer fast path not in use for vector
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, <@TYPE_araCoreVector/><${VECTOR_templatetype}>* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        
        if(length < sizeVectorLengthField)
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed"/>
            return false;
        }
        uint32_t vectorlength = 0U;
        readLengthField(sizeVectorLengthField, vectorlength, receivebuffer);
        readlength += sizeVectorLengthField;
        
        if(length < vectorlength + sizeVectorLengthField)
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed; Vector size expected is larger than buffer length"/>
            return false;
        }
        
        uint32_t totalReadFromVector = 0U;
        objectp->clear();
        
        while(totalReadFromVector < vectorlength)
        {
            ${VECTOR_templatetype} tempObj;
            if(!deserialize(&receivebuffer[readlength], length - readlength, &tempObj, &subreadbytes))
            {
                <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed"/>
                return false;
            }
            objectp->push_back(std::move(tempObj));
            readlength += subreadbytes;
            totalReadFromVector += subreadbytes;
        }
        //only for debugging std::cout << "DESERIALIZE VECTOR of TYPE" << "${VECTOR_templatetype}" << std::endl;
        
        if(vectorlength != totalReadFromVector)
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed; Number bytes read from buffer differs from vector length"/>
            return false;
        }
        *readbytes = readlength;
        return true;
    }
    </#if>
    </#if>
 </#if>
</#if></#macro>

<#---------------------------------------------------------------------------------------------------------------------------------------------- 
--  codegen_MAPfunction                                                                                                                     
--
--    
----------------------------------------------------------------------------------------------------------------------------------------------->
<#macro codegen_MAPfunction  MAP_type MAP_templateList><#if DEBUG!="ONLY">
<#local merged_template=MAP_templateList?join(", ")>
    //MAP with template type ${merged_template}
<#if TRANSFORMATIONDIRECTION=="serializer">
    <#if !(GEN_MAP_Serializer_list?contains(";${merged_template};"))>
    <#assign GEN_MAP_Serializer_list=GEN_MAP_Serializer_list + ";${merged_template};">

    uint32_t computeSerializedSize(const <@TYPE_araCoreMap/><${merged_template}>* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //map length field size 
        length += sizeMapLengthField;

        for (auto it =objectp->begin();it!=objectp->end();it++)
        {
            length += computeSerializedSize(&it->first) + computeSerializedSize(&it->second);
        }

        return length;
    }
    
    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const <@TYPE_araCoreMap/><${merged_template}>* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;

        if(sizeMapLengthField > maxsize)
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed; targetbuffer to small"/>
            return false;
        }

        total_written += sizeMapLengthField;

        //[SWS_CM_10265]  The individual elements of the associative map shall be serialized as a sequence of key-value pairs without any additional intermediate padding.
        for (auto it =objectp->begin();it!=objectp->end();it++)
        {
            //serialize key
            length = computeSerializedSize(&it->first);
            if((total_written + length) > maxsize)
            {
                <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed; target buffer out of space , stop serializing elements"/>
                return false;
            }
            
            if(!(serialize(&targetbuffer[total_written], length, &it->first)))
            {
                <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed"/>
                return false;
            }
            total_written +=length;

            //serialize value
            length = computeSerializedSize(&it->second);
            if((total_written + length) > maxsize)
            {
                <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed; target buffer out of space , stop serializing elements"/>
                return false;
            }
            
            if(!(serialize(&targetbuffer[total_written], length, &it->second)))
            {
                <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed"/>
                return false;
            }
            total_written +=length;

        }

        // substract length field's size from length
        total_written -= sizeMapLengthField;

        if (total_written > (0xFFFFFFFFUL >> (32U - (sizeMapLengthField * 8U))))
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed; Length field size too small"/>
            return false;
        }
        else
        {
            writeLengthField(sizeMapLengthField, total_written, targetbuffer);
        }

        return good;

    }
	</#if>
<#elseif TRANSFORMATIONDIRECTION=="deserializer">
    <#if !(GEN_MAP_Deserializer_list?contains(";${merged_template};"))>
    <#assign GEN_MAP_Deserializer_list=GEN_MAP_Deserializer_list + ";${merged_template};">
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, <@TYPE_araCoreMap/><${merged_template}>* objectp, uint32_t* readbytes){
    static_cast<void>(objectp);
    uint32_t readlength = 0U;
    uint32_t subreadbytes = 0U;

    if(length < sizeMapLengthField)
    {
        <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed; receivebuffer to small"/>
        return false;
    }
    uint32_t maplength = 0U;
    readLengthField(sizeMapLengthField, maplength, receivebuffer);
    readlength += sizeMapLengthField;

    if (length < maplength + sizeMapLengthField)
    {
        <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed; Map size expected is larger than buffer length"/>
        return false;
    }

    uint32_t totalReadFromMap = 0U;
    objectp->clear();

    while(totalReadFromMap < maplength)
    {
        ${MAP_templateList[0]} tempKey;
        ${MAP_templateList[1]} tempValue;

        if(!deserialize(&receivebuffer[readlength], length - readlength, &tempKey, &subreadbytes))
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed"/>
            return false;
        }
        readlength += subreadbytes;
        totalReadFromMap += subreadbytes;
        
        if(!deserialize(&receivebuffer[readlength], length - readlength, &tempValue, &subreadbytes))
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed"/>
            return false;
        }
        readlength += subreadbytes;
        totalReadFromMap += subreadbytes;

        static_cast<void>(objectp->emplace(std::move(tempKey), std::move(tempValue)));
    }

    if(maplength != totalReadFromMap)
    {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed; Number bytes read from buffer differs from map length"/>
            return false;
    }
    *readbytes = readlength;
    return true;        

}  

	</#if>
</#if>
</#if></#macro>

<#---------------------------------------------------------------------------------------------------------------------------------------------- 
--  codegen_VARIANTfunction                                                                                                                     
--
--    
----------------------------------------------------------------------------------------------------------------------------------------------->

<#macro codegen_VARIANTfunction  VARIANT_type VARIANT_templateList><#if DEBUG!="ONLY">
<#local merged_template=VARIANT_templateList?join(", ")>
    //VARIANT with template type ${merged_template}
<#if TRANSFORMATIONDIRECTION=="serializer">
    <#if !(GEN_VARIANT_Serializer_list?contains(";${merged_template};"))>
    <#assign GEN_VARIANT_Serializer_list=GEN_VARIANT_Serializer_list + ";${merged_template};">
    
    uint32_t computeSerializedSize(const <@TYPE_araCoreVariant/><${merged_template}>* objectp){
        static_cast<void>(objectp);
        uint32_t length = sizeUnionLengthField + sizeUnionTypeField;
        
        // +1 because we need to satisfy SWS_CM_10098
        size_t actualType = objectp->index() + 1U;
        
        // According to the documentation, a variant always have a set value. To denote that a variant is 
        // unset, the approach is to use on template 0 boost::blank(monostate), but i dont think boost::blank 
        // is available in adaptive studio
        
        <#local template_index=1>
        <#list VARIANT_templateList as template_type>
        if(actualType == ${template_index}U)
        {
            length += computeSerializedSize(objectp->get<${template_type}>());
        }
        <#local template_index += 1>
        </#list>
        
        return length;
    }
    
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const <@TYPE_araCoreVariant/><${merged_template}>* objectp){
        static_cast<void>(objectp);
        // +1 because we need to satisfy SWS_CM_10098
        uint32_t actualType = static_cast<uint32_t>(objectp->index()) + 1U;
        uint32_t length = 0U;
        const uint32_t sizeOfVariantHeader = sizeUnionLengthField + sizeUnionTypeField;
        
        if(sizeOfVariantHeader > maxsize)
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed; targetbuffer to small"/>
            return false;
        }

        // We are not adding padding as mentioned in SWS_CM_10099 because it is not clear
        // how this should work with boost variant. For eg: how should padding work if we have
        // a variant<uint32_t, string> ?
        <#local template_index=1>
        <#list VARIANT_templateList as template_type>
        if(actualType == ${template_index}U)
        {
            auto actualTypePtr = objectp->get<${template_type}>();
            length += computeSerializedSize(actualTypePtr);
            if(!serialize(&targetbuffer[sizeOfVariantHeader], maxsize - sizeOfVariantHeader, actualTypePtr))
            {
                <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed"/>
                return false;
            }
        }
        <#local template_index += 1>
        </#list>
        
        if (length > (0xFFFFFFFFUL >> (32U - (sizeUnionLengthField * 8U))))
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed; Lenght field is too small"/>
            return false;
        }

        writeLengthField(sizeUnionLengthField, length, targetbuffer);
        targetbuffer += sizeUnionLengthField;
        writeLengthField(sizeUnionTypeField, actualType, targetbuffer);

        return true;
    }
    </#if>
<#elseif TRANSFORMATIONDIRECTION=="deserializer">
    <#if !(GEN_VARIANT_Deserializer_list?contains(";${merged_template};"))>
    <#assign GEN_VARIANT_Deserializer_list=GEN_VARIANT_Deserializer_list + ";${merged_template};">
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, <@TYPE_araCoreVariant/><${merged_template}>* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readLength = 0U;
        uint32_t actualType = 0U;
        uint32_t variantLength = 0U;
        const uint32_t sizeOfVariantHeader = sizeUnionLengthField + sizeUnionTypeField;
        
        if(sizeOfVariantHeader > length)
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed; receivebuffer to small"/>
            return false;
        }

        readLengthField(sizeUnionLengthField, variantLength, receivebuffer);
        receivebuffer += sizeUnionLengthField;
        readLength += sizeUnionLengthField;

        readLengthField(sizeUnionTypeField, actualType, receivebuffer);
        receivebuffer += sizeUnionTypeField;
        readLength += sizeUnionTypeField;
        
        // Boost does not support valueless Variant, so SWS_CM_10251 is not fulfilled
        if(actualType == 0U)
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed; NULL Type not supported"/>
            return false;
        }
        
        // Check if actualType is in template range
        if(actualType > ${VARIANT_templateList?size}U)
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed; index is not in template range"/>
            return false;
        }
        
        // We are not handling padding as mentioned in SWS_CM_10099 because it is not clear
        // how this should work with boost variant. For eg: how should padding work if we have
        // a variant<uint32_t, string> ?
        <#local template_index=1>
        <#list VARIANT_templateList as template_type>
        if(actualType == ${template_index}U)
        {
            ${template_type} tmp;
            uint32_t subreadbytes = 0U;
            if(!deserialize(receivebuffer, length - sizeOfVariantHeader, &tmp, &subreadbytes))
            {
                <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed"/>
                return false;
            }
            *objectp = std::move(tmp);
            readLength += subreadbytes;
        }
        <#local template_index += 1>
        </#list>
        
        // According to SWS_CM_10227 and SWS_CM_10099, a deserialization with less than variantLength is allowed
        if((readLength - sizeOfVariantHeader) > variantLength)
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed; Read Length missmatch"/>
            return false;
        }
        
        *readbytes = sizeOfVariantHeader + variantLength;
    
        return true;
    }
    </#if>
</#if>
</#if></#macro>

<#---------------------------------------------------------------------------------------------------------------------------------------------- 
--  codegen_STRUCTUREfunction                                                                                                                     
--
--    
----------------------------------------------------------------------------------------------------------------------------------------------->
<#macro codegen_STRUCTUREfunction STRUCTURE_type STRUCTURE_subelements><#if DEBUG!="ONLY">
    //STRUCTURE of type ${STRUCTURE_type}
<#if TRANSFORMATIONDIRECTION=="serializer">
<#if !(GEN_STRUCTURE_Serializer_list?contains(";${STRUCTURE_type};"))>
<#assign GEN_STRUCTURE_Serializer_list=GEN_STRUCTURE_Serializer_list + ";${STRUCTURE_type};">
    uint32_t computeSerializedSize(const ${STRUCTURE_type}* objectp){
        static_cast<void>(objectp);
        uint32_t length = sizeStructLengthField;
    
        <#list STRUCTURE_subelements as subelement>
        length = length + computeSerializedSize(&(objectp->${subelement.shortName}));  //${subelement.typeReference.typeReference.category}
        </#list>
        return length;
    }

    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ${STRUCTURE_type}* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;
        
        uint8_t* lengthfield = targetbuffer;
        
        <#if (sizeStructLengthField > 0)>
        // Jump over lengthfield
        if(maxsize < sizeStructLengthField)
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed - targetbuffer is too small"/>
            return false; 
        }
        targetbuffer += sizeStructLengthField;
        maxsize -= sizeStructLengthField;
        </#if>

        <#list STRUCTURE_subelements as subelement>
        //serialize ${subelement.typeReference.typeReference.category} of type ${subelement.typeReference.typeReference.shortName}
        length = computeSerializedSize(&(objectp->${subelement.shortName}));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed"/>
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"${subelement.shortName}"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->${subelement.shortName}))))
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed"/>
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"${subelement.shortName}"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        </#list>
        
        if(sizeStructLengthField > 0U)
        {
            if (total_written > (0xFFFFFFFFUL >> (32U - (sizeStructLengthField * 8U))))
            {
                <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed - struct length does not fit in length field"/>
                return false;
            }
			writeLengthField(sizeStructLengthField, total_written, lengthfield);
        }

        return good;
    }
</#if>
<#elseif TRANSFORMATIONDIRECTION=="deserializer">
<#if !(GEN_STRUCTURE_Deserializer_list?contains(";${STRUCTURE_type};"))>
<#assign GEN_STRUCTURE_Deserializer_list=GEN_STRUCTURE_Deserializer_list + ";${STRUCTURE_type};">
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ${STRUCTURE_type}* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        uint32_t structLength = 0U;
        
        <#if (sizeStructLengthField > 0)>
        // Jump over lengthfield
        if(length < sizeStructLengthField)
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed - receivebuffer is too small"/>
            return false; 
        }
        
        readLengthField(sizeStructLengthField, structLength, receivebuffer);
        readlength += sizeStructLengthField;
        </#if>
        
        <#list STRUCTURE_subelements as subelement>
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->${subelement.shortName}), &subreadbytes))
        {
            <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed"/>
            return false;
        }
        readlength += subreadbytes;
        </#list>
        //only for debugging std::cout << "DESERIALIZE STRUCT " << "${STRUCTURE_type}" << std::endl;

        if(sizeStructLengthField != 0U)
        {
            // If there is the data that receiver do not know at the end of the struct,
            // the data is discarded and deserialize returns true (SWS_CM_10219).
            // If insufficient data, deserialize returns false.
            if((readlength - sizeStructLengthField) > structLength)
            {
                <@AddCoutLogwithFileLineFunction "Error" "(De-)Serialization failed - received buffer length mismatch"/>
                return false;
            }
            *readbytes = sizeStructLengthField + structLength;
        }
        else
        {
            *readbytes = readlength;
        }
        return true;
    }
</#if>
 </#if>
</#if></#macro>

<#---------------------------------------------------------------------------------------------------------------------------------------------- 
--  codegen_BITFIELDfunction                                                                                                                     
--
--    
----------------------------------------------------------------------------------------------------------------------------------------------->
<#--  
/****************************************************************************/
/** IMPORTANT: THIS SECTION IS NOT GENERATED AS BITFIELDS ARE NOT SUPPORTED.*/
/****************************************************************************/  -->
<#macro codegen_BITFIELDfunction BITFIELD_name><#if DEBUG!="ONLY">

//BITFIELD of type ${BITFIELD_name} <#if SHORTNAME != "">and Shortname ${SHORTNAME}</#if> 
<#if TRANSFORMATIONDIRECTION=="serializer">
    <#if !(GEN_VALUE_Serializer_list?contains(";${BITFIELD_name};"))>
    <#assign GEN_VALUE_Serializer_list=GEN_VALUE_Serializer_list + ";${BITFIELD_name};">
    
    uint32_t computeSerializedSize(const ${BITFIELD_name}*){
        return static_cast<uint32_t>(sizeof(${BITFIELD_name}));
    }

    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ${BITFIELD_name}* objectp){
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(${BITFIELD_name}));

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
                
                uint16_t convert_object = ::com::serializer::swap16(*(reinterpret_cast<const uint16_t*>(objectp)));
                static_cast<void>(memcpy(targetbuffer, &convert_object, typeSize));
            }
            else if (typeSize <= 4U)
            {
                uint32_t convert_object = ::com::serializer::swap32(*(reinterpret_cast<const uint32_t*>(objectp)));
                static_cast<void>(memcpy(targetbuffer, &convert_object, typeSize));
            }
            else if (typeSize <= 8U)
            {
                uint64_t convert_object = ::com::serializer::swap64(*(reinterpret_cast<const uint64_t*>(objectp)));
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

        //targetbuffer += typeSize;
        //total_written += typeSize;

        //only for debugging std::cout<< "SERIALIZE"<<"${BITFIELD_name}"<< std::endl;
        return true;
    }
    </#if>

<#elseif TRANSFORMATIONDIRECTION=="deserializer">
    <#if !(GEN_VALUE_Deserializer_list?contains(";${BITFIELD_name};"))>
    <#assign GEN_VALUE_Deserializer_list=GEN_VALUE_Deserializer_list + ";${BITFIELD_name};">

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ${BITFIELD_name}* objectp, uint32_t* readbytes){
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(${BITFIELD_name}));
        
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
                uint16_t data = 0;
                static_cast<void>(memcpy(&data, receivebuffer, typeSize));
                data = ::com::serializer::swap16(data);
                static_cast<void>(memcpy(objectp, &data, typeSize);
            }
            else if (typeSize <= 4U)
            {
                uint32_t data = 0;
                static_cast<void>(memcpy(&data, receivebuffer, typeSize));
                data = ::com::serializer::swap32(data);
                static_cast<void>(memcpy(objectp, &data, typeSize));
            }
            else if (typeSize <= 8U)
            {
                uint64_t data = 0;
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
        *readbytes = typeSize;
        return true;
    }
    </#if>
 </#if>
</#if></#macro>
