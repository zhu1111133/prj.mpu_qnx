UCMDependancy
=============

.. test_spec:: UCMDependancy
	:id: TS_BT_UCMDEPENDANCY_REMOVAL_REVIEW
	:status: accepted
	:tests: SB_EXE_CRYPTO_DAEMON, SWS_CRYPT_EXT_10000

Test Specification to review the code changes introduced to remove the UCM dependancy from Crypto Stack.

| **<Test Scope>**
|   Verification of the requirement by code review

| **<Test Design>**
|   The following requirement is verified against implementation

|   **<Verification>**
|               - [:need:`SWS_CRYPT_EXT_10000`] Remove UCM dependancy from crypto stack
|       The implementation can be verified by code review as the changes are build script changes. The build can be verified in pipeline and all existing testcases shall pass

| **<Test Case: Pull Request ID - 11532>**
|   Requirements are verified by the Pull Request ID: https://dev.azure.com/bosch-cap/VRTE-Solution-PRJ4/_git/sec-aap-crypto-common_bdc-sync_fork/pullrequest/11532
