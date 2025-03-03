
<#-- This is a helper macro to generate the type + it's namespace -->

<#assign fullInterfaceName><#list namespaceList as namespace>${namespace.symbol}.</#list>${name}</#assign>

<#macro fulltype input><@compress single_line=true>
    <#list input.namespaces as symbol>${symbol.symbol?lower_case}::</#list>${input.shortName}
</@compress></#macro>

<#-- This is a helper macro to generate the serializer global variables -->
<#macro generateSerializerGlobalVariables>
<#if serializer??>
<#--  SWS_VRTE_TOOLING_APSOMEIP_PROPS_STOP_CON  -->
    <#if someipTransformationProps.sizeOfStringLengthField == 1>
        <#assign sizeStringLengthField="1U">
    <#elseif someipTransformationProps.sizeOfStringLengthField == 2>
        <#assign sizeStringLengthField="2U">
    <#elseif someipTransformationProps.sizeOfStringLengthField == 4 || someipTransformationProps.sizeOfStringLengthField == 0>
        <#assign sizeStringLengthField="4U">
    </#if>
    
<#--  SWS_VRTE_TOOLING_APSOMEIP_PROPS_STOP_CON  -->
    <#if !someipTransformationProps.isSetSizeOfArrayLengthField()>
        <#assign sizeArrayLengthField="4U">
        <#assign sizeVectorLengthField="4U">
        <#assign sizeMapLengthField="4U">
    <#elseif someipTransformationProps.sizeOfArrayLengthField == 0>
        <#assign sizeArrayLengthField="0U">
        <#assign sizeVectorLengthField="4U">
        <#assign sizeMapLengthField="4U">
    <#elseif someipTransformationProps.sizeOfArrayLengthField == 1>
        <#assign sizeArrayLengthField="1U">
        <#assign sizeVectorLengthField="1U">
        <#assign sizeMapLengthField="1U">
    <#elseif someipTransformationProps.sizeOfArrayLengthField == 2>
        <#assign sizeArrayLengthField="2U">
        <#assign sizeVectorLengthField="2U">
        <#assign sizeMapLengthField="2U">
    <#elseif someipTransformationProps.sizeOfArrayLengthField == 4>
        <#assign sizeArrayLengthField="4U">
        <#assign sizeVectorLengthField="4U">
        <#assign sizeMapLengthField="4U">
    </#if>
    
<#--  SWS_VRTE_TOOLING_APSOMEIP_PROPS_STOP_CON  -->
    <#if someipTransformationProps.sizeOfStructLengthField == 0>
        <#assign sizeStructLengthField="0U">
    <#elseif someipTransformationProps.sizeOfStructLengthField == 1>
        <#assign sizeStructLengthField="1U">
    <#elseif someipTransformationProps.sizeOfStructLengthField == 2>
        <#assign sizeStructLengthField="2U">
    <#elseif someipTransformationProps.sizeOfStructLengthField == 4>
        <#assign sizeStructLengthField="4U">
    </#if>
    
<#--  SWS_VRTE_TOOLING_APSOMEIP_PROPS_STOP_CON  -->
    <#if someipTransformationProps.sizeOfUnionLengthField == 1>
        <#assign sizeUnionLengthField="1U">
    <#elseif someipTransformationProps.sizeOfUnionLengthField == 2>
        <#assign sizeUnionLengthField="2U">
    <#elseif someipTransformationProps.sizeOfUnionLengthField == 4 || someipTransformationProps.sizeOfUnionLengthField == 0>
        <#assign sizeUnionLengthField="4U">
    </#if>
    
