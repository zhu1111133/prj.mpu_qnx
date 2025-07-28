
<#--------------------------Hints----------------------------------------------------------------------->
<#--     <#list event.type.namespaces as symbol>${symbol.symbol}::</#list>-->
<#---->
<#---->
<#---->
<#--------------------------ara::core types-------- ---------------------------------------------------->
<#macro TYPE_araCoreVector>ara::core::Vector</#macro>
<#macro TYPE_araCoreFuture>ara::core::Future</#macro>
<#macro TYPE_araCoreSpan>ara::core::Span</#macro>
<#macro TYPE_araCorePromise>ara::core::Promise</#macro>
<#macro TYPE_araCoreErrorCode>ara::core::ErrorCode</#macro>
<#macro TYPE_araCoreResult>ara::core::Result</#macro>
<#macro TYPE_araDiagGenericRoutine>ara::diag::GenericRoutine</#macro>
<#macro TYPE_araDiagGenericRoutineOperationOutput>ara::diag::GenericRoutine::OperationOutput</#macro>
<#macro TYPE_araDiagMetaInfo>const ara::diag::MetaInfo&</#macro>
<#macro TYPE_araDiagCancellationHandler>ara::diag::CancellationHandler</#macro>
<#macro TYPE_araDiagDiagUdsNrcErrcKIncorrectMsgLength>ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat</#macro>
<#macro TYPE_araDiagDiagUdsNrcErrcKGeneralReject>ara::diag::DiagUdsNrcErrc::kGeneralReject</#macro>
<#macro TYPE_araDiagGenericDataIdentifier>ara::diag::GenericDataIdentifier</#macro>
<#macro TYPE_araDiagGenericDataIdentifierOperationOutput>ara::diag::GenericDataIdentifier::OperationOutput</#macro>
<#macro TYPE_araDiagGenericDataElement>bosch::vrte::dia::GenericDataElement</#macro>
<#macro TYPE_araDiagGenericDataElementOperationOutput>bosch::vrte::dia::GenericDataElement::OperationOutput</#macro>

<#macro TYPE_stdUint16_t>std::uint16_t</#macro>
<#macro TYPE_stdUint8_t>std::uint8_t</#macro>
<#macro TYPE_stdBind>std::bind</#macro>

<#macro fulltype input><@compress single_line=true>
    <#list input.namespaces as symbol>${symbol.symbol}::</#list>${input.shortName}
</@compress></#macro>

<#macro addNamespace type><@compress single_line=true>
    <#list type.namespaces as symbol>${symbol.symbol}::</#list>
</@compress></#macro>
<#--local vectorCounter-->
<#--------------------------HELPER MACROS--------------------------------------------------------------->
<#--VALUE TypeSize-->
                    <#macro checkdefaultBasetype type>
                        <#switch type>
                        <#case "bool">1<#break>
                        <#case "uint8_t">1<#break>
                        <#case "uint16_t">2<#break>
                        <#case "uint32_t">4<#break>
                        <#case "uint64_t">8<#break>
                        <#case "int8_t">1<#break>
                        <#case "int16_t">2<#break>
                        <#case "int32_t">4<#break>
                        <#case "int64_t">8<#break>
                        <#case "float">4<#break>
                        <#case "double">8<#break>
                        <#default>Userdefined<#break>
                        </#switch>
                    </#macro>
                    <#macro getValueTypeSize type>
                        <#switch type>
                        <#case "bool">1<#break>
                        <#case "uint8_t">1<#break>
                        <#case "uint16_t">2<#break>
                        <#case "uint32_t">4<#break>
                        <#case "uint64_t">8<#break>
                        <#case "int8_t">1<#break>
                        <#case "int16_t">2<#break>
                        <#case "int32_t">4<#break>
                        <#case "int64_t">8<#break>
                        <#case "float">4<#break>
                        <#case "double">8<#break>
                        <#default>#error serializer cannot handle simple value type "${type}"
                        </#switch>
                    </#macro>

<#-- ShortName -->
                    <#macro getShortName input>${input.shortName}</#macro>
