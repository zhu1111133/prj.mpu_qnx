
<#-- This is a helper macro to generate the type + it's namespace -->

<#assign fullInterfaceName><#list namespaceList as namespace>${namespace.symbol}.</#list>${name}</#assign>

<#macro fulltype input><@compress single_line=true>
    ${im.cppTypeName(input)}
</@compress></#macro>

<#-- Helper macro to declare component transformation props -->
<#macro generateSerializerComponentVariables componentName transformationProps>
    <#--  SWS_VRTE_TOOLING_APSOMEIP_PROPS_STOP_CON  -->
    <#if !transformationProps.isSetSizeOfArrayLengthField()>
        <#assign sizeArrayLengthField="4U">
        <#assign sizeVectorLengthField="4U">
        <#assign sizeMapLengthField="4U">
    <#elseif transformationProps.sizeOfArrayLengthField == 0>
        <#assign sizeArrayLengthField="0U">
        <#assign sizeVectorLengthField="4U">
        <#assign sizeMapLengthField="4U">
    <#elseif transformationProps.sizeOfArrayLengthField == 1>
        <#assign sizeArrayLengthField="1U">
        <#assign sizeVectorLengthField="1U">
        <#assign sizeMapLengthField="1U">
    <#elseif transformationProps.sizeOfArrayLengthField == 2>
        <#assign sizeArrayLengthField="2U">
        <#assign sizeVectorLengthField="2U">
        <#assign sizeMapLengthField="2U">
    <#elseif transformationProps.sizeOfArrayLengthField == 4>
        <#assign sizeArrayLengthField="4U">
        <#assign sizeVectorLengthField="4U">
        <#assign sizeMapLengthField="4U">
    </#if>
    <#--  SWS_VRTE_TOOLING_APSOMEIP_PROPS_STOP_CON  -->
    <#if transformationProps.sizeOfStringLengthField == 1>
        <#assign sizeStringLengthField="1U">
    <#elseif transformationProps.sizeOfStringLengthField == 2>
        <#assign sizeStringLengthField="2U">
    <#elseif transformationProps.sizeOfStringLengthField == 4 || transformationProps.sizeOfStringLengthField == 0>
        <#assign sizeStringLengthField="4U">
    </#if>
    <#--  SWS_VRTE_TOOLING_APSOMEIP_PROPS_STOP_CON  -->
    <#if transformationProps.sizeOfStructLengthField == 0>
        <#assign sizeStructLengthField="0U">
    <#elseif transformationProps.sizeOfStructLengthField == 1>
        <#assign sizeStructLengthField="1U">
    <#elseif transformationProps.sizeOfStructLengthField == 2>
        <#assign sizeStructLengthField="2U">
    <#elseif transformationProps.sizeOfStructLengthField == 4>
        <#assign sizeStructLengthField="4U">
    </#if>
    <#--  SWS_VRTE_TOOLING_APSOMEIP_PROPS_STOP_CON  -->
    <#if transformationProps.sizeOfUnionLengthField == 1>
        <#assign sizeUnionLengthField="1U">
    <#elseif transformationProps.sizeOfUnionLengthField == 2>
        <#assign sizeUnionLengthField="2U">
    <#elseif transformationProps.sizeOfUnionLengthField == 4 || transformationProps.sizeOfUnionLengthField == 0>
        <#assign sizeUnionLengthField="4U">
    </#if>
    <#--  SWS_VRTE_TOOLING_APSOMEIP_PROPS_STOP_CON  -->
    <#if transformationProps.sizeOfUnionTypeSelectorField == 1 || transformationProps.sizeOfUnionTypeSelectorField == 0>
        <#assign sizeUnionTypeSelectorField="1U">
    <#elseif transformationProps.sizeOfUnionTypeSelectorField == 2>
        <#assign sizeUnionTypeSelectorField="2U">
    <#elseif transformationProps.sizeOfUnionTypeSelectorField == 4>
        <#assign sizeUnionTypeSelectorField="4U">
    </#if>
    <#-- For implementation details and rationale, see the technical spec 'TPS_MANI_01186' (available in the AUTOSAR repository),
        particularly section 3.18.3.2. Refer to this document before modifying the expression logic. -->
    <#assign isDynamicLengthFieldSize = transformationProps.isDynamicLengthFieldSize!false/>
    <#--  SWS_VRTE_TOOLING_APSOMEIP_PROPS_STOP_CON  -->
    <#if transformationProps.byteOrder??>
        <#if transformationProps.byteOrder == "MOST-SIGNIFICANT-BYTE-FIRST">
            <#assign byteOrder="::com::serializer::ByteOrder::kBigEndian">
        <#elseif transformationProps.byteOrder == "MOST-SIGNIFICANT-BYTE-LAST">
            <#assign byteOrder="::com::serializer::ByteOrder::kLittleEndian">
        <#elseif transformationProps.byteOrder == "OPAQUE">
            <#assign byteOrder="::com::serializer::ByteOrder::kOpaque">
        </#if>
    <#else>
        <#assign byteOrder="::com::serializer::ByteOrder::kBigEndian">
    </#if>

// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "Variable used for possible creation of interface components.", true)
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] Variable used for possible creation of interface components.
static constexpr uint8_t sizeUnionTypeField_${componentName}{${sizeUnionTypeSelectorField}};
// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "Variable used for possible creation of interface components.", true)
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] Variable used for possible creation of interface components.
static constexpr ::com::serializer::SerializerSettings someipSettings_${componentName} {
    ${byteOrder},
    ${sizeStringLengthField},
    ${sizeArrayLengthField},
    ${sizeVectorLengthField},
    ${sizeMapLengthField},
    ${sizeStructLengthField},
    ${sizeUnionLengthField},
    ${isDynamicLengthFieldSize?c}};
</#macro>

<#-- This is a helper macro to generate the serializer global variables -->
<#macro generateSerializerGlobalVariables>
<@defineSomeipTransformationPropsComponents />
<#if events_with_TransformationProps??>
    <#list events_with_TransformationProps as event, transformationProps>
        <#if event?? && transformationProps??>
            <@generateSerializerComponentVariables event.shortName transformationProps/>
        </#if>
    </#list>
</#if>
<#if methods_with_TransformationProps??>
    <#list methods_with_TransformationProps as method, transformationPropsMap>
        <#if method?? && transformationPropsMap??>
            <#list transformationPropsMap as type, transformationProps>
                <#if transformationProps??>
                    <@generateSerializerComponentVariables method.shortName+"_"+type transformationProps/>
                </#if>
            </#list>
        </#if>
    </#list>
<#if fields_with_TransformationProps??>
</#if>
    <#list fields_with_TransformationProps as field, transformationProps>
        <#if field?? && transformationProps??>
            <@generateSerializerComponentVariables field.shortName transformationProps/>
        </#if>
    </#list>
</#if>
// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "Variable used for possible creation of interface components.", true)
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] Variable used for possible creation of interface components.
static constexpr uint8_t sizeUnionTypeField{1U};
// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "Variable used for possible creation of interface components.", true)
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] Variable used for possible creation of interface components.
static constexpr ::com::serializer::SerializerSettings someipSettings {
    ::com::serializer::ByteOrder::kBigEndian,
    4U,
    4U,
    4U,
    4U,
    0U,
    4U,
    false};

// Note: For TLV-enabled IPC deployments where struct data types are used, the value of the size of the struct length
// field will be overwritten to 4 bytes. This is done to include a length field for handling optional members,
// simplifying the implementation by using a 4-byte length field for all TLV-structs. Even though the value is set to 0
// here, it will be modified during runtime if the conditions for TLV serialization are met.
// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "Variable used for possible creation of interface components.", true)
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] Variable used for possible creation of interface components.
static constexpr ::com::serializer::SerializerSettings ipcSettings {
    ::com::serializer::ByteOrder::kOpaque,
    4U,
    0U,
    4U,
    4U,
    0U,
    4U,
    false};
</#macro>

<#macro defineSomeipTransformationPropsComponents>
<#assign componentsWithSomeipTransformationProps = []>
<#if events_with_TransformationProps??>
    <#list events_with_TransformationProps as event, transformationProps>
        <#if event?? && transformationProps??>
            <#assign componentsWithSomeipTransformationProps = componentsWithSomeipTransformationProps + [event.shortName]>
        </#if>
    </#list>
</#if>
<#if methods_with_TransformationProps??>
    <#list methods_with_TransformationProps as method, transformationPropsMap>
        <#if method?? && transformationPropsMap??>
            <#list transformationPropsMap as type, transformationProps>
                <#if transformationProps??>
                    <#assign componentsWithSomeipTransformationProps = componentsWithSomeipTransformationProps + [method.shortName+"_"+type]>
                </#if>
            </#list>
        </#if>
    </#list>