<#--  SWS_VRTE_TOOLING_APSOMEIP_PROPS_STOP_CON  -->
    <#if someipTransformationProps.sizeOfUnionTypeSelectorField == 1 || someipTransformationProps.sizeOfUnionTypeSelectorField == 0>
        <#assign sizeUnionTypeSelectorField="1U">
    <#elseif someipTransformationProps.sizeOfUnionTypeSelectorField == 2>
        <#assign sizeUnionTypeSelectorField="2U">
    <#elseif someipTransformationProps.sizeOfUnionTypeSelectorField == 4>
        <#assign sizeUnionTypeSelectorField="4U">
    </#if>

    <#-- For implementation details and rationale, see the technical spec 'TPS_MANI_01186' (available in the AUTOSAR repository),
         particularly section 3.18.3.2. Refer to this document before modifying the expression logic. -->
    <#assign isDynamicLengthFieldSize = someipTransformationProps.isDynamicLengthFieldSize!false/>
    
<#else>
    <#assign sizeStringLengthField="4U">
    <#assign sizeArrayLengthField="4U">
    <#assign sizeVectorLengthField="4U">
    <#assign sizeMapLengthField="4U">
    <#assign sizeStructLengthField="0U">
    <#assign sizeUnionLengthField="4U">
    <#assign sizeUnionTypeSelectorField="1U">
    <#assign isDynamicLengthFieldSize=false />
</#if>

<#--  SWS_VRTE_TOOLING_APSOMEIP_PROPS_STOP_CON  -->
<#if someipTransformationProps??>
    <#if someipTransformationProps.byteOrder??>
        <#if someipTransformationProps.byteOrder == "MOST-SIGNIFICANT-BYTE-FIRST">
            <#assign byteOrder="::com::serializer::ByteOrder::kBigEndian">
        <#elseif someipTransformationProps.byteOrder == "MOST-SIGNIFICANT-BYTE-LAST">
            <#assign byteOrder="::com::serializer::ByteOrder::kLittleEndian">
        <#elseif someipTransformationProps.byteOrder == "OPAQUE">
            <#assign byteOrder="::com::serializer::ByteOrder::kOpaque">
        </#if>
    <#else>
        <#assign byteOrder="::com::serializer::ByteOrder::kBigEndian">
    </#if>
<#else>
    <#assign byteOrder="::com::serializer::ByteOrder::kBigEndian">
</#if>

#ifndef UNIT_TESTING
// It is not specified in SWS_CM what is the default value. It is assumed to be 4.
// Also, it is not specified what to do if the sizeOfUnionLengthField is 0

// In the SWS_CM it is mentioned that this value can be 0, 1, 2 or 4, but it is not 
// mentioned based on what transformation props setting
// There is also a desyncronization between SWS_CM and SOMEIP protocol. In the SOMEIP 
// protocol the type selector field can have the values 1, 2 or 4.
// clang-format off
// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "This variable is required when using a parameter of type Variant.", true)
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
static constexpr uint8_t sizeUnionTypeField{${sizeUnionTypeSelectorField}};
// clang-format on
static constexpr ::com::serializer::SerializerSettings settings{
    ${byteOrder},
    ${sizeStringLengthField},
    ${sizeArrayLengthField},
    ${sizeVectorLengthField},
    ${sizeMapLengthField},
    ${sizeStructLengthField},
    ${sizeUnionLengthField},
    ${isDynamicLengthFieldSize?c}};
#else
// clang-format off
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
static uint8_t sizeUnionTypeField{${sizeUnionTypeSelectorField}};
// clang-format on
static ::com::serializer::SerializerSettings settings{
    ${byteOrder},
    ${sizeStringLengthField},
    ${sizeArrayLengthField},
    ${sizeVectorLengthField},
    ${sizeMapLengthField},
    ${sizeStructLengthField},
    ${sizeUnionLengthField},
    ${isDynamicLengthFieldSize?c}};
#endif
</#macro>

<#macro defineSkeletonComponents>
<#assign components = []>
<#if events?has_content>
  <#list events as event>
    <#assign components = components + ["this->" + event.shortName]>
  </#list>
</#if>
<#if methods?has_content>
  <#list methods as method>
    <#assign components = components + ["this->executerInstance" + method.shortName]>
  </#list>
</#if>
<#if fields?has_content>
  <#list fields as field>
    <#assign components = components + ["this->" + field.shortName]>
  </#list>
</#if>
</#macro>