<#-- TYPE Shortname -->

                <#macro getStructureTypeName input><@compress single_line=true>
                        <#if input.typeReference?has_content>
                        ${input.typeReference.typeReference.shortName}
                        <#--<#elseif input.templateType?has_content>
                        ${input.templateType.shortName}-->
                        <#elseif input.type?has_content>
                        ${input.type.shortName}
                        <#else>
                        #error serializer could not extract type from "${input.shortname}"
                        </#if>
                    </@compress></#macro>
                <#macro getValueType input><@compress single_line=true>
                    <#assign intValueType><@getValueTypeLoop input/></#assign>
                    <#assign locType><@checkdefaultBasetype intValueType/></#assign>
                    <#if locType?contains("Userdefined")>
                        #error typedef in typdefs are currently not supported
                    <#else>
                    ${intValueType}
                    </#if>

                </@compress></#macro>
                <#macro getValueType input><@compress single_line=true>
                  <#if input.typeReference?has_content>
                        <#assign locType><@checkdefaultBasetype input.typeReference.typeReference.shortName/></#assign>
                    <#if locType?contains("Userdefined")>
                            <#if input.typeReference.typeReference.typeReference?has_content>
                            ${input.typeReference.typeReference.typeReference.shortName}</#if>  <#--ToDo "Userdefined" "${locType}"-->
                    <#else>
                        ${input.typeReference.typeReference.shortName} <#--ToDo"Userdefined" "${locType}"-->
                    </#if>
                        <#--<#if input.typeReference.typeReference.has_content>${input.typeReference.typeReference.shortName}</#if>
                        <#if input.type.typeReference?has_content>${input.type.typeReference.shortName}</#if>  
                        <#--<#elseif input.templateType?has_content>
                        ${input.templateType.shortName}-->
                  <#elseif input.type?has_content>
                            <#assign locType><@checkdefaultBasetype input.type.shortName/></#assign>
                        <#if locType?contains("Userdefined")>
                            <#if input.type.typeReference?has_content>${input.type.typeReference.shortName}</#if>  <#--ToDo "Userdefined" "${locType}"-->
                        <#else>
                            ${input.type.shortName} <#--ToDo"Userdefined" "${locType}"-->
                        </#if>
                  <#else>
                        #error serializer could not extract type from "${input.shortname}"
                  </#if>
                </@compress></#macro>
<#-- CATEGORY all levels -->
                    <#macro getCATEGORY input><@compress single_line=true>
                        <#if input.typeReference?has_content>
                            <#if input.typeReference.typeReference.typeReference?has_content>
                                ${input.typeReference.typeReference.typeReference.category}                 <#--ToDo "Userdefined" "${locType}"-->
                            <#else>
                                ${input.typeReference.typeReference.category}
                            </#if>
                        <#elseif input.type?has_content>
                            <#if input.type.typeReference?has_content>
                                ${input.type.typeReference.category}                                        <#--ToDo "Userdefined" "${locType}"-->
                            <#else>
                                ${input.type.category}
                            </#if>
                        <#--<#elseif input.templateType.category?has_content>
                                ${input.templateType.category}-->
                        </#if>
                    </@compress></#macro>
<#-- CATEGORY Template Argument from Arrays and Vectors -->
                    <#macro getCATEGORY_TemplateArgument input><@compress single_line=true>
                        <#if input.typeReference?has_content>
                            <#if input.typeReference.typeReference.category=="ARRAY" || input.typeReference.typeReference.category=="VECTOR">
                            <#list input.typeReference.typeReference.templateArguments as templateArgument>${templateArgument.templateType.category}</#list>
                            <#else>#error templateType is not Array or Vector</#if>
                        <#elseif input.type.templateArguments?has_content>  
                            <#list input.type.templateArguments as templateArgument>${templateArgument.templateType.category}</#list>
                        <#else>#error templatetype reference missing</#if>
                    </@compress></#macro>
<#-- TYPE Template Argument from Arrays and Vectors -->
                    <#macro getTYPE_TemplateArgument input><@compress single_line=true>
                        <#if input.typeReference?has_content>
                            <#list input.typeReference.typeReference.templateArguments as templateArgument>${templateArgument.templateType.shortName}</#list>
                        <#elseif input.type.templateArguments?has_content>
                            <#list input.type.templateArguments as templateArgument>
                            <#--${templateArgument.templateType.shortName}-->
                            <#assign locType><@checkdefaultBasetype templateArgument.templateType.shortName/></#assign>
                                <#if locType?contains("Userdefined")>
                                    <#if templateArgument.templateType.typeReference?has_content>${templateArgument.templateType.typeReference.shortName}</#if>  <#--ToDo "Userdefined" "${locType}"-->
                                <#else>
                                    ${templateArgument.templateType.shortName} <#--ToDo"Userdefined" "${locType}"-->
                                </#if>
                            </#list>
                        <#else>#error type reference missing or array type not supported</#if>
                    </@compress></#macro> 
<#-- ARRAY_SIZE info -->
                    <#macro getARRAY_SIZE input><@compress single_line=true>
                        <#if input.typeReference?has_content>
                             ${input.typeReference.typeReference.arraySize.mixedText}
                        <#elseif input.type.arraySize?has_content>
                            ${input.type.arraySize.mixedText}
                        <#else>#error array size not found or array type not supported</#if>
                    </@compress></#macro>



<#macro abspathelement element><@compress single_line=true>
<#if !fullname?has_content><#assign fullname = ""></#if>
<#assign locShortName><@getShortName element/></#assign>
<#if fullname == "">
  <#assign fullname = longname[0 ..< pathlength] + "${locShortName}">
