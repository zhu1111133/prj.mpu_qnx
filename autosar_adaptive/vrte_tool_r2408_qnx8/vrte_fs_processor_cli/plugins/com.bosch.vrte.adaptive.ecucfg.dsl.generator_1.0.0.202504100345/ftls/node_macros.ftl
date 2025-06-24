<#include "flat_macros.ftl"/>
<#macro struct nodename namespace node addons=[]>
<#assign list=addons/>
<#list node.attributes as elem><#if !elem.options?filter(o->o=="DEPRECATED")?first??><#assign list +=[elem]></#if></#list>
<#list node.associations as elem><#if !elem.options?filter(o->o=="DEPRECATED")?first??><#assign list +=[elem]></#if></#list>
<#list node.containers as elem><#if !elem.options?filter(o->o=="DEPRECATED")?first??><#assign list +=[elem]></#if></#list>
<#if node.class.simpleName == "EcdStructureImpl">
<#list node.irefContainers as elem><#if !elem.options?filter(o->o=="DEPRECATED")?first??><#assign list +=[elem]></#if></#list>
</#if>
class ${esc(nodename)} FLATBUFFERS_FINAL_CLASS : private flatbuffers::Table {
 public:
  using Builder = ${esc(nodename)}Builder;
/* RULECHECKER_comment(1, ${list?size+1}, check_unscoped_enum_in_class, "Intentionally not using scoped enum class in order to be compatible with upstream code.", true) */
  enum FlatBuffersVTableOffset FLATBUFFERS_VTABLE_UNDERLYING_TYPE {
<#list list?sort_by("fbsId") as element>
    VT_${esc(element.name)?upper_case} = ${element.fbsId*2+4}<#sep>,</#sep>
</#list>
  };
<#list list?sort_by("fbsId") as element>
<#if element.class?? && element.class.simpleName == "EcdStructureAttributeImpl">
<#if element.dataType??>
  <#if element.many>
    <#if element.dataType.name == "string">
  const flatbuffers::Vector<flatbuffers::Offset<<@type element.dataType.name/>>> *${esc(element.name)}() const {
    return GetPointer<const flatbuffers::Vector<flatbuffers::Offset<<@type element.dataType.name/>>> *>(VT_${esc(element.name)?upper_case});
  }
    <#else>
  const flatbuffers::Vector<<@storagetype element.dataType.name/>> *${esc(element.name)}() const {
    return GetPointer<const flatbuffers::Vector<<@storagetype element.dataType.name/>> *>(VT_${esc(element.name)?upper_case});
  }
    </#if> 
  <#else>
    <#if element.dataType.name == "string">
  <@const element.dataType.name/><@type element.dataType.name/><@ptr element.dataType.name," "/>${esc(element.name)}() const {
    return <@getter element.dataType.name/><<@const element.dataType.name/><@storagetype element.dataType.name/><@ptr element.dataType.name,""/>>(VT_${esc(element.name)?upper_case});
  }
    <#else>
  <@const element.dataType.name/><@type element.dataType.name/><@ptr element.dataType.name," "/>${esc(element.name)}() const {
    return <@getter element.dataType.name/><<@const element.dataType.name/><@storagetype element.dataType.name/><@ptr element.dataType.name,""/>>(VT_${esc(element.name)?upper_case}<@storagedefault element.dataType.name,", ",storagedefaultValue(element) />)<#if element.dataType.name == "bool"> != <@storagedefault element.dataType.name, "", 0/></#if>;
  }
    </#if> 
  </#if> 
</#if><#if element.enumType??>
<#if element.many>
  const flatbuffers::Vector<<@type "int8"/>> *${esc(element.name)}() const {
    return GetPointer<const flatbuffers::Vector<<@type "int8"/>> *>(VT_${esc(element.name)?upper_case});
  }
<#else>
  ${namespace}::${element.enumType.name} ${esc(element.name)}() const {
    return static_cast<${namespace}::${element.enumType.name}>(GetField<<@type "int8"/>>(VT_${esc(element.name)?upper_case}, ${storagedefaultValue(element)}));
  }
</#if> 
</#if> 
<#elseif element.class?? && element.class.simpleName == "EcdStructureAssociationImpl">
  <#if element.structureNode??>
    <#if element.many>
  const flatbuffers::Vector<flatbuffers::Offset<${namespace}::${element.structureNode.name}>> *${esc(element.name)}() const {
    return GetPointer<const flatbuffers::Vector<flatbuffers::Offset<${namespace}::${element.structureNode.name}>> *>(VT_${esc(element.name)?upper_case});
  }
    <#else>
  const ${namespace}::${element.structureNode.name} *${esc(element.name)}() const {
    return GetPointer<const ${namespace}::${element.structureNode.name} *>(VT_${esc(element.name)?upper_case});
  }
    </#if>
  <#elseif element.enumType??>
    <#if element.many>
  const flatbuffers::Vector<<@type "int8"/>> *${esc(element.name)}() const {
    return GetPointer<const flatbuffers::Vector<<@type "int8"/>> *>(VT_${esc(element.name)?upper_case});
  }
    <#else>
  ${namespace}::${element.enumType.name} ${esc(element.name)}() const {
    return static_cast<${namespace}::${element.enumType.name}>(GetField<<@type "int8"/>>(VT_${esc(element.name)?upper_case}, ${storagedefaultValue(element)}));
  }
    </#if> 
  </#if> 
<#elseif element.class?? && element.class.simpleName == "EcdStructureContainerImpl">
  const flatbuffers::Vector<flatbuffers::Offset<${namespace}::${element.structureNode.name}>> *${esc(element.name)}() const {
    return GetPointer<const flatbuffers::Vector<flatbuffers::Offset<${namespace}::${element.structureNode.name}>> *>(VT_${esc(element.name)?upper_case});
  }
<#else>
  <@const element.type/><@type element.type/><@ptr element.type," "/>${esc(element.name)}() const {
    return <@getter element.type/><<@const element.type/><@storagetype element.type/><@ptr element.type,""/>>(VT_${esc(element.name)?upper_case}<@storagedefault element.type, ", ", element.default/>)<#if element.type == "bool"> != <@storagedefault element.type, "", 0/></#if>;
  }
</#if>
</#list>
/* RULECHECKER_comment(1, 1, check_max_number_of_called_functions, "Machine-generated so complexity is not relevant", true) */
  bool Verify(flatbuffers::Verifier &verifier) const {
    return VerifyTableStart(verifier) &&
<#list list?sort_by("fbsId") as element>
<#if element.class?? && element.class.simpleName == "EcdStructureAttributeImpl">
<#if element.dataType??>
<#if element.dataType.name == "string">
           VerifyOffset(verifier, VT_${esc(element.name)?upper_case}) &&
<#if element.many>
           verifier.VerifyVector(${esc(element.name)}()) &&
           verifier.VerifyVectorOfStrings(${esc(element.name)}()) &&
<#else>
           verifier.VerifyString(${esc(element.name)}()) &&
</#if>
<#else>
<#if element.many>
           VerifyOffset(verifier, VT_${esc(element.name)?upper_case}) &&
           verifier.VerifyVector(${esc(element.name)}()) &&
<#else>
           VerifyField<<@storagetype element.dataType.name/>>(verifier, VT_${esc(element.name)?upper_case}<#--, <@size element.dataType.name/>-->) &&
</#if>
</#if>
</#if><#if element.enumType??>
<#if element.many>
           VerifyOffset(verifier, VT_${esc(element.name)?upper_case}) &&
           verifier.VerifyVector(${esc(element.name)}()) &&
<#else>
           VerifyField<<@type "int8"/>>(verifier, VT_${esc(element.name)?upper_case}<#--, <@size "int8"/>-->) &&
</#if>
</#if> 
<#elseif element.class?? && element.class.simpleName == "EcdStructureAssociationImpl">
  <#if element.structureNode??>
    <#if element.many>
           VerifyOffset(verifier, VT_${esc(element.name)?upper_case}) &&
           verifier.VerifyVector(${esc(element.name)}()) &&
           verifier.VerifyVectorOfTables(${esc(element.name)}()) &&
    <#else>
           VerifyOffset(verifier, VT_${esc(element.name)?upper_case}) &&
           verifier.VerifyTable(${esc(element.name)}()) &&
    </#if>
  </#if>
  <#if element.enumType??>
    <#if element.many>
           VerifyOffset(verifier, VT_${esc(element.name)?upper_case}) &&
           verifier.VerifyVector(${esc(element.name)}()) &&
    <#else>
           VerifyField<<@type "int8"/>>(verifier, VT_${esc(element.name)?upper_case}<#--, <@size "int8"/>-->) &&
    </#if>
  </#if>
<#elseif element.class?? && element.class.simpleName == "EcdStructureContainerImpl">
           VerifyOffset(verifier, VT_${esc(element.name)?upper_case}) &&
           verifier.VerifyVector(${esc(element.name)}()) &&
           verifier.VerifyVectorOfTables(${esc(element.name)}()) &&
<#else>
<#if element.type == "string">
           VerifyOffset(verifier, VT_${esc(element.name)?upper_case}) &&
           verifier.VerifyString(${esc(element.name)}()) &&
<#else>
           VerifyField<<@storagetype element.type/>>(verifier, VT_${esc(element.name)?upper_case}<#--, <@size element.type/>-->) &&
</#if>
</#if>
</#list>
           verifier.EndTable();
  }
};
</#macro>

<#macro structbuilder nodename namespace node addons=[]>
<#assign list=addons/>
<#list node.attributes as elem><#if !elem.options?filter(o->o=="DEPRECATED")?first??><#assign list +=[elem]></#if></#list>
<#list node.associations as elem><#if !elem.options?filter(o->o=="DEPRECATED")?first??><#assign list +=[elem]></#if></#list>
<#list node.containers as elem><#if !elem.options?filter(o->o=="DEPRECATED")?first??><#assign list +=[elem]></#if></#list>
<#if node.class.simpleName == "EcdStructureImpl">
  <#list node.irefContainers as elem><#if !elem.options?filter(o->o=="DEPRECATED")?first??><#assign list +=[elem]></#if></#list>
</#if>
class ${esc(nodename)}Builder {
 public:
  using Table = ${esc(nodename)};
  flatbuffers::FlatBufferBuilder &fbb_;
  flatbuffers::uoffset_t start_;
<#list list?sort_by("fbsId") as element>
<#if element.class?? && element.class.simpleName == "EcdStructureAttributeImpl">
<#if element.dataType??>
<#if element.dataType.name == "string">
<#if element.many>
  void add_${esc(element.name)}(flatbuffers::Offset<flatbuffers::Vector<flatbuffers::Offset<<@type element.dataType.name/>>>> ${esc(element.name)}) {
    fbb_.AddOffset(${esc(nodename)}::VT_${esc(element.name)?upper_case}, ${esc(element.name)});
  }
<#else>
  void add_${esc(element.name)}(flatbuffers::Offset<flatbuffers::String> ${esc(element.name)}) {
    fbb_.AddOffset(${esc(nodename)}::VT_${esc(element.name)?upper_case}, ${esc(element.name)});
  }
</#if>
<#else>
<#if element.many>
  void add_${esc(element.name)}(flatbuffers::Offset<flatbuffers::Vector<<@storagetype element.dataType.name/>>> ${esc(element.name)}) {
    fbb_.AddOffset(${esc(nodename)}::VT_${esc(element.name)?upper_case}, ${esc(element.name)});
  }
<#else>
  void add_${esc(element.name)}(<@type element.dataType.name/> ${esc(element.name)}) {
    fbb_.AddElement<<@storagetype element.dataType.name/>>(${esc(nodename)}::VT_${esc(element.name)?upper_case}, <@static_cast esc(element.name) element.dataType.name/><@storagedefault element.dataType.name,", ",storagedefaultValue(element)/>);
  }
</#if>
</#if>
</#if><#if element.enumType??>
<#if element.many>
  void add_${esc(element.name)}(flatbuffers::Offset<flatbuffers::Vector<<@type "int8"/>>> ${esc(element.name)}) {
    fbb_.AddOffset(${esc(nodename)}::VT_${esc(element.name)?upper_case}, ${esc(element.name)});
  }
<#else>
  void add_${esc(element.name)}(${namespace}::${element.enumType.name} ${esc(element.name)}) {
    fbb_.AddElement<<@type "int8"/>>(${esc(nodename)}::VT_${esc(element.name)?upper_case}, static_cast<<@type "int8"/>>(${esc(element.name)}), ${storagedefaultValue(element)});
  }
</#if> 
</#if> 
<#elseif element.class?? && element.class.simpleName == "EcdStructureAssociationImpl">
  <#if element.structureNode??>
    <#if element.many>
  void add_${esc(element.name)}(flatbuffers::Offset<flatbuffers::Vector<flatbuffers::Offset<${namespace}::${element.structureNode.name}>>> ${esc(element.name)}) {
    fbb_.AddOffset(${esc(nodename)}::VT_${esc(element.name)?upper_case}, ${esc(element.name)});
  }
    <#else>
  void add_${esc(element.name)}(flatbuffers::Offset<${namespace}::${element.structureNode.name}> ${esc(element.name)}) {
    fbb_.AddOffset(${esc(nodename)}::VT_${esc(element.name)?upper_case}, ${esc(element.name)});
  }
    </#if> 
  <#elseif element.enumType??>
    <#if element.many>
  void add_${esc(element.name)}(flatbuffers::Offset<flatbuffers::Vector<<@type "int8"/>>> ${esc(element.name)}) {
    fbb_.AddOffset(${esc(nodename)}::VT_${esc(element.name)?upper_case}, ${esc(element.name)});
  }
    <#else>
  void add_${esc(element.name)}(${namespace}::${element.enumType.name} ${esc(element.name)}) {
    fbb_.AddElement<<@type "int8"/>>(${esc(nodename)}::VT_${esc(element.name)?upper_case}, static_cast<<@type "int8"/>>(${esc(element.name)}), ${storagedefaultValue(element)});
  }
    </#if> 
  </#if> 
<#elseif element.class?? && element.class.simpleName == "EcdStructureContainerImpl">
  void add_${esc(element.name)}(flatbuffers::Offset<flatbuffers::Vector<flatbuffers::Offset<${namespace}::${element.structureNode.name}>>> ${esc(element.name)}) {
    fbb_.AddOffset(${esc(esc(nodename))}::VT_${esc(element.name)?upper_case}, ${esc(element.name)});
  }
<#else>
<#if element.type == "string">
  void add_${esc(element.name)}(flatbuffers::Offset<<@type element.type/>> ${esc(element.name)}) {
    fbb_.AddOffset(${esc(nodename)}::VT_${esc(element.name)?upper_case}, ${esc(element.name)});
  }
<#else>
  void add_${esc(element.name)}(<@type element.type/> ${esc(element.name)}) {
    fbb_.AddElement<<@storagetype element.type/>>(${esc(nodename)}::VT_${esc(element.name)?upper_case}, ${esc(element.name)}, 0);
  }
</#if>
</#if>
</#list>
  explicit ${esc(nodename)}Builder(flatbuffers::FlatBufferBuilder &_fbb)
        : fbb_(_fbb),

          start_(fbb_.StartTable()) { }
  ${esc(nodename)}Builder &operator=(const ${esc(nodename)}Builder &);
  flatbuffers::Offset<${esc(nodename)}> Finish() {
    const auto end { fbb_.EndTable(start_) };
    auto o { flatbuffers::Offset<${esc(nodename)}>(end) };
    return o;
  }
};

/* RULECHECKER_comment(5, 1, check_max_number_of_called_functions, "Machine-generated so complexity is not relevant", true) */
/* RULECHECKER_comment(4, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true) */
/* RULECHECKER_comment(3, 1, check_max_instructions, "Machine-generated so complexity is not relevant", true) */
/* RULECHECKER_comment(2, 1, check_max_parameters, "Machine-generated so complexity is not relevant", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated so complexity is not relevant", true) */
inline flatbuffers::Offset<${esc(nodename)}> Create${esc(nodename)}(
    flatbuffers::FlatBufferBuilder &_fbb<#rt>
<#list list?sort_by("fbsId") as element>,
<#if element.class?? && element.class.simpleName == "EcdStructureAttributeImpl">
  <#if element.dataType??>
    <#if element.dataType.name == "string">
      <#if element.many>
    flatbuffers::Offset<flatbuffers::Vector<flatbuffers::Offset<<@type element.dataType.name/>>>> ${esc(element.name)} = 0<#rt>
      <#else>
    flatbuffers::Offset<<@type element.dataType.name/>> ${esc(element.name)} = 0<#rt>
      </#if>
    <#else>
      <#if element.many>
    flatbuffers::Offset<flatbuffers::Vector<<@storagetype element.dataType.name/>>> ${esc(element.name)} = 0<#rt>
      <#else>
    <@type element.dataType.name/> ${esc(element.name)}<@default element.dataType.name " = ", defaultValue(element)/><#rt>
      </#if>
    </#if>
  <#elseif element.enumType??>
    <#if element.many>
    flatbuffers::Offset<flatbuffers::Vector<<@type "int8"/>>> ${esc(element.name)} = 0<#rt>
    <#else>
    ${namespace}::${element.enumType.name} ${esc(element.name)} = ${namespace}::<@literalname element.enumType storagedefaultValue(element) scoped_enums/><#rt>
    </#if>
  </#if> 
<#elseif element.class?? && element.class.simpleName == "EcdStructureAssociationImpl">
  <#if element.structureNode??>
    <#if element.many>
    flatbuffers::Offset<flatbuffers::Vector<flatbuffers::Offset<${namespace}::${element.structureNode.name}>>> ${esc(element.name)} = 0<#rt>
    <#else>
    flatbuffers::Offset<${namespace}::${element.structureNode.name}> ${esc(element.name)} = 0<#rt>
    </#if> 
  <#elseif element.enumType??>
    <#if element.many>
    flatbuffers::Offset<flatbuffers::Vector<<@type "int8"/>>> ${esc(element.name)} = 0<#rt>
    <#else>
    ${namespace}::${element.enumType.name} ${esc(element.name)} = ${namespace}::<@literalname element.enumType storagedefaultValue(element) scoped_enums/><#rt>
    </#if>
  </#if>
<#elseif element.class?? && element.class.simpleName == "EcdStructureContainerImpl">
    flatbuffers::Offset<flatbuffers::Vector<flatbuffers::Offset<${namespace}::${element.structureNode.name}>>> ${esc(element.name)} = 0<#rt>
<#else>
  <#if element.type == "string">
    flatbuffers::Offset<<@type element.type/>> ${esc(element.name)} = 0<#rt>
  <#else>
    <@type element.type/> ${esc(element.name)}<@default element.type " = "/><#rt>
  </#if>
</#if>
</#list>
) {
  ${esc(nodename)}Builder builder_{_fbb};
<#assign xlist = []/>
<#list addons as addon>
  <#assign xlist += [{"name":addon.name,"fbsId":addon.fbsId,"rank":rank(addon.type)}]/>
</#list>
<#list node.attributes as attr>
  <#if !attr.options?filter(o->o=="DEPRECATED")?first??>
    <#assign r = 0>
    <#if attr.many>
      <#assign r = 2/>
    <#else>
      <#if attr.dataType??>
        <#assign r = rank(attr.dataType.name)/>
      </#if><#if attr.enumType??>
        <#assign r = 4/>
      </#if>
    </#if>
    <#assign xlist += [{"name":attr.name,"fbsId":attr.fbsId,"rank":r}]/>
  </#if>
</#list>
<#list node.associations as assoc>
  <#if !assoc.options?filter(o->o=="DEPRECATED")?first??>
    <#if assoc.enumType??>
      <#assign xlist += [{"name":assoc.name,"fbsId":assoc.fbsId,"rank":4}]/>
    <#else>
      <#assign xlist += [{"name":assoc.name,"fbsId":assoc.fbsId,"rank":2}]/>
    </#if>
  </#if>
</#list>
<#list node.containers as cont>
  <#if !cont.options?filter(o->o=="DEPRECATED")?first??>
    <#assign xlist += [{"name":cont.name,"fbsId":cont.fbsId,"rank":2}]/>
  </#if>
</#list>
<#if node.class.simpleName == "EcdStructureImpl">
  <#list node.irefContainers as cont>
    <#if !cont.options?filter(o->o=="DEPRECATED")?first??>
      <#assign xlist += [{"name":cont.name,"fbsId":cont.fbsId,"rank":2}]/>
    </#if>
  </#list>
</#if>
<#list [1, 2, 3, 4] as rank>
<#list xlist?sort_by("fbsId")?reverse as item>
<#if item.rank == rank>
  builder_.add_${esc(item.name)}(${esc(item.name)});
</#if>
</#list>
</#list>
  return builder_.Finish();
}
<#assign has_string_or_vector_fields = false/>
<#list list as element>
  <#if (element.class?? && element.class.simpleName == "EcdStructureContainerImpl") || (element.many?? && element.many) || (element.type?? && element.type == "string") || (element.dataType?? && element.dataType.name == "string")><#assign has_string_or_vector_fields = true/></#if>
</#list>
<#if has_string_or_vector_fields>

/* RULECHECKER_comment(5, 1, check_max_number_of_called_functions, "Machine-generated so complexity is not relevant", true) */
/* RULECHECKER_comment(4, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true) */
/* RULECHECKER_comment(3, 1, check_max_instructions, "Machine-generated so complexity is not relevant", true) */
/* RULECHECKER_comment(2, 1, check_max_parameters, "Machine-generated so complexity is not relevant", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated so complexity is not relevant", true) */
inline flatbuffers::Offset<${esc(nodename)}> Create${esc(nodename)}Direct(
    flatbuffers::FlatBufferBuilder &_fbb<#rt>
<#list list?sort_by("fbsId") as element>,
<#if element.class?? && element.class.simpleName == "EcdStructureAttributeImpl">
  <#if element.dataType??>
    <#if element.dataType.name == "string">
      <#if element.many>
    const std::vector<flatbuffers::Offset<<@type element.dataType.name/>>> *${esc(element.name)} = nullptr<#rt>
      <#else>
    const char *${esc(element.name)} = nullptr<#rt>
      </#if>
    <#else>
      <#if element.many>
    const std::vector<<@storagetype element.dataType.name/>> *${esc(element.name)} = nullptr<#rt>
      <#else>
    <@type element.dataType.name/> ${esc(element.name)}<@default element.dataType.name, " = ", defaultValue(element)/><#rt>
      </#if>
    </#if>
  <#elseif element.enumType??>
    <#if element.many>
    const std::vector<<@type "int8"/>> *${esc(element.name)} = nullptr<#rt>
    <#else>
    ${namespace}::${element.enumType.name} ${esc(element.name)} = ${namespace}::<@literalname element.enumType storagedefaultValue(element) scoped_enums/><#rt>
    </#if>
  </#if> 
<#elseif element.class?? && element.class.simpleName == "EcdStructureAssociationImpl">
  <#if element.structureNode??>
    <#if element.many>
    const std::vector<flatbuffers::Offset<${namespace}::${element.structureNode.name}>> *${esc(element.name)} = nullptr<#rt>
    <#else>
    flatbuffers::Offset<${namespace}::${element.structureNode.name}> ${esc(element.name)} = 0<#rt>
    </#if> 
  <#elseif element.enumType??>
    <#if element.many>
    const std::vector<<@type "int8"/>> *${esc(element.name)} = nullptr<#rt>
    <#else>
    ${namespace}::${element.enumType.name} ${esc(element.name)} = ${namespace}::<@literalname element.enumType storagedefaultValue(element) scoped_enums/><#rt>
    </#if>
  </#if>
<#elseif element.class?? && element.class.simpleName == "EcdStructureContainerImpl">
    const std::vector<flatbuffers::Offset<${namespace}::${element.structureNode.name}>> *${esc(element.name)} = nullptr<#rt>
<#else>
  <#if element.type == "string">
    const char *${esc(element.name)} = nullptr<#rt>
  <#else>
    <@type element.type/> ${esc(element.name)}<@default element.type " = "/><#rt>
  </#if>
</#if>
</#list>
) {
<#list list?sort_by("fbsId") as element>
<#if element.class?? && element.class.simpleName == "EcdStructureAttributeImpl">
<#if element.dataType?? && element.dataType.name == "string">
<#if element.many>
  flatbuffers::Offset<flatbuffers::Vector<flatbuffers::Offset<flatbuffers::String>>> ${esc(element.name)}__ {};
  if (${esc(element.name)} != nullptr) {
    ${esc(element.name)}__ = _fbb.CreateVector<flatbuffers::Offset<flatbuffers::String>>(*${esc(element.name)});
  }

<#else>
  flatbuffers::Offset<flatbuffers::String> ${esc(element.name)}__ {};
  if (${esc(element.name)} != nullptr) {
    ${esc(element.name)}__ = _fbb.CreateString(${esc(element.name)});
  }
</#if>
<#else>
<#if element.many>
<#if element.enumType??>
  flatbuffers::Offset<flatbuffers::Vector<<@type "int8"/>>> ${esc(element.name)}__ {};
  if (${esc(element.name)} != nullptr) {
    ${esc(element.name)}__ = _fbb.CreateVector<<@type "int8"/>>(*${esc(element.name)});
  }

<#else>
  flatbuffers::Offset<flatbuffers::Vector<<@storagetype element.dataType.name/>>> ${esc(element.name)}__ {};
  if (${esc(element.name)} != nullptr) {
    ${esc(element.name)}__ = _fbb.CreateVector<<@storagetype element.dataType.name/>>(*${esc(element.name)});
  }

</#if>
</#if>
</#if>
<#elseif element.class?? && element.class.simpleName == "EcdStructureAssociationImpl">
<#if element.many>
  flatbuffers::Offset<flatbuffers::Vector<flatbuffers::Offset<${namespace}::${element.structureNode.name}>>> ${esc(element.name)}__ {};
  if (${esc(element.name)} != nullptr) {
    ${esc(element.name)}__ = _fbb.CreateVector<flatbuffers::Offset<${namespace}::${element.structureNode.name}>>(*${esc(element.name)});
  }

<#else>
</#if>
<#elseif element.class?? && element.class.simpleName == "EcdStructureContainerImpl">
  flatbuffers::Offset<flatbuffers::Vector<flatbuffers::Offset<${namespace}::${element.structureNode.name}>>> ${esc(element.name)}__ {};
  if (${esc(element.name)} != nullptr) {
    ${esc(element.name)}__ = _fbb.CreateVector<flatbuffers::Offset<${namespace}::${element.structureNode.name}>>(*${esc(element.name)});
  }

<#else>
<#if element.type == "string">
  flatbuffers::Offset<flatbuffers::String> ${esc(element.name)}__ {};
  if (${esc(element.name)} != nullptr) {
    ${esc(element.name)}__ = _fbb.CreateString(${esc(element.name)});
  }
</#if>
</#if>
</#list>
  return ${namespace}::Create${esc(nodename)}(
      _fbb<#rt>
<#list list?sort_by("fbsId") as element>,
<#if element.class?? && element.class.simpleName == "EcdStructureAttributeImpl">
      ${esc(element.name)}<#if element.many || (element.dataType?? && element.dataType.name == "string")>__</#if><#rt>
<#elseif element.class?? && element.class.simpleName == "EcdStructureAssociationImpl">
  <#if element.many>
      ${esc(element.name)}__<#rt>
  <#else>
      ${esc(element.name)}<#rt>
  </#if>
<#elseif element.class?? && element.class.simpleName == "EcdStructureContainerImpl">
      ${esc(element.name)}__<#rt>
<#else>
      ${esc(element.name)}<#if element.type == "string">__</#if><#rt>
</#if>
</#list>
);
}
</#if>
</#macro>