<#macro defineProxyComponents>
<#assign components = []>
<#if events?has_content>
  <#list events as event>
    <#assign components = components + ["this->" + event.shortName]>
  </#list>
</#if>
<#if methods?has_content>
  <#list methods as method>
    <#assign components = components + ["this->" + method.shortName]>
  </#list>
</#if>
<#if fields?has_content>
  <#list fields as field>
    <#assign components = components + ["this->" + field.shortName]>
  </#list>
</#if>
</#macro>

<#-- Function to get a sequence of referenced ApApplicationErrors via possibleApErrors and possibleApErrorSets.
     Redundant references are resolved. In case there is no referenced error it returns an empty sequence. -->
<#function getKnownApplicationErrors method>
    <#assign knownApErrors = [] />
    <#if method.possibleApErrors?has_content>
        <#-- No check for redundant references needed because they are already removed by vrte_fs -->
        <#assign knownApErrors = knownApErrors + method.possibleApErrors />
    </#if>
    <#if method.possibleApErrorSets?has_content>
        <#list method.possibleApErrorSets as possibleApErrorSet>
            <#list possibleApErrorSet.apApplicationErrors as apApplicationError>
                <#if knownApErrors?seq_contains(apApplicationError)>
                <#else>
                    <#assign knownApErrors = knownApErrors + [apApplicationError] />
                </#if>
            </#list>
        </#list>
    </#if>
    <#return knownApErrors>
</#function>

<#-- Ensure chunk size is sufficient for a given method and given minimum size -->
<#function ensureSufficientChunkSize method size>
    <#assign serializationSize = getAdminDataValue(method, "size", 10240) />
    <#if method.possibleApErrors?has_content || method.possibleApErrorSets?has_content>
        <#if serializationSize?number < size>
            <#assign serializationSize = "${size}" />
        </#if>
    </#if>
    <#return serializationSize>
</#function>

<#--  This is a helper function to determine in getType whether its an ENUM or BITFIELD.  -->
<#function getTypeReferenceType type >
    <#if type.swDataDefProps?has_content>
    <#--  SWS_VRTE_TOOLING_ENUM_STOP_CON  -->
        <#assign swdatadefpropsvariants = type.swDataDefProps.getSwDataDefPropsVariants()>
        <#if swdatadefpropsvariants?has_content && swdatadefpropsvariants?size == 1>
            <#assign swdatadefpropsconditional = swdatadefpropsvariants[0]>
            <#if swdatadefpropsconditional.getCompuMethod()?has_content>
                <#assign compuMethodCategory = swdatadefpropsconditional.getCompuMethod().category>
                <#if compuMethodCategory?has_content>
                    <#switch compuMethodCategory>
                        <#case "TEXTTABLE"><#return "ENUM"/><#break>
                        <#case "BITFIELD_TEXTTABLE"><#return "BITFIELD"/><#break>
                    </#switch> 
                </#if>
            </#if>
        </#if>
    </#if>
    <#return "OTHER"/>
</#function>

<#--  Return the implementation-datatype type.  -->
<#function getType type >
    <#--  Determine whether it is an ENUM or BITFIELD. At this position it is important to first evaluate for 
    ENUM or BITFIELD because otherwise we would follow the type.typeReference without evaluating the compuMethod. -->
    <#if type.category?has_content && type.category == "TYPE_REFERENCE">
        <#assign isBitfieldOrEnum = getTypeReferenceType(type)>
        <#if isBitfieldOrEnum == "BITFIELD" || isBitfieldOrEnum == "ENUM">
            <#return type>
        <#--  If the category is TYPE_REFERENCE but not of type ENUM or BITFIELD, recurse the typeReference.  -->
        <#elseif type.typeReference?has_content>
            <#return getType(type.typeReference) />
        </#if>
    <#--  Normal branch.  -->
    <#elseif type.typeReference?has_content>
        <#if type.category?has_content && type.category == "VALUE"> 
            <#return type>
        <#else>
            <#return getType(type.typeReference) />
        </#if>
    </#if>
    <#return type>
</#function>

