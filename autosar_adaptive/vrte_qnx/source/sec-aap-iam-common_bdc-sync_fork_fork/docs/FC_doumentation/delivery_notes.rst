##############
Delivery Notes
##############

******
2.9.2
******

New feature:
	- NA
End User Impact:
	- NA
Documentation Status:
	- NA
Defect Fix:
	- NA
Minor:
	- adapt startup_test.sh path to support multiple variants

******
2.9.1
******

New feature:
	- NA
End User Impact:
	- NA
Documentation Status:
	- NA
Defect Fix:
	- NA
Minor:
	- add safety option to conan recipe
    - update version requirements for googletest-vrte


******
2.9.0
******

New feature:
	- NA
End User Impact:
	- NA
Documentation Status:
	- NA
Defect Fix:
	- Type casting for sdg elements has been updated
	- Fixed errors in known limitation documentation
Minor:
	- Updated outdated docker image, which misses system libraries required by astree 23.10
	- Migrated swe-aap-ext template version to 11.x
	- Introduction of ara-dev with pytatoo 4.1
	- Updated googletest-vrte verstion to 1.12.5

******
2.8.2
******

New feature:
	- NA
End User Impact:
	- NA
Documentation Status:
	- NA
Defect Fix:
	- NA
Minor:
	- Enabled Tests for Linux Kirkstone variant

******
2.8.1
******

New feature:
	- NA
End User Impact:
	- NA
Documentation Status:
	- NA
Defect Fix:
	- NA
Minor:
	- Removed outdated custom build images

******
2.8.0
******

New feature:
	- NA
End User Impact:
	- NA
Documentation Status:
	- NA
Defect Fix:
	- Removed DSL warnings
	- Fixed Yocto-Kirkstone UT,BT,CT Failure
Minor:
	- NA

******
2.7.3
******

New feature:
	- NA
End User Impact:
	- NA
Documentation Status:
	- NA
Defect Fix:
	- NA
Minor:
	- Updated swe-app azure-pipeline template Version to 10.2.0

******
2.7.2
******

New feature:
	- NA
End User Impact:
	- NA
Documentation Status:
	- NA
Defect Fix:
	- NA
Minor:
	- Updated VariantDataPackageVersion to [~2.19.0]

******
2.7.1
******

New feature:
	- NA
End User Impact:
	- NA
Documentation Status:
	- NA
Defect Fix:
	- Corrected BT reports xml file name #71169
Minor:
	- NA

******
2.7.0
******

New feature:
	- No new feature
End User Impact:
	- No Impact
Documentation Status:
	- No new feature
Defect Fix:
	- NA
Minor:
	- Migration to Pytatoo 4.0.0
	- Optimized test_BT to run BT's as single common function

*****
2.6.0
*****

New feature:
	- No new feature
End User Impact:
	- No Impact
Documentation Status:
	- No new feature
Defect Fix:
	- NA
Minor:
	- Updated Vrtefs version to 10.13.0
	- Updated core-types version to 4.0.0

*****
2.5.0
*****

New feature:
	- No new feature
End User Impact:
	- No Impact
Documentation Status:
	- No new feature
Defect Fix:
	- 67375 -Corrected the Limitations as per process
    - 65517 - Fixed the errors in standard report
Minor:
	- Added the validation of constrain check in DSL
	- Finalize Bulid Flag Harmonization
    - Updated the ara::log stubs 

*****
2.4.1
*****

New feature:
	- No new feature
End User Impact:
	- No Impact
Documentation Status:
	- No new feature
Defect Fix:
	- Removed uncovered files from tests,_swe,_build,_tools folders from code coverage
Minor:
	- Change in folder structure as per process work instruction
	- Changed DSL Code to check the grant linked in IAM ModuleInstantitaion

*****
2.4.0
*****

1. New feature: No new feature
2. End User Impact: No Impact
3. Documentation Status: No new feature
4. Defect Fix : NA
5. Minor : # 52073-  Update Detail Design and Architecture
           # 65842-  Activate new SCA SARIF output format

*****
2.3.1
*****

1. New feature: No new feature
2. End User Impact: No Impact
3. Documentation Status: No new feature
4. Defect Fix : # 65424-  COM fails with IAM 2.3.0
5. Minor :  NA

*****
2.3.0
*****

1. New feature: No new feature
2. End User Impact: No Impact
3. Documentation Status: No new feature
4. Defect Fix : # 63671- check for IamModuleInstantiation,
                # 64118-IAM disabled although should be active and vice versa - contradicts SWS_CM_10492 & SWS_CM_10493
                # 63451- Tailoring Yamls for Com Grants and Iam module instantiation
5. Minor :  UT - iam.cpp,iam-error.h ,grantstore.hpp and grantCOMPIPC.cpp
            BT for requirements - SWS_CM_10492, SWS_CM_10493,SWS_CM_10605,SWS_CM_10606,SWS_CM_10607
            Update vrte-conan-base package version


*****
2.2.0
*****

1. New feature: No new feature
2. End User Impact: No Impact
3. Documentation Status: No new feature
4. Defect Fix : # 58927 Fix error handling, 
                # 62100-Application crashes when local-com-access-control is enabled, but no user-defined services not grants configured
5. Minor :  Migration to pytatoo 3.4 + Correct implementation of tests
            UT - GrantParserPIPC,GrantParserSomeIP,IamFlatcfgReader
            Fix extended SCA

*****
2.1.0
*****

1. New feature: No new feature
2. End User Impact: No Impact
3. Documentation Status: No new feature
4. Defect Fix : #62331-Failed testcases in BT's are not detected in TEST stage in pipeline
5. Minor : Support FindService with ANY

*****
2.0.0
*****

1. New feature: Spliting of IsGrantExists into three -  Interface for -Offerservice,FindService and other RequiredComponents
2. End User Impact: User need to use speperate interface for Offer , Find and Service Elements
3. Documentation Status: Documented
4. Defect Fix : Fixed #  62074-  GIDs used in ARXML for IPC-Explicit are incorrect.

*****
1.0.2
*****

1. New feature:  Exporting missing header files of IAM library.
2. End User Impact:  “NO Impact” as IAM is not integrated with COM
3. Defect fix  : Fixed # 61604 Interface to check the Grant is made constant
4. Documentation Status: “Not Documented”- The story for user documentation is planned with #56230

*****
1.0.1
*****

1. New feature:  Exporting DSL and header files of IAM library.
2. End User Impact:  “NO Impact” as IAM is not integrated with COM
3. Documentation Status: “Not Documented”- The story for user documentation is planned with #56230

*****
1.0.0
*****

1. New feature: Interfaces provided to Instantiate IAM object and check for Grant Exist for Local PIPC.
2. End User Impact:  “NO Impact” as IAM is not integrated with COM
3. Documentation Status: “Not Documented”- The story for user documentation is planned with #56230