<#else>
  <#assign fullname = longname[0 ..< pathlength] + "." + "${locShortName}">
</#if>
<#-----asbpath ${fullname}-->
 ${fullname}
</@compress></#macro>
<#macro getabspathelement><@compress single_line=true>
 ${fullname}
</@compress></#macro>

<#macro AddCoutLogwithFileLineFunction Level Descripton="">
            <#--std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[${Level}] - ${Descripton}"<< std::endl;    -->
            <#--std::cout << "File \"" << __FILE__ << "\"," << " Line " << __LINE__ << "\n";                              -->
           <#-- std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl; -->
</#macro>

<#---------------------------------------------------------------------------------------------------------------------------------------------- 
--  ProcessVALUE                                                                                                                        
--
--    generic function to analyse VALUE
----------------------------------------------------------------------------------------------------------------------------------------------->
<#macro ProcessVALUE input><@inc10WS/>
<#---<#if DEBUG=="ON"><#lt>${""?left_pad(_Whitespace)}/*VALUE Type:${input.shortName}*/ </#if>-->
<#assign VALUE_type_name=input.shortName>
<#assign locType><@checkdefaultBasetype input.shortName/></#assign>
<#if locType?contains("Userdefined")>
    <#if input.typeReference?has_content><#assign VALUE_type><@fulltype input.typeReference/></#assign></#if>  <#--ToDo "Userdefined" "${locType}"-->
<#else>
    <#assign VALUE_type><@fulltype input/></#assign><#--ToDo"Userdefined" "${locType}"-->   
</#if>
        <#---<#lt><#if DEBUG=="ON">/*VALUE_type ${VALUE_type} category ${input.category} +  VALUE_type_name ${VALUE_type_name} category ${input.category}*/</#if>-->
        <#lt><@codegen_VALUEfunction VALUE_type VALUE_type_name "NO"/>
<@dec10WS/></#macro>
<#---------------------------------------------------------------------------------------------------------------------------------------------- 
--  ProcessSTRING                                                                                                                        
--
--    generic function to analyse STRING
----------------------------------------------------------------------------------------------------------------------------------------------->
<#macro ProcessSTRING input><@inc10WS/>
<#if DEBUG=="ON"><#lt>${""?left_pad(_Whitespace)}/*STRING Type:${input.shortName}*/</#if>
        <#lt><#if DEBUG=="ON">/*STRING_type ${input.shortName} category ${input.category}*/</#if>
        <#lt><@codegen_STRINGfunction input.shortName input.shortName/>
<@dec10WS/></#macro>
<#---------------------------------------------------------------------------------------------------------------------------------------------- 
--  ProcessARRAY                                                                                                                        
--
--    generic function to analyse ARRAY
----------------------------------------------------------------------------------------------------------------------------------------------->
<#macro ProcessARRAY input><@inc10WS/><#assign ISBASETYPE="NO">
    <#local VALUE_type = input.shortName>
    <#lt><#local VALUE_type_name><@fulltype input/></#local>
    <#--<#local array_size=input.arraySize.mixedText>-->
    <#--<#assign VALUE_type_name=input.shortName>-->
    
    <#lt><@codegen_VALUEfunction VALUE_type VALUE_type_name "YES"/>
<@dec10WS/></#macro>
<#---------------------------------------------------------------------------------------------------------------------------------------------- 
--  ProcessVECTOR                                                                                                                        
--
--    generic function to analyse VECTOR
----------------------------------------------------------------------------------------------------------------------------------------------->
<#macro ProcessVECTOR input><@inc10WS/><#assign ISBASETYPE="NO">
    <#--<#local vector_type><@fulltype input/></#local>-->
    <#local VALUE_type = input.shortName>
    <#lt><#local VALUE_type_name><@fulltype input/></#local>
    <#--<#assign VALUE_type_name=input.shortName>-->
    
     <#lt><@codegen_VALUEfunction VALUE_type VALUE_type_name "YES"/>
<@dec10WS/></#macro>
<#---------------------------------------------------------------------------------------------------------------------------------------------- 
--  ProcessSTRUCTURE                                                                                                                        
--
--    generic function to analyse STRUCTURE
----------------------------------------------------------------------------------------------------------------------------------------------->
<#macro ProcessSTRUCTURE input><@inc10WS/><#assign ISBASETYPE="NO">
    <#if DEBUG=="ON"><#lt>${""?left_pad(_Whitespace)}/*STRUCTURE*/ ${input.shortName}</#if>
        <#list input.subElements as subElement>
            <@Analyse_Datatype subElement/>
        </#list>
    <#assign STRUCTURE_subelements=input.subElements>
    <#assign STRUCTURE_type><@fulltype input/></#assign><#--ToDo"Userdefined" "${locType}"-->
    <#lt><@codegen_STRUCTUREfunction STRUCTURE_type STRUCTURE_subelements/>
