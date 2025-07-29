# FTL Coverage

## Concept

After analyzing the structure of the ftl files and the resulting code, it was determined that full coverage of the ftl files can be achieved if the following factors are met: 
1. all paths of the elements in the ftl files can be reached by a suitable configuration set
2. the configuration set from (1.) can generate compilable code
3. all C++ functions generated from the ftl files are covered by tests

## Tool
v0.1

This tool is designed to support the measurement of the coverage of ftl elements and covers the first factor listed above. The following ftl elements have been identified as relevant for coverage:
- If statements 
- Switch statements
- Lists

Assuming that the above elements are those only relevant for coverage, it is necessary that all paths of the above elements can be reached for an ftl element coverage of 100%. For the if statements, this means that the following tags are covered <#if>, <#elseif>, <#else>. The switch statements are covered by the tags <#case> and <#default> and the lists by <#list>.

In order to confirm 100% coverage, a configuration set consisting of hadl and arxml files is required that covers all paths. This tool provides a way to verify that all relevant paths are actually covered. It consists of two scripts and works as follows:

1. **Instrument FTL files**: The script "ftl_instrumentation.py" creates modified copies of the existing ftl files from the "com-aap-generator-templates" folder and saves them in the "updated_ftls" folder. Each path of the elements relevant for the coverage receives a unique, consecutive ID. The ID is added as a string after the opening tag of the element so that the specified ID appears in the generated code when the path is reached. The script returns a message about how many elements of the individual categories were found. This information is also saved in a config.json file. 
It is not possible to create a configuration that contains error paths (the tag used in ftl is <#stop>), as this configuration would result in an error and no code would be generated. Therefore, these error paths are excluded from this script by default (this means that these paths do not receive an ID, as they cannot be checked automatically later). This default setting can be changed by adding the "-e" flag. With this change, all paths receive an ID, regardless of whether they are error paths or not, and can be checked manually if required. 
Note: Since the output of ftl functions is ignored, the assigned id's inside ftl functions will not be displayed in the generated code. To be able to include ftl functions in the analysis, additional macros are created. The macros created have the same functionality in terms of path reaching as the functions. However, they cannot replace the functions as they cannot return any values. For this reason, the macro created on the basis of the function and the original function are called one after the other. The macro is then responsible for ensuring that the id's are written correctly in the generated code and the functions for the original functionality. As the functions are called after the macro, any duplicate assignments are overwritten so that the original functionality of the functions is retained. 
Note: Comments and commented code are excluded in the updated ftl files.  

Execution: use the following command to run the script:

```
python3 ftl_instrumentation.py 
```

The output should be similar to:
```
2024-01-10 19:09:37,168 [INFO] Error paths excluded!
2024-01-10 19:09:37,168 [INFO] If statement paths: 371, ID range from 0 to 370
2024-01-10 19:09:37,168 [INFO] Switch statement paths: 16, ID range from 0 to 15
2024-01-10 19:09:37,168 [INFO] List paths: 129, ID range from 0 to 128
```

2. **Generate COM API files using the instrumented FTL files**: Generate code from the instrumented FTL files:

```
$VRTEB_FS_PROCESSOR_CLI_HOME/vrte_fs -b cfg/ -fp **.arxml comapi -o generated_cpp/ -f updated_ftls/
```

3. **Get coverage of FTL files with the generated COM API**: The script "ftl_coverage.py" verifies if all generated id´s from the script "ftl_instrumentation.py" are covered by the configuration set. The number of elements to be expected is read from the config.json file. 

Execution: use the following command to run the script:

```
python3 ftl_coverage.py
```

The output (for the example configuration, see bellow) should be similar to :
```
2024-01-10 19:15:45,155 [INFO] Missing if statement id´s [0, 1, 2, 3, 4, 5, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 24, 25, 26, 28, 29, 30, 31, 32, 33, 34, 35, 37, 38, 41, 42, 44, 45, 46, 47, 48, 49, 51, 52, 53, 54, 56, 57, 58, 59, 60, 61, 62, 63, 65, 66, 68, 69, 70, 71, 72, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 120, 121, 122, 123, 124, 125, 126, 127, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 174, 175, 176, 177, 178, 179, 180, 181, 182, 183, 184, 185, 186, 187, 188, 189, 190, 191, 192, 193, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 204, 205, 206, 207, 208, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 221, 222, 223, 224, 225, 226, 227, 228, 229, 230, 231, 232, 233, 234, 235, 236, 237, 238, 239, 240, 241, 242, 243, 244, 245, 246, 247, 248, 249, 250, 251, 252, 253, 254, 255, 256, 257, 258, 259, 260, 261, 262, 263, 264, 265, 266, 267, 268, 269, 270, 271, 272, 273, 274, 275, 276, 277, 278, 279, 280, 281, 282, 283, 284, 285, 286, 287, 288, 290, 291, 292, 293, 294, 295, 296, 298, 299, 300, 301, 302, 303, 304, 305, 306, 307, 308, 309, 310, 311, 312, 313, 314, 315, 316, 317, 318, 319, 320, 321, 322, 323, 324, 325, 326, 327, 328, 329, 330, 331, 332, 333, 334, 335, 336, 337, 338, 339, 340, 341, 342, 343, 344, 345, 346, 347, 348, 349, 350, 351, 352, 353, 354, 355, 356, 357, 358, 359, 360, 361, 362, 363, 364, 365, 366, 367, 368, 369], total: 349
2024-01-10 19:15:45,155 [INFO] Missing switch statement id´s [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14], total: 15
2024-01-10 19:15:45,155 [INFO] Missing list id´s [1, 2, 3, 4, 5, 6, 7, 9, 10, 11, 12, 17, 18, 21, 24, 25, 26, 28, 29, 30, 31, 36, 37, 39, 40, 42, 43, 44, 48, 49, 51, 52, 53, 54, 58, 59, 60, 62, 63, 68, 69, 70, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 105, 106, 107, 108, 109, 110, 111, 112, 113, 115, 116, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127], total: 93
```

### Compilation

To verify whether the configuration leads to compilable code, it is recommended to generate the code using the original ftl files. Even if the IDs are passed as comments, syntax errors can still occur in some places (which, however, have no influence on the evaluation of the ftl element coverage)

### Example

To demonstrate how the tool works an example configuration can be found in the example folder. Let's consider a section from ServiceProxy_h.ftl as an example:

```
#include "service_deployment/Proxy.hpp"

<#if events?has_content >
#include "ara/com/ProxyEvent.hpp"
</#if>
<#if fields?has_content >
#include "ara/com/ProxyField.hpp"
</#if>
<#if methods?has_content>
#include "ara/com/ProxyMethod.hpp"
</#if>

<#list namespaceList as namespace>
namespace ${namespace.symbol?lower_case} 
{
</#list> 
```

After the first script has been executed, this section will look like this: 
```
#include "service_deployment/Proxy.hpp"

<#if events?has_content >/*if_64_*/
#include "ara/com/ProxyEvent.hpp"
</#if>
<#if fields?has_content >/*if_65_*/
#include "ara/com/ProxyField.hpp"
</#if>
<#if methods?has_content>/*if_66_*/
#include "ara/com/ProxyMethod.hpp"
</#if>

<#list namespaceList as namespace>/*list_40_*/
namespace ${namespace.symbol?lower_case} 
{
```
An ID has been added to each if element as a comment. The example configuration only contains an event, methods and fields are not configured. Accordingly, this part can be found in the generated code file ("example_proxy.h") as follows: 
```
#include "service_deployment/Proxy.hpp"

/*if_64_*/
#include "ara/com/ProxyEvent.hpp"

/*list_34_*/
namespace example 
```
As only one event has been configured, the paths for methods and fields are not covered in this example. This is confirmed by the output of the second script:

```
Missing if statement id´s  [(...), 62, 63, 65, 66, 68, (...)]  total:  349
```

The script recognizes that the ID "/\*if_64_\*/" is contained in the generated code and that the ID's "/\*if_65_\*/" and "/\*if_66_\*/" are missing. 