</#if>
<#if fields_with_TransformationProps??>
    <#list fields_with_TransformationProps as field, transformationProps>
        <#if field?? && transformationProps??>
            <#assign componentsWithSomeipTransformationProps = componentsWithSomeipTransformationProps + [field.shortName]>
        </#if>
    </#list>
</#if>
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
                        <#--
                        /**********************************************************************/
                        /** THIS SECTION IS COMMENTED OUT BECAUSE BITFIELDS ARE NOT SUPPORTED.*/
                        /**********************************************************************/
                        <#case "BITFIELD_TEXTTABLE"><#return "BITFIELD"/><#break>
                        -->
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
            <#--  SWS_VRTE_TOOLING_VALIDATIONCONSTRAINTS_SRVINST_SIGNAL_MAPPING  -->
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
    <#if tlvStructCppDataDefinitionMap??>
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
  findTlvStructMemberDataId Function:

  This function is used to find the TLV struct's member data ID based on the struct and member names.

  Parameters:
    - struct: The TLV struct object.
    - member: The TLV member object.

    Returns a The TLV data ID if found, -1 otherwise.
 -->
<#function findTlvStructMemberDataId struct member>
    <#if tlvStructCppDataDefinitionMap??>
        <#list tlvStructCppDataDefinitionMap as StructElement, TlvDataId>
            <#if member.equals(StructElement)>
                <#return TlvDataId>
            </#if>
        </#list>
    </#if>
    <#return -1>
</#function>

<#--
  findTlvMethodArgumentDataId Function:

  This function is used to find the method's argument data ID based on the method and argument names.

  Parameters:
    - methodName: The name of the method for which the Data ID needs to be found.
    - argumentName: The name of the method's argument.

  Returns the TLV Data ID if found, -1 otherwise.
-->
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

<#--
  countTlvMethodOutArgs Function:

  This function is used to count all the output arguments with a TLV Data ID for a particular method.

  Parameters:
    - method: The method for which the number of argument with Data ID needs to be found.

  Returns the number of arguments with valid TLV Data ID.
-->
<#function countTlvMethodOutArgs method>
    <#local argumentCount = 0>
    <#if tlvMethodArgsDataDefinitionMap?? && method.arguments?size gt 0>
        <#assign argumentDataMap = tlvMethodArgsDataDefinitionMap[method.shortName]>
        <#if argumentDataMap??>
            <#list method.arguments as argument>
                <#if argument.direction == "OUT" || argument.direction == "INOUT">
                    <#local tlvDataId = argumentDataMap[argument.shortName]>
                    <#if tlvDataId?is_number && tlvDataId gte 0>
                        <#local argumentCount = argumentCount + 1>
                    </#if>
                </#if>
            </#list>
        </#if>
    </#if>
    <#return argumentCount>
</#function>

<#function componentHasSomeipTransformationProps componentName>
    <#list componentsWithSomeipTransformationProps as name>
        <#if name == componentName>
            <#return true/>
        </#if>
    </#list>
    <#return false/>
</#function>

<#function getComponentSizeUnionTypeField componentName>
    <#if componentHasSomeipTransformationProps(componentName) == true>
        <#return "sizeUnionTypeField_${componentName}"/>
    </#if>
    <#return "sizeUnionTypeField"/>
</#function>

<#function getSerializerComponentSettings iname componentName deploymentType>
    <#if deploymentType == "SOMEIP">
        <#if componentHasSomeipTransformationProps(componentName) == true>
            <#return "${iname?lower_case}_SD::someipSettings_${componentName}"/>
        <#else>
            <#return "${iname?lower_case}_SD::someipSettings"/>
        </#if>
    <#else>
        <#return "${iname?lower_case}_SD::ipcSettings"/>
    </#if>
</#function>

<#macro generateSerializerComponentSettings iname componentName deploymentType>
    <#if deploymentType == "SOMEIP" && componentHasSomeipTransformationProps(componentName) == false>
        Logger::GetInstance().LogWarn() << "No SomeipTransformationProp mapped to "
                                           "${iname}::${componentName}, "
                                           "default settings will be used!";
    </#if>
    <#assign settings = getSerializerComponentSettings(name, componentName, deploymentType) />
</#macro>
