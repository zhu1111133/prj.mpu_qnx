
<#--------------------------Hints----------------------------------------------------------------------->
<#--     <#list event.type.namespaces as symbol>${symbol.symbol}::</#list>-->
<#---->
<#---->
<#---->
<#--------------------------ara::core types-------- ---------------------------------------------------->
<#macro TYPE_araCoreVector>ara::core::Vector</#macro>
<#macro TYPE_araCoreVariant>ara::core::Variant</#macro>
<#macro TYPE_araCoreMap>ara::core::Map</#macro>

<#macro fulltype input><@compress single_line=true>
    <#list input.namespaces as symbol>${symbol.symbol?lower_case}::</#list>${input.shortName}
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
                            <#stop "serializer could not extract type from ${input.shortname}">
                        </#if>
                    </@compress></#macro>
                <#macro getValueType input><@compress single_line=true>
                    <#assign intValueType><@getValueTypeLoop input/></#assign>
                    <#assign locType><@checkdefaultBasetype intValueType/></#assign>
                    <#if locType?contains("Userdefined")>
                        <#stop "typedef in typdefs are currently not supported">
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
                        <#stop "serializer could not extract type from ${input.shortname}">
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
                            <#else><#stop "templateType is not Array or Vector"></#if>
                        <#elseif input.type.templateArguments?has_content>  
                            <#list input.type.templateArguments as templateArgument>${templateArgument.templateType.category}</#list>
                        <#else><#stop "templatetype reference missing"></#if>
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
                        <#else><#stop "type reference missing or array type not supported"></#if>
                    </@compress></#macro> 
<#-- ARRAY_SIZE info -->
                    <#macro getARRAY_SIZE input><@compress single_line=true>
                        <#if input.typeReference?has_content>
                             ${input.typeReference.typeReference.arraySize.mixedText}
                        <#elseif input.type.arraySize?has_content>
                            ${input.type.arraySize.mixedText}
                        <#else><#stop "array size not found or array type not supported"></#if>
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

<#--  This is a helper macro to determine whether a type is valid and of type enum or bitfield.  -->
<#macro checkForEnum type>
    <#assign isBitfieldOrEnum = getTypeReferenceType(type)>
    <#if isBitfieldOrEnum == "BITFIELD">
        <#stop ", BITFIELDs ${type.shortName} are not supported.">
    <#elseif isBitfieldOrEnum == "ENUM">
        <#if !type.typeReference?has_content>
            <#stop ", ENUM ${type.shortName} must reference a basetype.">
        </#if>
    <#elseif isBitfieldOrEnum == "ERROR">
        <#stop ", Datatype ${type.shortName} Error: Detected ENUM or BITFIELD configuration which is not valid or not supported.">
    </#if>
</#macro>
<#--  This is a helper function to determine in getType whether its an ENUM or BITFIELD.  -->
<#function getTypeReferenceType type >
    <#if type.swDataDefProps?has_content>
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
                <#else>
                    <#--  compu method category not fetched correctly.  -->
                    <#return "ERROR">
                </#if>
            <#else>
                <#--  swdatadefpropsconditional.getCompuMethod() has no content.  -->
                <#return "ERROR"/>
            </#if>
        <#else>
            <#--  type.swDataDefProps.getSwDataDefPropsVariants() has no or more than 1 element.  -->
            <#return "ERROR"/>
        </#if>
    <#else>
        <#--  type.swDataDefProps has no child element.  -->
        <#return "ERROR"/>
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
        <#--  If the category is TYPE_REFERENCE but not of tpye ENUM or BITFIELD, recurse the typeReference.  -->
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

<#function usesHeapAllocation type >
    <#switch type.category>
        <#case "VALUE"><#return "false" /><#break>
        <#case "ARRAY"><#return "false" />#break>
        <#case "VECTOR"><#return "true" /><#break>
        <#case "STRING"><#return "true" /><#break>
        <#case "ASSOCIATIVE_MAP"><#return "true" /><#break>
        <#case "VARIANT"><#return "true" /><#break>
        <#case "STRUCTURE">
            <#list type.subElements as subElement>
                <#assign subElementUsesHeap = usesHeapAllocation(subElement.typeReference.typeReference)/>
                <#if subElementUsesHeap == "true">
                    <#return "true" />
                </#if>
            </#list>
            <#return "false" />
        <#break>
        <#default> # Analyse_Datatype - unsupported unknown type category "${type.category}" <#break>
    </#switch>
    <#return "false" />
</#function>

