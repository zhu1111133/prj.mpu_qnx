Change log
##########

[x.y.z]
*******************************************************************************

**New Feature:**


**Defect Fixes:**


**Minor:**

[3.4.3]
*******************************************************************************

**New Feature:**


**Defect Fixes:**

**Minor:**

- TASK 75526: add safety option to conan recipe


[3.4.2]
*******************************************************************************

**New Feature:**


**Defect Fixes:**

**Minor:**

- TASK 74379: Fix cyclic dependency of pipc-sa test dependencies


[3.4.1]
*******************************************************************************

**New Feature:**


**Defect Fixes:**

**Minor:**

- TASK 74280: Fix for SCA warnings (Coverity & Astree)


[3.4.0]
*******************************************************************************

**New Feature:**


**Defect Fixes:**


**Minor:**

- STORY 59569: Create tests for the new stand alone socket requirements for pipc
- TASK 73757: Fix standard report issues for requirements verification
- SCA warning fixes


[3.3.2]
*******************************************************************************

**New Feature:**


**Defect Fixes:**


**Minor:**

- TASK 73598: Add test scripts needed for the new Yocto Kirkstone variant rollout


[3.3.1]
*******************************************************************************

**New Feature:**


**Defect Fixes:**

- DEFECT-FIX 73596: Fix connection refused by the arapipcd for already connected processes

**Minor:**


[3.3.0]
*******************************************************************************

**New Feature:**


**Defect Fixes:**

- DEFECT-FIX 72786: Clean up listener socket on process disconnect

**Minor:**

- STORY 59608: Implement Memory Allocation Tests
- STORY 60059: Add constraints of PIPC-SA usage documentation
- TASK 72645: Fixes to support yocto kirkstone
- STORY 67362: Investigate all LOG_FATALs from PIPC
- STORY 70127: Replace std::abort with ara::core::abort()


[3.2.0]
*******************************************************************************

**New Feature:**

- STORY 70164: Implementation of configurable preallocation of Listener Threads (part 2)

**Defect Fixes:**


**Minor:**

- PROBLEM 68686: Removal of unnecessary volatile keyword
- STORY 59588: Addition of BTs for shmem requirements: SWS_PIPC_SA_00064, SWS_PIPC_SA_00046, SWS_PIPC_SA_00044
- TASK 71601: Update of SWS_PIPC_SA_00007
- STORY 59824: Tests for requirements translation of posix errno to return codes
- STORY 59996: Introduction of automatic check for forbidden keywords/phrases of source code
- STORY 70040: Addition of the pipc library and cmake files to the lib.dev component as preparation for SWE template 11 update
- PROBLEM 69675 & TASK 72326: Fix of P-IPC sphinx warnings and enabling of documentation build failure if warnings are present
- STORY 68957 & TASK 72700 : Fix of A0-1-1 SCA (coverity) warnings
- STORY 59587: Addition of BTs for stand alone access control list requirements
- STORY 60128: Addition of BT for concurrency property of Socket and MappedPtr
- TASK 72480: Change toString().data() back to .toString() since it is sufficient for the conversion from FixedString to StringView.


[3.1.1]
*******************************************************************************

**New Feature:**


**Defect Fixes:**


**Minor:**

- TASK 72683: Update to variant_config_sets 2.19


[3.1.0]
*******************************************************************************

**New Feature:**

- STORY 65384: Implementation of a preallocation of Listener Threads to prevent heap allocation
- STORY 67355: Define PIPC LogInterface

**Defect Fixes:**


**Minor:**

- STORY 56821: Redesign Command class to prevent undefined behaviour due to function pointer casts
- STORY 56824: Redesign SamplePtr to prevent undefined behaviour due to function pointer casts
- STOrY 62004: Analyse and fix possible nullptr dereferences in Logger.hpp and PublisherPtmpLayer.hpp
- PROBLEM 67769: Update the unittest and solve the sporadically missing coverage
- TASK 60879: Update Optional implementation in PIPC
- PROBLEM 68686 : Added mutex protection to getSubscriptionState method of SubscriberBase
- STORY 60122 : Fix create() method of Mapping




[3.0.0]
*******************************************************************************

**New Feature:**

- STORY 65105: Refactor utils::FixedString and utils::StringView to be heap free
- STORY 58513: Refactor PIPC to use the updated FixedString and StringView classes
- STORY 58412: Refactor AccessControlLists to be heap free. Impact for the User is described in :ref:`PIPC_SA_CONFIGURATION_ACL`.
- STORY 65253: Slow-Event-Receiver-Handling: Implement the fix for the dropped events without customer notification
- STORY 57496: Redesign DispatchEntry.hpp to prevent undefined behavior using function pointer casts

**Defect Fixes:**

- DEFECT-FIX 67366: Fix namespace mismatch in AccessControlList (pipc vs. pipc_sa) leading to build errors. Added compilation test.

**Minor:**

- PROBLEM 68372: Update for MappedPtr Class init sequences with default ctor + init() or explicit ctor
- PROBLEM 67791: Incompatibility of PIPC header and C++17
- PROBLEM 66712: BT proc_req is not running in PIPC pipeline
- PROBLEM 66713: CT for RPC component not complete
- PROBLEM 66720: BT pub_sub_loan_check_memory is not running in PIPC pipeline
- STORY 62003: Analyze and fix possible nullptr dereferences in PIPC DaemonBase
- STORY 63139: Analysis and concept documentation for a preallocation of Listener Threads in IPC to prevent heap allocation after reporting kRunning to EXM.
- SCA warning fixes
- Test method documentation for tests