<#function isPrimitiveType type>
    <#if type.category == "VALUE">
        <#return true>
    <#elseif type.category == "TYPE_REFERENCE" && getTypeReferenceType(type) == "ENUM">
        <#return true>
    </#if>
    <#return false>
</#function>

<#function canTypeBeHandledByCpp type >
    <#local actualType = getType(type)>
    <#if isPrimitiveType(actualType) == true>
        <#return true>
    <#elseif actualType.category == "STRING">
        <#return true>
    <#elseif actualType.category == "ARRAY" || actualType.category == "VECTOR">
        <#local actualTemplateType = getType(actualType.templateArguments[0].templateType)>
        <#if isPrimitiveType(actualTemplateType) == true>
            <#return true>
        </#if>
    <#elseif actualType.category == "ASSOCIATIVE_MAP">
        <#local keyTemplateType = getType(actualType.templateArguments[0].templateType)>
        <#local valueTemplateType = getType(actualType.templateArguments[1].templateType)>
        <#if isPrimitiveType(keyTemplateType) == true && isPrimitiveType(valueTemplateType) == true>
            <#return true>
        </#if>
    </#if>
    <#return false>
</#function>

<#function getAdminDataValue element gid defaultValue >
    <#if (element.adminData.sdgs[0].sdgContentsType.sdgs)??>
        <#list element.adminData.sdgs[0].sdgContentsType.sdgs as sdg>
            <#if sdg.gid == gid>
                <#if (sdg.sdgContentsType.sds[0].value)??>
                    <#return sdg.sdgContentsType.sds[0].value />
                </#if>
            </#if>
        </#list>
    </#if>
    <#if (element.adminData.sdgs[0].sdgContentsType.sds)??>
        <#assign sds=element.adminData.sdgs[0].sdgContentsType.sds>
        <#list sds as sd>
            <#if sd.gid == gid>
                <#return sd.value />
            </#if>
        </#list>
    </#if>
    <#return defaultValue />
</#function>

<#function getRequiredServiceInstanceId instance>
    <#if (instance.requiredServiceInstanceId == "ALL") || (instance.requiredServiceInstanceId == "ANY")>
        <#return 65535 />
    <#else>
        <#return instance.requiredServiceInstanceId />
    </#if>
</#function>

<#function getS2SEventId eventName>
    <#list sipevents as sevent>
        <#if sevent.event.shortName == eventName>
            <#return sevent.eventId />
        </#if>
    </#list>
    <#return [] />
</#function>

<#function getS2SEventISingalNames s2s_eventMappings instanceId eventId>
    <#list s2s_eventMappings as mapping>
        <#if mapping.instance_id == "${instanceId}" && mapping.event_id == eventId>
            <#return mapping.i_signal_names />
        </#if>
    </#list>
    <#return [] />
</#function>

<#function getS2SEventISingalGroupNames s2s_eventMappings instanceId eventId>
    <#list s2s_eventMappings as mapping>
        <#if mapping.instance_id == "${instanceId}" && mapping.event_id == eventId>
            <#return mapping.i_signal_group_names />
        </#if>
    </#list>
    <#return [] />
</#function>

<#function iSignalNamesContainsSignal signalNameList signalName>
    <#list signalNameList as signalEntry>
        <#if signalEntry.name == signalName>
            <#return true/>
        </#if>
    </#list>
    <#return false/>
</#function>

<#function iSignalGroupNamesContainsSignal signalGroupNameList signalGroupName>
    <#list signalGroupNameList as signalGroupEntry>
        <#if signalGroupEntry.name == signalGroupName>
            <#return true/>
        </#if>
    </#list>
    <#return false/>
</#function>

<#macro generateS2SMappings>
<#assign s2s_eventMappings = [] />
<#assign s2s_eventSignalGroupMappings = [] />