<#function getMaxSize element >
    <#if (element.adminData.sdgs[0].sdgContentsType.sdgs)??>
        <#list element.adminData.sdgs[0].sdgContentsType.sdgs as sdg>
            <#if sdg.gid == "size">
                <#if (sdg.sdgContentsType.sds[0].value)??>
                    <#return sdg.sdgContentsType.sds[0].value />
                </#if>
            </#if>
        </#list>
    </#if>
    <#if (element.adminData.sdgs[0].sdgContentsType.sds)??>
        <#assign sds=element.adminData.sdgs[0].sdgContentsType.sds>
        <#list sds as sd>
            <#if sd.gid == "size">
                <#return sd.value />
            </#if>
        </#list>
    </#if>
    <#return "10240"/>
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

<#function pduMappingContainsPdu pduMapping pdu>
    <#list pduMapping as mapping>
        <#if mapping.name == pdu>
            <#return true/>
        </#if>
    </#list>
    <#return false/>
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

<#function getData param=0>
    <#return param>
</#function>

<#function getStringData param="">
    <#return param>
</#function>

<#macro generateS2SMappings>
<#assign s2s_signalList = [] />
<#assign s2s_signalGroupList = [] />
<#assign s2s_PDUMappings = [] />
<#assign s2s_eventMappings = [] />
<#assign s2s_eventSignalGroupMappings = [] />
<#assign mappingList = [] />
<#assign comBasedTransformationList = [] />
<#assign e2eTransformationList = [] />
<#assign e2eTransformationISignalPropsList = [] />

<#if signalList?has_content>
    <#list signalList as signal>
        <#assign signalName= signal.shortName/>
        <#assign signalPolicy = signal.dataTypePolicy/>
        <#assign signalType = signal.getISignalType()/>
        <#assign signalLength = signal.length/>
        <#assign s2s_signalList += [ { "name" : signalName, "data_type_policy" : signalPolicy, "i_signal_type" : signalType, "length" : signalLength } ] />
    </#list>
</#if>

