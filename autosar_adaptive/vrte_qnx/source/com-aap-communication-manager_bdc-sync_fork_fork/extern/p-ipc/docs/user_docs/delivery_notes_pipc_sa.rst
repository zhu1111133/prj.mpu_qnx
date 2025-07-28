Delivery Notes
##############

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


[3.3.2]
*******************************************************************************

**New Feature:**


**Defect Fixes:**


**Minor:**

- Internal infrastructure changes only, no impact on pipc-sa


[3.3.1]
*******************************************************************************

**New Feature:**


**Defect Fixes:**


**Minor:**

- COM related changes only, no impact on pipc-sa


[3.3.0]
*******************************************************************************

**New Feature:**


**Defect Fixes:**


**Minor:**

- STORY 59608: Implement Memory Allocation Tests
- STORY 60059: Add constraints of PIPC-SA usage documentation


[3.2.0]
*******************************************************************************

**New Feature:**


**Defect Fixes:**


**Minor:**

- STORY 59588: Addition of BTs for shmem requirements: SWS_PIPC_SA_00064, SWS_PIPC_SA_00046, SWS_PIPC_SA_00044
- TASK 71601: Update of SWS_PIPC_SA_00007
- STORY 59824: Tests for requirements translation of posix errno to return codes
- STORY 59587: Addition of BTs for stand alone access control list requirements
- STORY 60128: Addition of BT for concurrency property of Socket and MappedPtr

[3.1.1]
*******************************************************************************

**New Feature:**


**Defect Fixes:**


**Minor:**

- TASK 72683: Update to variant_config_sets 2.19


[3.1.0]
*******************************************************************************

**New Feature:**


**Defect Fixes:**


**Minor:**

- STORY 60122 : Fix create() method of Mapping


[3.0.0]
*******************************************************************************

**New Feature:**

- Story 65105: Refactor utils::FixedString and utils::StringView to be heap free
- Story 58513: Refactor PIPC to use the updated FixedString and StringView classes
- Story 58412: Refactor AccessControlLists to be heap free. Impact for the User is described in :ref:`PIPC_SA_CONFIGURATION_ACL`.

**Defect Fixes:**

- DEFECT 67365: Fix namespace mismatch in AccessControlList (pipc vs. pipc_sa) leading to build errors. Added compilation test.

**Minor:**

- PROBLEM 68372: Update for MappedPtr Class init sequences with default ctor + init() or explicit ctor


[2.4.1]
*******************************************************************************

**New Feature:**


**Defect Fixes:**


**Minor:**

- COM related changes only, no impact on pipc-sa


[2.4.0]
*******************************************************************************

**New Feature:**


**Defect Fixes:**


**Minor:**

- COM related changes only, no impact on pipc-sa


[2.3.0]
*******************************************************************************

**New Feature:**


**Defect Fixes:**


**Minor:**

- COM related changes only, no impact on pipc-sa


[2.2.0]
*******************************************************************************

**New Feature:**


**Defect Fixes:**


**Minor:**

- COM related changes only, no impact on pipc-sa


[2.1.0]
*******************************************************************************

**New Feature:**


**Defect Fixes:**


**Minor:**

- Story 49779: Added requirements for Thread safety.
- Story 49780: Added requirements for Error Handling.
- Story 49783: Added requirements for client functionality.
- General quality improvements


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