<#if eventMappings?has_content>
    <#list eventMappings as mapping>
        <#if (mapping.getServiceInstanceToSignalMapping().getServiceInstance().getRequiredServiceInstanceId())?has_content>
            <#assign instanceId = getRequiredServiceInstanceId(mapping.getServiceInstanceToSignalMapping().getServiceInstance()) />
        <#else>
            <#-- No check for the existence of the serviceInstanceId needed because according to constr_3287 the ProvidedSomeipServiceInstance shall always define an instanceId -->
            <#assign instanceId = mapping.getServiceInstanceToSignalMapping().getServiceInstance().getServiceInstanceId() />
        </#if>
        <#if (mapping.getDataPrototypeInServiceInterfaceRef().getDataPrototype())?has_content>
            <#assign eventId = getS2SEventId(mapping.getDataPrototypeInServiceInterfaceRef().getDataPrototype().targetDataPrototype.shortName) />
            <#assign eventStructMember = "" />
        <#elseif (mapping.getDataPrototypeInServiceInterfaceRef().getElementInImplDatatype())?has_content>
            <#assign eventId = getS2SEventId(mapping.getDataPrototypeInServiceInterfaceRef().getElementInImplDatatype().rootDataPrototype.shortName) />
            <#assign eventStructMember = "" />
            <#if (mapping.getDataPrototypeInServiceInterfaceRef().getElementInImplDatatype().getContextDataPrototypes())?has_content>
                <#list mapping.getDataPrototypeInServiceInterfaceRef().getElementInImplDatatype().getContextDataPrototypes() as context>
                    <#assign eventStructMember +=  ".${context.shortName}" />
                </#list>
            </#if>
            <#assign eventStructMember += ".${mapping.getDataPrototypeInServiceInterfaceRef().getElementInImplDatatype().targetDataPrototype.shortName}"/>
        <#else>
            <#-- TODO: Remove this condition once https://dev.azure.com/bosch-denso-common/VRTE-Adaptive/_workitems/edit/73675 is closed and rolled out -->
            <#stop "DataPrototypeInServiceInterfaceRef dosent have any childs for one of the event mapping!">
        </#if>
        <#assign currentEventISignalNames = getS2SEventISingalNames(s2s_eventMappings, instanceId, eventId) />
        <#assign currentEventISignalGroupNames = getS2SEventISingalGroupNames(s2s_eventSignalGroupMappings, instanceId, eventId) />
        <#if (mapping.getISignalTriggering().getISignal())?has_content>
            <#assign signalName = mapping.getISignalTriggering().getISignal().shortName />
            <#if currentEventISignalNames?has_content>
                <#if iSignalNamesContainsSignal(currentEventISignalNames, signalName) == false>
                    <#assign tmpList = [] />
                    <#list s2s_eventMappings as entry>
                        <#if !(entry.instance_id == "${instanceId}" && entry.event_id == eventId)>
                            <#assign tmpList += [ entry ] />
                        </#if>
                    </#list>
                    <#assign tmpList += [ { "instance_id" : "${instanceId}", "event_id" : eventId, "i_signal_names" : currentEventISignalNames + [ { "eventAssociatedMember" : eventStructMember, "name" : signalName } ], "i_signal_group_names" : currentEventISignalGroupNames } ] />
                    <#assign s2s_eventMappings = tmpList />
                </#if>
            <#else>
                <#assign s2s_eventMappings += [ { "instance_id" : "${instanceId}", "event_id": eventId, "i_signal_names" : [ { "eventAssociatedMember" : eventStructMember, "name" : signalName } ], "i_signal_group_names" : currentEventISignalGroupNames } ] />
            </#if>
        <#elseif (mapping.getISignalTriggering().getISignalGroup())?has_content>
            <#assign signalGroupName = mapping.getISignalTriggering().getISignalGroup().shortName />
            <#if currentEventISignalGroupNames?has_content>
                <#if iSignalGroupNamesContainsSignal(currentEventISignalGroupNames, signalGroupName) == false>
                    <#assign tmpList = [] />
                    <#list s2s_eventSignalGroupMappings as entry>
                        <#if !(entry.instance_id == "${instanceId}" && entry.event_id == eventId)>
                            <#assign tmpList += [ entry ] />
                        </#if>
                    </#list>
                    <#assign tmpList += [ { "instance_id" : "${instanceId}", "event_id" : eventId, "i_signal_names" : currentEventISignalNames, "i_signal_group_names" : currentEventISignalGroupNames + [ { "name" : signalGroupName } ] } ] />
                    <#assign s2s_eventSignalGroupMappings = tmpList />
                </#if>
            <#else>
                <#assign s2s_eventSignalGroupMappings += [ { "instance_id" : "${instanceId}", "event_id": eventId, "i_signal_names" : currentEventISignalNames, "i_signal_group_names" : [ { "name" : signalGroupName } ] } ] />
            </#if>
        </#if>
    </#list>
