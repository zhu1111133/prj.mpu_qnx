# Deviation Record

*If a coding rule is not followed in the source code, this is called a "violation".*
*This violation needs to be documented with this deviation record.*
*After it gets approved, it becomes a deviation.*
*See also "MISRA Compliance:2016" document: https://rb-normen.bosch.com/NormMaster/DirectLink.do?ACTION=VIEW_STANDARD&key=DITR45666236&sprache=EN&FILE=45666236.pdf*


|Topic        | QACPP Foxtrott - L8 - fix qacpp warning in vfc_fixedmempool.hpp (qacpp-4.7.0:4756)  - PJIF-44035
|:---         | ---:         |
|Project      | MOM (PJ-IF)  |
|Deviation ID | MOM-003      |
|Status       | approved   |
|Rule         | AUTOSAR A13-5-2 / qacpp-4.7.0:4756 "Definite: Allocated memory is not deallocated before an exception is thrown."|
|Use-Case     | A definite anomaly has been detected.|
|Reason       | No stakeholder project uses exceptions and there is no risk of memory loss|
|Scope        | XC platform, productline and customer projects using VFC component|
|Raised by    | Kerstin Herrmann (XC-DA/EAS3)|
|Raised Date  | 18.11.2022   |

|Approval     |              |
|:---         |  ---:        |
|Approved by  |Peter Hrenka (XC-DA/EAS3), Monika Weiszmann (XC/QMM1-DA)|
|Approval Date| 28.11.2022   |


## Summary
The rationale for QACPP Rule 4.7.0:4756 is to indicate that allocated memory will never be deallocated, due to an exception being thrown. This is a memory leak, potentially leading to heap exhaustion. 
See https://sourcecode.socialcoding.bosch.com/projects/CDF/repos/rb_cpp_rules/browse/help/original/qacpp/4756.md

## Detailed Description
Outside of test contexts exceptions are not used in our software component. No actual memory allcoation happens in this function hence tehre is no risk for memory leaks (no heap memory is used at all).

The warning appears because our current analysis setup is based on exception usage and therefore triggers this warning.

## Justification
There warned situation does not apply here. There is no risk of memory loss.

## Risk assessment
Currently no risk since none of our stakeholder project uses exceptions and there is no risk of memory loss.


## Actions to Control Reporting
The SCA tool "QACpp", which is used in this project, raises a warning 4756 for this violation.
The violation is hidden from standard reporting by applying "// PRQA S 4756 # RB_DEVIATION_RECORD_MOM_03.md" at the end of the violating code line.
