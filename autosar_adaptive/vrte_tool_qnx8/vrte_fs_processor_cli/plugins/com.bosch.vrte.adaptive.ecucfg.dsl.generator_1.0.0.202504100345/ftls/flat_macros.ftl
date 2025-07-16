
<#assign typemap = {
  "int":    ["0",    4,"int32_t", "GetField",2,"int32_t", "0"    , "" , "" ,false],
  "int8":   ["0",    1,"int8_t",  "GetField",4,"int8_t",  "0"    , "" , "" ,false],
  "byte":   ["0",    1,"int8_t",  "GetField",4,"int8_t",  "0"    , "" , "" ,false],
  "ubyte":  ["0",    1,"uint8_t", "GetField",4,"uint8_t", "0"    , "U", "U",false],
  "int16":  ["0",    2,"int16_t", "GetField",3,"int16_t", "0"    , "" , "" ,false],
  "short":  ["0",    2,"int16_t", "GetField",3,"int16_t", "0"    , "" , "" ,false],
  "int32":  ["0",    4,"int32_t", "GetField",2,"int32_t", "0"    , "" , "" ,false],
  "int64":  ["0",    8,"int64_t", "GetField",1,"int64_t", "0"    , "" , "" ,false],
  "long":   ["0",    8,"int64_t", "GetField",1,"int64_t", "0"    , "" , "" ,false],
  "uint":   ["0",    4,"uint32_t","GetField",2,"uint32_t","0"    , "U", "U",false],
  "uint8":  ["0",    1,"uint8_t", "GetField",4,"uint8_t", "0"    , "U", "U",false],
  "bool":   ["false",1,"bool",    "GetField",4,"uint8_t", "0"    , "U", "" ,false],
  "uint16": ["0",    2,"uint16_t","GetField",3,"uint16_t","0"    , "U", "U",false],
  "ushort": ["0",    2,"uint16_t","GetField",3,"uint16_t","0"    , "U", "U",false],
  "uint32": ["0",    4,"uint32_t","GetField",2,"uint32_t","0"    , "U", "U",false],
  "uint64": ["0",    8,"uint64_t","GetField",1,"uint64_t","0"    , "U", "U",false],
  "ulong":  ["0",    8,"uint64_t","GetField",1,"uint64_t","0"    , "U", "U",false],
  "float":  ["0.0",  4,"float",   "GetField",2,"float",   "0.0"  , "f", "f",false],
  "double": ["0.0",  8,"double",  "GetField",1,"double",  "0.0"  , "" , "" ,false],
  "float32":["0.0",  4,"float",   "GetField",2,"float",   "0.0"  , "f", "f",false],
  "float64":["0.0",  8,"double",  "GetField",1,"double",  "0.0"  , "" , "" ,false],
  "string": ["",     0,"flatbuffers::String","GetPointer",2,"flatbuffers::String","","","",true]
  }>

<#assign keywords = [
  "alignas", "alignof","and", "and_eq", "asm", "atomic_cancel", "atomic_commit", "atomic_noexcept", "auto",
  "bitand", "bitor", "bool", "break",
  "case", "catch", "char", "char16_t", "char32_t", "class", "compl", "concept", "const", "constexpr", "const_cast",
  "continue", "co_await", "co_return", "co_yield",
  "decltype", "default", "delete", "do", "double", "dynamic_cast",
  "else", "enum", "explicit", "export", "extern",
  "false", "float", "for", "friend",
  "goto",
  "if", "import", "inline", "int",
  "long",
  "module", "mutable",
  "namespace", "new", "noexcept", "not", "not_eq", "nullptr",
  "operator", "or", "or_eq",
  "private", "protected", "public",
  "register", "reinterpret_cast", "requires", "return",
  "short", "signed", "sizeof", "static", "static_assert", "static_cast", "struct", "switch", "synchronized",
  "template", "this", "thread_local", "throw", "true", "try", "typedef", "typeid", "typename",
  "union", "unsigned", "using",
  "virtual", "void", "volatile",
  "wchar_t", "while",
  "xor", "xor_eq"
  ]>