</#if>

<#-- Structure of the s2s ftl mappings
<#assign s2s_eventMappings=[
{"instance_id" : 19, "event_id": 1, "i_signal_names" : [ { "eventAssociatedMember" : "", "name" : "Signal1" } ], "i_signal_group_names" : "SignalGroup1"},
{"instance_id" : 19, "event_id": 2, "i_signal_names" : [ { "eventAssociatedMember" : "", "name" : "Signal2" } ]},
{"instance_id" : 19, "event_id": 3, "i_signal_names" : [ { "eventAssociatedMember" : ".Data1", "name" : "Signal3" },
                                                         { "eventAssociatedMember" : ".Data2", "name" : "Signal4" }]}
]>
-->
</#macro>

<#macro AddCoutLogwithFileLineFunction Level Descripton="">
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[${Level}] - ${Descripton}"<< std::endl;
            <#--std::cout << "File \"" << __FILE__ << "\"," << " Line " << __LINE__ << "\n";                              -->
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
</#macro>

<#-- RRMethod or FFMethod? -->
<#function isFireAndForgetMethod method> 
    <#if method.fireAndForget?has_content> 
        <#return method.fireAndForget> 
    </#if> 
    <#return false> 
</#function>

<#-- get list of method arguments -->
<#function getMethodArgs method argType>
    <#assign argList = []>
    <#list method.arguments as argument>
        <#if argument.direction == argType>
            <#assign argList += [ argument ] />
        </#if>
    </#list>
    <#return argList>
</#function>

<#function getArgTypes args>
    <#assign types = []>
    <#list args as arg>
        <#assign type><@fulltype arg.type/></#assign>
        <#assign types += [ type ] />
    </#list>
    <#return types>
</#function>

<#function getRequestSerializationSize method>    
    <#assign ff = isFireAndForgetMethod(method) />
    <#assign inArgs = getMethodArgs(method, "IN") />
    <#assign requestSerializationSize = ensureSufficientChunkSize(method, 24) />
    <#if ff>
        <#if inArgs?has_content == false>
            <#assign requestSerializationSize = 0 />
        </#if>
    </#if>    
    <#return requestSerializationSize>
</#function>

<#function getResponseSerializationSize method>    
    <#assign ff = isFireAndForgetMethod(method) />
    <#assign outArgs = getMethodArgs(method, "OUT") />
    <#if ff>
            <#assign responseSerializationSize = 0 />
    <#else>
        <#if outArgs?has_content == true>
            <#assign responseSerializationSize = ensureSufficientChunkSize(method, 24) />
        <#else>
            <#assign responseSerializationSize = 32 />
        </#if>
    </#if>    
    <#return responseSerializationSize>
</#function>

<#--
  isTLVEnabled Function:

  This function determines if a struct datatype is TLV-enabled (i.e., its members have a tag) based on the
  available data definition maps. It assumes that tlvStructCppDataDefinitionMap exists. It searches for
  the provided CppImplementationDataTypeElement as the search key. If the element is found, the struct is
  considered TLV-enabled.

  Parameters:
    - structName: The struct datatype name to use as a search key.