<#if signalGroupList?has_content>
    <#list signalGroupList as signalGroup>
        <#assign signalGroupName = signalGroup.shortName/>
        <#assign mappingList = [] />
        <#list signalGroup.getISignals() as signal>
            <#assign mappingList += [ {"name" : signal.shortName} ]/>
        </#list>

        <#-- Get transformer data for S2S E2E -->
        <#assign cnt = 0>
        <#if (signalGroup.getComBasedSignalGroupTransformations())?has_content>
            <#list signalGroup.getComBasedSignalGroupTransformations() as trans>
                <#assign dataTrans = trans.getDataTransformation()>
                <#list dataTrans.getTransformerChains() as transformer>
                    <#if (cnt == 0)>
                        <#if (transformer.bufferProperties.bufferComputation.compuScaleContents.compuRationalCoeffs.compuNumerator)?has_content>
                            <#assign t = transformer.bufferProperties.bufferComputation.compuScaleContents.compuRationalCoeffs.compuNumerator>
                            <#assign v_cnt = 0>
                            <#list t.vs as val>
                                <#if v_cnt == 0>
                                    <#assign comBasedTransformationList = [ {
                                                 "bufferSize" : getData(val.getMixedText())
                                                 } ]/>
                                    </#if>
                                <#assign v_cnt = v_cnt + 1>
                            </#list>
                        </#if>
                    </#if>
                    <#if (cnt == 1)>
                        <#list transformer.getTransformationDescriptions() as desc>
                            <#assign e2eTransformationList = [ {
                                         "clearFromValidToInvalid" : getData(desc.clearFromValidToInvalid?string('true', 'false')),
                                         "counterOffset"           : getData(desc.counterOffset),
                                         "crcOffset"               : getData(desc.crcOffset),
                                         "dataIdMode"              : getStringData(desc.dataIdMode),
                                         "dataIdNibbleOffset"      : getData(desc.dataIdNibbleOffset),
                                         "maxDeltaCounter"         : getData(desc.maxDeltaCounter),
                                         "maxErrorStateInit"       : getData(desc.maxErrorStateInit),
                                         "maxErrorStateInvalid"    : getData(desc.maxErrorStateInvalid),
                                         "maxErrorStateValid"      : getData(desc.maxErrorStateValid),
                                         "maxNoNewOrRepeatedData"  : getData(desc.maxNoNewOrRepeatedData),
                                         "minOkStateInit"          : getData(desc.minOkStateInit),
                                         "minOkStateInvalid"       : getData(desc.minOkStateInvalid),
                                         "minOkStateValid"         : getData(desc.minOkStateValid),
                                         "offset"                  : getData(desc.offset),
                                         "profileBehavior"         : getStringData(desc.profileBehavior),
                                         "profileName"             : getStringData(desc.profileName),
                                         "syncCounterInit"         : getData(desc.syncCounterInit),
                                         "upperHeaderBitsToShift"  : getData(desc.upperHeaderBitsToShift),
                                         "windowSizeInit"          : getData(desc.windowSizeInit),
                                         "windowSizeInvalid"       : getData(desc.windowSizeInvalid),
                                         "windowSizeValid"         : getData(desc.windowSizeValid)
                                         } ]/>
                        </#list>
                    </#if>
                <#assign cnt = cnt + 1>
                </#list>
            </#list>
        </#if>

        <#if (signalGroup.getTransformationISignalProps())?has_content>
            <#list signalGroup.getTransformationISignalProps() as props>
                <#if (props.getEndToEndTransformationISignalPropsVariants())?has_content>
                    <#list props.getEndToEndTransformationISignalPropsVariants() as vari>
                        <#assign dataIdList = []/>
                        <#list vari.getDataIds() as dataId>
                            <#assign dataIdList += [ dataId ]/>
                        </#list>
                        <#assign e2eTransformationISignalPropsList = [ {
                                     "dataId"        : getData(dataIdList),
                                     "dataLength"    : getData(vari.dataLength),
                                     "maxDataLength" : getData(vari.maxDataLength),
                                     "minDataLength" : getData(vari.minDataLength),
                                     "sourceId"      : getData(vari.sourceId)
                                     } ] />
                    </#list>
                </#if>
            </#list>
        </#if>

        <#assign signal_num_for_e2e_header = 0>
        <#list e2eTransformationList as e2e_trans>
            <#if e2e_trans.profileName == "PROFILE_04">
                <#assign signal_num_for_e2e_header = 4>
            <#elseif e2e_trans.profileName == "PROFILE_05">
                <#assign signal_num_for_e2e_header = 2>
            <#elseif e2e_trans.profileName == "PROFILE_06">
                <#assign signal_num_for_e2e_header = 3>
            <#elseif e2e_trans.profileName == "PROFILE_07">
                <#assign signal_num_for_e2e_header = 4>
            <#elseif e2e_trans.profileName == "PROFILE_11">
                <#if e2e_trans.dataIdMode == "LOWER-12-BIT">
                    <#assign signal_num_for_e2e_header = 3>
                <#else>
                    <#assign signal_num_for_e2e_header = 2>
                </#if>
            </#if>
        </#list>

        <#assign s2s_signalGroupList += [ { "name" : signalGroupName, "i_signal_names" : mappingList,
                                            "signal_num_for_e2e_header"     : signal_num_for_e2e_header,
                                            "comBasedTransformation"        : comBasedTransformationList,
                                            "e2eTransformation"             : e2eTransformationList,
                                            "e2eTransformationISignalProps" : e2eTransformationISignalPropsList
                                            } ]/>
    </#list>
</#if>

<#if pdumappings?has_content>
    <#list pdumappings as mapping>
        <#assign pduName = mapping.shortName/>
        <#if pduMappingContainsPdu(s2s_PDUMappings, pduName) == false>
            <#assign mappingList = [] />
            <#assign pduLength = mapping.length/>
            <#assign pduUnusedBitPattern = mapping.unusedBitPattern/>

            <#if (mapping.getISignalToPduMappings())?has_content>
                <#list mapping.getISignalToPduMappings() as pdu_mapping>
                    <#if (pdu_mapping.getISignal())?has_content>
                        <#assign signalName = pdu_mapping.getISignal().shortName/>
                        <#if iSignalNamesContainsSignal(s2s_signalList, signalName) == false>
                            <#assign signalPolicy = pdu_mapping.getISignal().dataTypePolicy/>
                            <#assign signalType = pdu_mapping.getISignal().getISignalType()/>
                            <#assign signalLength = pdu_mapping.getISignal().length/>
                            <#assign s2s_signalList += [ { "name" : signalName, "data_type_policy" : signalPolicy,
                                                           "i_signal_type" : signalType, "length" : signalLength } ] />
                        </#if>
                        <#assign byteOrder = pdu_mapping.packingByteOrder />
                        <#assign startPosition = pdu_mapping.startPosition />
                        <#assign mappingList += [ { "name" : signalName, "packing_byte_order" : byteOrder, "start_position" : startPosition } ] />
                    </#if>
                </#list>
            </#if>

            <#-- Get startPosition of SignalGroup -->
            <#assign startPositionList = []/>
            <#list s2s_signalGroupList as entry>
                <#assign first_flag = 0>
                <#list entry.i_signal_names as signal>
                    <#list mappingList as mapping>
                        <#if mapping.name == signal.name>
                            <#if mapping.start_position < startPosition || first_flag == 0>
                                <#assign startPosition = mapping.start_position>
                                <#assign first_flag = 1>
                            </#if>
                        </#if>
                    </#list>
                </#list>
                <#assign startPosition = (startPosition / 8)?int>
                <#assign startPositionList += [ { "name" : entry.name, "startPosition" : startPosition } ]>
            </#list>

            <#-- Generate the list of SignalGroup that belong to a Pdu -->
            <#assign signalGroupToPduMappingList = []/>
            <#list s2s_signalGroupList as entry>
                <#assign duplicate_flag = 0>
                <#list entry.i_signal_names as signal>
                    <#list mappingList as mapping>
                        <#if mapping.name == signal.name>
                            <#if duplicate_flag == 0>
                                <#assign signalGroupToPduMappingList += [ entry ]/>
                                <#assign duplicate_flag = 1>
                            </#if>
                        </#if>
                    </#list>
                </#list>
            </#list>
            <#assign s2s_PDUMappings += [ { "name" : pduName, "length" : pduLength, "unused_bit_pattern" : pduUnusedBitPattern,
                                            "i_signal_to_pdu_mappings" : mappingList,
                                            "i_signal_group_to_pdu_mappings" : signalGroupToPduMappingList,
                                            "i_signal_group_start_position" : startPositionList } ]/>
        </#if>
    </#list>