<#macro default type prefix=", " value="">
<#if value?has_content>${prefix}${value?string}<@apisuffix type/><#elseif typemap[type][0]?has_content>${prefix}${typemap[type][0]}<@apisuffix type/></#if><#lt><#rt>
</#macro>

<#macro storagedefault type prefix=", " value="">
<#if value?has_content>${prefix}${value?string}<@typesuffix type/><#elseif typemap[type][6]?has_content>${prefix}${typemap[type][6]}<@typesuffix type/></#if><#lt><#rt>
</#macro>

<#macro typesuffix type>
<#if typemap[type][2]?has_content>${typemap[type][7]}</#if><#lt><#rt>
</#macro>

<#macro apisuffix type>
<#if typemap[type][2]?has_content>${typemap[type][8]}</#if><#lt><#rt>
</#macro>

<#macro type type>
<#if typemap[type][2]?has_content>${typemap[type][2]}<#else>UnknownType</#if><#lt><#rt>
</#macro>

<#macro ptr type space>
<#if typemap[type][2]?has_content && typemap[type][9]> *<#else>${space}</#if><#lt><#rt>
</#macro>

<#macro const type>
<#if typemap[type][2]?has_content && typemap[type][9]>const </#if><#lt><#rt>
</#macro>

<#macro storagetype type>
<#if typemap[type][5]?has_content>${typemap[type][5]}<#else>UnknownType</#if><#lt><#rt>
</#macro>

<#macro size type>
<#if typemap[type][1]?has_content>${typemap[type][1]}</#if><#lt><#rt>
</#macro>

<#function rank type>
<#if typemap[type]?? && typemap[type][4]?has_content><#return typemap[type][4]><#else><#return 2></#if>
</#function>

<#macro getter type>
<#if typemap[type][3]?has_content>${typemap[type][3]}</#if><#lt><#rt>
</#macro>

<#macro static_cast name type>
<#if typemap[type][2] != typemap[type][5]>static_cast<${typemap[type][5]}>(${name})<#else>${name}</#if><#rt>
</#macro>

<#macro enumtype enum>
<@type "int8"/><#lt><#rt>
</#macro>

<#macro literalname enum lit ns=false>
<#if ns || !scoped_enums>${esc(enum.name)}<#if ns>::<#else>_</#if></#if>${litname(enum,lit)}<#lt><#rt>
</#macro>

<#function litname enum lit>
  <#if lit?is_number || lit?matches("^\\d+$")>
    <#assign num = lit?number/>
    <#if enum.eLiterals?filter(x-> x.value == num)?first??> 
      <#return enum.eLiterals?filter(x-> x.value == num)?first.name?cap_first>
    </#if> 
  </#if>
  <#return lit>
</#function>

<#function storagedefaultValue element>
  <#if element.defaultValue?? && element.defaultValue.value??>
    <#if element.defaultValue.value?is_boolean>
      <#return element.defaultValue.value?then(1,0)>
    <#else>
      <#return element.defaultValue.value>
    </#if> 
  <#else>
    <#if element.enumType??>
      <#return element.enumType.eLiterals?first.value>
    <#else>
      <#return null>
    </#if>
  </#if> 
</#function>

<#function defaultValue element>
  <#if element.defaultValue?? && element.defaultValue.value??>
    <#if element.defaultValue.value?is_boolean>
      <#return element.defaultValue.value?then(true,false)>
    <#else>
      <#return element.defaultValue.value>
    </#if> 
  <#else>
    <#if element.enumType??>
      <#return element.enumType.eLiterals?first.name?cap_first>
    <#else>
      <#return null>
    </#if>
  </#if> 
</#function>

<#function esc name>
  <#return keywords?seq_contains(name)?string(name+"_",name)>
</#function>