<@dec10WS/></#macro>
<#---------------------------------------------------------------------------------------------------------------------------------------------- 
--  ProcessTYPEREFERENCE                                                                                                                        
--
--    generic function to analyse TYPEREFERENCE
----------------------------------------------------------------------------------------------------------------------------------------------->
<#macro ProcessTYPEREFERENCE input>
     <#---<#if DEBUG=="ON"><#lt>${""?left_pad(_Whitespace)}/*TYPE REFERENCE*/ ${input.shortName}</#if>-->
     <#lt><#local VALUE_type_name><@fulltype input/></#local>
     <#assign locType><@checkdefaultBasetype input.shortName/></#assign>
<#if locType?contains("Userdefined")>
    <#if input.typeReference?has_content><#assign VALUE_type><@fulltype input.typeReference/></#assign></#if>  <#--ToDo "Userdefined" "${locType}"-->
<#else>
    <#assign VALUE_type><@fulltype input/></#assign><#--ToDo"Userdefined" "${locType}"-->   
</#if>
        <#---<#lt><#if DEBUG=="ON">/*VALUE_type ${VALUE_type} category ${input.category} +  VALUE_type_name ${VALUE_type_name} category ${input.category}*/</#if>-->
        <#lt><@codegen_VALUEfunction VALUE_type VALUE_type_name "YES"/>
</#macro>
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
<#assign locListElements=""><#assign SHORTNAME=""><#assign ISBASETYPE="YES">
<#---<#if DEBUG=="ON"><#lt>${""?left_pad(_Whitespace)}//-------------${_Whitespace}</#if> -->
    <#if input.type?has_content><#if DEBUG=="ON"><#lt><@addShortName input/></#if>
            <#assign locListElements=input.type>
      <#if input.type.typeReference?has_content>
            <#---<#if DEBUG=="ON"><#lt>${""?left_pad(_Whitespace)}// type.typeReference -></#if> -->
            <#assign locListElement=input.type.typeReference>
      <#else>
            <#---<#if DEBUG=="ON"><#lt>${""?left_pad(_Whitespace)} // type.typeReference</#if>-->
            <#assign locListElements=input.type>
      </#if>
    <#elseif input.typeReference?has_content><#if DEBUG=="ON"><@addShortName input/></#if>
         <#if input.category=="TYPE_REFERENCE">
            <#assign locListElements=input.typeReference> <#if DEBUG=="ON"><#lt>// -> input.typeReference -></#if>
         <#else>
            <#if input.typeReference.typeReference.typeReference?has_content>
            <#if DEBUG=="ON"><#lt>${""?left_pad(_Whitespace)}// type.typeReference -> -> ->  ${input.typeReference.typeReference.category} ${input.typeReference.typeReference.shortName}</#if>
            <#--<#assign locListElements=input.typeReference.typeReference.typeReference>--> <#--e.g.: enums-->
            <#assign locListElements=input.typeReference.typeReference>
            <#else>
            <#if DEBUG=="ON"><#lt>${""?left_pad(_Whitespace)}// type.typeReference -> -></#if>
            <#assign locListElements=input.typeReference.typeReference>
            </#if>
        </#if>
    <#elseif input.templateType?has_content><#if DEBUG=="ON"><@addShortName input/></#if>
          <#if input.templateType.typeReference?has_content>
           <#if DEBUG=="ON"><#lt>${""?left_pad(_Whitespace)}// templateType.typeReference -> -></#if>
           <#assign locListElements=input.templateType.typeReference>
           <#else>
          <#if DEBUG=="ON"><#lt>${""?left_pad(_Whitespace)}// templateType -></#if>
          <#assign locListElements=input.templateType>
        </#if>
    <#else>
        #error unknown complex hierachy <@getCATEGORY input/>
    </#if>
     <#if input.shortName?has_content><#assign SHORTNAME=input.shortName><#local loc_SHORTNAME=input.shortName></#if>
<#if locListElements!="">
        <#switch locListElements.category>
            <#case "VALUE"><@ProcessVALUE locListElements/><#break>
            <#case "ARRAY"><@ProcessARRAY locListElements/><#break>
            <#case "VECTOR"><@ProcessVECTOR locListElements/><#break>
            <#case "STRUCTURE"><@ProcessSTRUCTURE locListElements/><#break>
            <#case "TYPE_REFERENCE"><@ProcessTYPEREFERENCE locListElements/><#break>
            <#case "STRING"><@ProcessSTRING locListElements/><#break>
            <#default> # Analyse_Datatype - unsupported unknown type category "${locListElements.category}" <#break>
        </#switch>
  </#if> 
</#macro>