</#if>

<#if eventMappings?has_content>
    <#list eventMappings as mapping>
        <#if (mapping.getServiceInstanceToSignalMapping().getServiceInstance().getRequiredServiceInstanceId())?has_content>
            <#assign instanceId = getRequiredServiceInstanceId(mapping.getServiceInstanceToSignalMapping().getServiceInstance()) />
        <#elseif (mapping.getServiceInstanceToSignalMapping().getServiceInstance().getServiceInstanceId())?has_content>
            <#assign instanceId = mapping.getServiceInstanceToSignalMapping().getServiceInstance().getServiceInstanceId() />
        <#else >
            <#assign instanceId = 0 />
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

<#assign s2s_signalList=[
{"name" : "Signal1", "data_type_policy" : 1, "i_signal_type" : 1, "length" : 4},
{"name" : "Signal2", "data_type_policy" : 1, "i_signal_type" : 1, "length" : 24},
{"name" : "Signal3", "data_type_policy" : 1, "i_signal_type" : 1, "length" : 8},
{"name" : "Signal4", "data_type_policy" : 1, "i_signal_type" : 1, "length" : 12}
]>

<#assign s2s_PDUMappings=[
{"name" : "PDU1", "length" : 1, "unused_bit_pattern" : 0, "i_signal_to_pdu_mappings" : [ {"name" : "Signal1", "packing_byte_order" : 1, "start_position" : 0} ],
    "i_signal_group_to_pdu_mappings" : [ { "name" : "SignalGroup1", "i_signal_names" : [ {"name" : "Signal1"} ], "signal_num_for_e2e_header" : 0,
                                           "comBasedTransformation" : [ { "bufferSize" : 1 } ],
                                           "e2eTransformation" : [ { "clearFromValidToInvalid" : false, ... } ],
                                           "e2eTransformationISignalProps" : [ { "dataId" : 101, "dataLength" : 1, ... } ] } ],
    "i_signal_group_start_position" : [ { "name" : "SignalGroup1", "startPosition" : 0 } ] },
{"name" : "PDU2", "length" : 3, "unused_bit_pattern" : 1, "i_signal_to_pdu_mappings" : [ {"name" : "Signal2", "packing_byte_order" : 0, "start_position" : 7} ],
    "i_signal_group_to_pdu_mappings" : [], "i_signal_group_start_position" : []},
{"name" : "PDU3", "length" : 3, "unused_bit_pattern" : 1, "i_signal_to_pdu_mappings" : [ {"name" : "Signal3", "packing_byte_order" : 1, "start_position" : 11},
                                                                                         {"name" : "Signal4", "packing_byte_order" : 1, "start_position" : 19} ],
    "i_signal_group_to_pdu_mappings" : [], "i_signal_group_start_position" : []}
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

<#-- Method or FFMethod? -->
<#macro isfireforgetmethod method><@compress single_line=true>
    <#assign x=255>
    <#assign hasoutput=0><#list 0..x as i><#if method.arguments[i]?has_content><#if method.arguments[i].direction == "OUT"><#assign hasoutput=1></#if></#if></#list>
      <#if hasoutput == 0>
        FireForget
      </#if>                
</@compress></#macro>