-->
<#function isTlvEnabled structName>
    <#local isEnabled = false>

    <#-- This if condition is used for backward compatibility with old version of the APIs -->
    <#if tlvDataDefinitionMap?? && !(tlvStructCppDataDefinitionMap??)>
        <#local isEnabled = tlvDataDefinitionMap?keys?seq_contains(structName)>
    <#-- This condition is for newer versions of the tool APIs -->
    <#elseif tlvStructCppDataDefinitionMap??>
        <#list tlvStructCppDataDefinitionMap as cppImplDataTypeElement, tlvDataId>
            <#if cppImplDataTypeElement.eContainer().shortName == structName>
                <#local isEnabled = true>
                <#break>
            </#if>
        </#list>
    </#if>
    <#return isEnabled>
</#function>

<#--
  findTlvStructDataId Function:

  This function is used to find the TLV struct data ID based on the struct and member names.
  It supports backwards compatibility with old versions of the APIs.

  Parameters:
    - struct: The TLV struct object.
    - member: The TLV member object.

    Returns a The TLV data ID if found, -1 otherwise.
 -->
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

<#--
  computeSerializationSizeCall Function:

  Constructs a code snippet for computing the serialized size of a given subelement.
  This function does not perform serialization but prepares the code required to
  calculate the size for buffer allocation purposes.

  Parameters:
    - subelementName: The name or expression representing the subelement whose size is to be computed.
    - isCppHandled: Boolean indicating whether the size computation is handled by C++ library functions.
    - isStruct: Boolean indicating whether the subelement is a structure with a custom size computation function.

  Returns a string representing the code to compute the serialized size of the subelement.
  The returned code snippet will vary depending on whether the subelement is handled by C++,
  is a structure, or requires a default size computation call.
-->
<#function computeSerializationSizeCall subelementName isCppHandled isStruct>
    <#if isCppHandled>
        <#return "::com::serializer::computeSerializedSize(" + subelementName + ", settings, lengthFieldSize, true);">
    <#elseif isStruct>
        <#return "computeSerializedSize(&(" + subelementName + "), lengthFieldSize, true);">
    <#else>
        <#return "computeSerializedSize(&(" + subelementName + "), lengthFieldSize);">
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
    - hasTlvArgs: Boolean indicating whether the subelement serialization functions have an argument indicating TLV serialization.
    - tlvDataId: The TLV Data ID associated with the subelement, used for creating the TLV tag.
    - wireTypeFunc: A function or expression that computes the wire type for the subelement.
-->
<#macro serializeStructElement subelementName isOptional isCppHandled hasTlvArgs tlvDataId wireTypeFunc>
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
            length = ::com::serializer::computeSerializedSize(${dereference}, settings, lengthFieldSize, true);
        <#elseif hasTlvArgs>
            length = computeSerializedSize(&(${dereference}), lengthFieldSize, true);
        <#else>
            length = computeSerializedSize(&(${dereference}), lengthFieldSize);
        </#if>
            // clang-format off
            // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t. 
            if ((total_written + length + tlvTagLength) > maxsize)
            // clang-format on
            {
                return false;
            }
            wireType = ${wireTypeFunc}(settings, lengthFieldSize);

            // Rationale for the Coverity comments (m5-0-15) below:
            // The use of STL iterators and operations would eliminate the warning;
            // however, they result in suboptimal performance for the current use case.
            
            // clang-format off
            // coverity[autosar_cpp14_m5_0_15_violation] Pointer arithmetic is used for performance reasons. Refer to the rationale above.
            if (!::com::serializer::writeTag(targetbuffer + total_written, wireType, ${tlvDataId}U))
            {
                return false;
            }
            // clang-format off
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
            total_written += tlvTagLength;
            // clang-format on
            // clang-format off
            // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
            if ((length + total_written) > maxsize)
            // clang-format on
            {
                return false;
            }
        <#if isCppHandled>
            // clang-format off
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if (!::com::serializer::serialize(${dereference}, &targetbuffer[total_written], length, settings, true))
            // clang-format on
        <#elseif hasTlvArgs>
            // clang-format off
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if (!serialize(&targetbuffer[total_written], length, &(${dereference}), true))
            // clang-format on
        <#else>
            // clang-format off
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if (!serialize(&targetbuffer[total_written], length, &(${dereference})))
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
</#macro>