[2.4.1]
*******************************************************************************

**New Feature:**


**Defect Fixes:**


**Minor:**

- Updated variant config version to 2.18.x


[2.4.0]
*******************************************************************************

**New Feature:**

- Story 60692: Implemented provider register grant check.


**Defect Fixes:**


**Minor:**


[2.3.0]
*******************************************************************************

**New Feature:**

- Story 60697: Moved IAM interface to COM, therefore removed it from PIPC. Implemented user register grant check.


**Defect Fixes:**

- Problems 64018, 63563: Fix for SCA errors in COM provided headers


**Minor:**

- WI 63017: Improve error logging and add mitigation for sporadic failures of shmem open on QNX
- Story 59553: Add requirements and architecture artifacts for the Slow Event Receiver Handling
- Story 60699: Add isGrantDenied mock for testing in COM
- Story 57667: Converted QNX specific UTs for QnxMp and Semaphore into CTs
- Quality improvements, specifically SCA fixes


[2.2.0]
*******************************************************************************

**New Feature:**


**Defect Fixes:**


**Minor:**

- Story 53160: A10-1-1 SCA cleanup
- Story 57884: Document pipcd resource cleanup
- WI 60164: Update documentation for psx component

[2.1.0]
*******************************************************************************

**New Feature:**


**Defect Fixes:**

- Defect 50385: Fixed daemon user segments.
- Defect 55009: Adjusted stride for LoanSubscriber and Publisher for Configuration parameter.
- Defect 54722: Fix for Send/Update after StopOffer don't return an error.
- Defect 59149: Fix end() functions used for iteration.
- Defect 57916: Fix tuple with non trivial types.

**Minor:**

- Feature 31421: Removal of SCA Warnings.
- Feature 50991: Removal of Coverity warnings.
- Feature 54402: Increase PIPC coverage to 100%.
- Story 45502: Provided mock for pimp::Socket and shmem:MappedPtr.
- Story 46442: Added BT to check the memory consumption based on the sample slots configuration.
- Story 48262: Extended server mocks to store registered executors.
- Story 49734: Added parameter for doc-generation-error detection.
- Story 51146: Increased max num of processes on P-IPC.
- Story 53675: Extended rpc reply messages to contain applicationError info.
- Story 58413: Added documentation for existing LinuxUds BT.
- Story 54995: Added mocks for increase coverage of pipc daemon.
- Story 59428: Added license info to conanfile-sa.py.
- Story 49779: Added requirements for Thread safety.
- Story 49780: Added requirements for Error Handling.
- Story 49783: Added requirements for client functionality.
- Story 60687: Added IAM Checker interface.
- Story 61201: Added mapping of sockets to the UID of the Communication Partner.
- Story 59162: Added base for new CodeCoverage solution for PIPC.
- Story 57417: Enabled COM O2 optimizations
- WI 50621: Added sample slots parameter in rpc clients and servers mocks.
- WI 52147: Enabled standard reports for pipc.
- WI 34020: Improved daemon performance.
- WI 33966: Added BT to cover ProviderOnlineNotification was not sent case.
- WI 43243: Added missing "isOffering" to Mock_Provider.
- WI 55056: Added logger output due to fmea finding.
- WI 56761: Updated swe-aap template version to 7.3.0.
- WI 50492: Updated swe template to version 8.
- WI 59401: Updated swe template to version 9.
- WI 58909: Updated lock_guard code section to be block scope.
- WI 62029: Updated variant_config to use latest 2.x.y.
- WI 49597: Fixed shmem permissions.
- WI 49348: Fixed issues related to maxslotsperpublisher and maxslotspersubscriber having different values.
- WI 48473: Fixed unparenthesized binary logop.
- WI 52209: Fixed the namespace of the MpScQueue mock to correspond to the real namespace of MpScQueue.
- WI 56927: Fixed docu generation index html.
- WI 52719: Fixed undefined behaviour in loanSamplePtrDeleter.


[2.0.0]
*******************************************************************************

**Added:**

- Public API for access control list in pipc-sa.
- Gettter for the file descriptor in shmem::MappedPtr class.

**Changed:**


**Fixed:**


[1.0.1]
*******************************************************************************

**Added:**


**Changed:**


**Fixed:**

- Corrected install destinations for pipcTargets.cmake and pipcConfig.cmake. This way the _IMPORT_PREFIX is calculated instead of hard-coded.


[1.0.0]
*******************************************************************************

Initial release of pipc and pipc-sa.

**Added:**


**Changed:**


**Fixed:**


Defect 36992: Large size data (over 100MB) can not be transferred
  In case the method was configured with 120MB, the daemon will try to create a shm file with the size of 120 * 2 * 20 = 4800MB, which was 
  larger than an uint32_t. Changed segmentSize type from uint32_t to size_t

Defect 40472: Processing a method response with concurrent client disconnect leads to a segfault
  The sample storage related to the RPC client is now closed after there are no more references to it.
  Also the sample storage was not closed properly previously but only lazily re-opened when a new client connects, this is also fixed now.
