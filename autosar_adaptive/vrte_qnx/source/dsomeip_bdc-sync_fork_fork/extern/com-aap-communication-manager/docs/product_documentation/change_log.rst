##########
Change Log
##########

COM Release TBD
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

Defect fixes:

Minor:

COM Release 11.3.3
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

Defect fixes:

Minor:

- TASK 75555: introduction of Conan option "safety" for safety builds

COM Release 11.3.2
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

Defect fixes:

Minor:

- TASK 74864: Update of OSS license information for test package recipes
- PROBLEM 75082: Address incomplete mapping issue in vrte_fs, preventing retrieval of tlvStructCppDataDefinitionMap


COM Release 11.3.1
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

Defect fixes:

Minor:

- TASK 74280: Fix for SCA warnings (Coverity & Astree)
- PROBLEM 74345: Binaries and deployment ruleset missing in .bintest conan package


COM Release 11.3.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

- FEATURE 61754: Implementation of structs TLV

Defect fixes:

Minor:

- TASK 74088: Disable docu build for someip gateway pipeline


COM Release 11.2.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

Defect fixes:

- PROBLEM 73715: Missing support for ara::com connection thread-pool size for processes using implicit IPC

Minor:

- STORY 64989: Document new behavior for Methods and provide user example
- TASK 73551: Fix clang error leading to SCA error
- TASK 71970: Update vscode tasks.json for ara-dev
- PROBLEM 72472: SCA violation OVERRUN in ObjectStorage
- STORY 61355: Rework requirement SWS_CM_EXT_10088, SWS_CM_EXT_10226, SWS_CM_EXT_10098
- STORY 61357: Rework requirement SWS_CM_EXT_10262, SWS_CM_EXT_10283, SWS_CM_EXT_00264
- STORY 61358: Rework requirement SWS_CM_EXT_10280, SWS_CM_EXT_10258, SWS_CM_EXT_10281
- STORY 61359: Rework requirement SWS_CM_EXT_10275, SWS_CM_EXT_10276, SWS_CM_EXT_00259
- STORY 61360: Rework requirement SWS_CM_EXT_00255, SWS_CM_EXT_10270, SWS_CM_EXT_10274
- STORY 61361: Rework requirement SWS_CM_EXT_00253, SWS_CM_EXT_00254, SWS_CM_EXT_10269
- STORY 68337: Rework requirement PRS_E2E_00323/00828 E2E API and SWS_CM_EXT_90401
- STORY 70226: Rework requirement STK_CM_00316 (GetSubscriptionState) create test
- STORY 73450: Rework requirement SWS_CM_EXT_90461
- TASK 73834: SWS_CM_EXT_10363 is implemented, but not verified
- STORY 62132: Impact analysis for TLV changes


COM Release 11.1.1
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

Defect fixes:

- DEFECT 73594: Connection refused by the arapipcd for already connected processes

Minor:

- TASK 73598: Add test scripts needed for the new Yocto Kirkstone variant rollout


COM Release 11.1.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

- STORY 70164: Implementation of configurable preallocation of Listener Threads (part 2)
- FEATURE 44181: Implementation of platform logging for PIPC

Defect fixes:

- PROBLEM 72980: Investigate and Resolve SIGABRT Error in BT_Fields Test
- PROBLEM 71660: Set user and password based on variant to resolve test framework problem for Kirkstone rollout
- DEFECT 72575: COM does not recover properly from abort
- PROBLEM 73101: MethodServerSerialized_UT fails on main

Minor:

- STORY 61368: Rework requirements SWS_CM_EXT_90494, SWS_CM_EXT_90472, SWS_CM_EXT_90496
- STORY 61363: Rework requirements SWS_CM_EXT_10441, SWS_CM_EXT_10443, SWS_CM_EXT_10333, SWS_CM_EXT_10360
- STORY 69121: Remove heap usage for S2S proxy events
- STORY 61371: Rework requirements SWS_CM_EXT_90489, SWS_CM_EXT_90490, SWS_CM_EXT_90491
- STORY 61413: Analyze and clean up unreachable code in FTL files
- STORY 69116: Remove heap allocations in S2SEventPublisher/S2SSerializer
- STORY 59996: Add automatic check to detect any undocumented usage of forbidden keywords like std::abort()
- STORY 68960: Fix A18-5-8 SCA warning
- STORY 68957: Fix A0-1-1 SCA warnings
- STORY 70040: Update to SWE pipeline template 11.x
- STORY 68949: Fix remove_max_maintainable_code_lines SCA warnings (Astree): COM (incl. ftl generated code)
- STORY 68968: Fix AUTOSAR M0-5-15 SCA warnings (Coverity): COM (incl. ftl generated code)
- STORY 61353: Rework requirement SWS_CM_EXT_90422, SWS_CM_EXT_00162
- STORY 70519: Prepare migration to vrte_fs 10.16
- STORY 68548: Improve CT coverage for FTL files: (ServiceMapping, ServiceS2SSerializer, ServiceSerializer)
- STORY 62768: Separately scan the someip-domain-gateway sources in terms of SCA and Code Coverage with QM profiles


COM Release 11.0.4
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

Defect fixes:

Minor:

- TASK 73321: Update to SWE pipeline template version 10.2.0


COM Release 11.0.3
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

Defect fixes:

Minor:

- TASK 72683: Update to variant_config_sets 2.19


COM Release 11.0.2
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

Defect fixes:

- DEFECT 71729: Waiting for Method-Calls to finish is done at the wrong place.

Minor:


COM Release 11.0.1
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

Defect fixes:

- PROBLEM 71262: bad_function_call exception in MethodServerSerializedBase::writeAppErrorOutput() for field getters/setters.

Minor:


COM Release 11.0.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

- STORY 64139: Support E2E for application errors in case of SOMEIP communication.
- STORY 65392: Added IPC deployment for gateway SecOC services, refer to :ref:`IPC_DEPLOYMENT_SECOC_SERVICES`.
- STORY 65384: Pre-allocation of listener threads to avoid heap usage during kRunning, refer to :ref:`CONFIGURATION_ALLOC_MODE_LISTENER_THREADS`.

Defect fixes:

- DEFECT 66157: Service Discovery findServiceId collision.
- DEFECT 66159: SD server does not cleanup correctly on process disconnect.
- DEFECT 69544: Remove recursion from createProxy & createSkeleton.

Minor:

- STORY 64629: Replace flatbuffers flatc with vrte_fs flatc
- STORY 65663: Update to gcc11 to prepare for yocto-kirkstone
- TASK 33297: Conan recipe cleanup for package 'com-communication-manager'
- STORY 66035: Added the infrastructure possibility to execute examples for heap measurement and get the reports.
- STORY 62163: Replaced throw with abort outside of constructors.
- STORY 65253: [PIPC] Update to return an error if no subscriber with free slots is available.
- PROBLEM 66966: Fixed sporadically failing BT
- STORY 66126: Heap-Free Service and Instance Handling on sd::Server side
- STORY 62705: Add heap examples for s2s and e2e configuration
- TASK 67995: Analyse and fix possible nullptr dereferences in event subscriber class
- STORY 65129: Create example for arapipcd heap measurements
- STORY 62705: Create example for someip heap measurements
- PROBLEM 67791: Allow code to compile with C++17
- STORY 56821: Update for redesign of the Command class to prevent undefined behaviour
- TASK 66958: Adding fault injection BT for service interface mismatch
- STORY 64330: Redesign commandQueue to use a fixed size queue instead of std::queue in order to avoid heap allocation
- STORY 56824: Update for redesign of SamplePtr to prevent undefined behaviour
- STORY 62004: Analyse and fix possible nullptr dereferences in stdout_forwarder.hpp
- STORY 66131: Heap-free Find Service handling
- PROBLEM 67888: Add someipdeployment constraints to ecucfgdsl.
- STORY 61904: Analyse and fix possible nullptr dereferences in SkeletonFactory
- STORY 61929: Analyse and fix possible nullptr dereferences in various classes
- STORY 64876: Fix MethodClientSerialized map to use maxslots + BT for methods maxslots
- STORY 64992: Add core memory resource for continuations 
- TASK 68943: Update to dsomeip 10.0.0 and exm-executionclient-lib 8.0.0
- PROBLEM 67373: Documentation of shutdown behavior of Proxy and Skeleton, refer to :ref:`SHUTDOWN_PROXIES_SKELETONS`.

Known limitations:

For the heap removal new limitations were introduced, see :ref:`PERMANENT_LIMITATIONS`.


COM Release 10.5.5
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

Defect fixes:

Minor:

- Updated core-types major version to 4


COM Release 10.5.4
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

Defect fixes:

Minor:

- Updated crypto-daemon major version to 9


COM Release 10.5.3
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

Defect fixes:

Minor:

- Updated variant config version to 2.18.x


COM Release 10.5.2
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

Defect fixes:

Minor:

   - WI 66642: Fix pipeline by updating EXM include guard


COM Release 10.5.1
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

Defect fixes:

Minor:

   - STORY 55402: Adding COM BT and COM documentation for Slow Event Receivers and maxslotsperpublisher/maxslotspersubscriber.
   - WI 61747: Updated product documentation for IAM feature
   

COM Release 10.5.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

   - STORY 60700: IAM - Dead Component BT and Field-behaviour
   - STORY 60692: IAM - Provider grant check

Defect fixes:

Minor:

   - Update documentation for configuration and integration: Add synchronous calls between user-process and ``arapipcd`` or ``someip_domain_gateway``.
   - STORY 60702: IAM - Created FindService grant check BT
   - STORY 57884: Add BT to verify that an app can correctly register itself at arapipcd after a restart because of a crash.
   - STORY 60704: IAM - Created ProxyConstruction FindService grant check BT


COM Release 10.4.1
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

Defect fixes:

Minor:

   - Update to exm-executionclient-lib 7.x


COM Release 10.4.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

   - STORY 60703: IAM - Apply Proxy creation grant check during Proxy construction
   - STORY 60697: IAM - Perform User registration grant check in arapipcd
   - STORY 60699: IAM - Apply grant check for method callers
   - STORY 60698: IAM - Apply grant check for event receivers

Defect fixes:

   - DEFECT 64092: Fix unaligned access of onPipcHasSubscribersTid in EventPublisherDelegate on ARM.
   - DEFECT 63873: Fix that if the LengthField value of String is smaller than BOM and Termination(0x00), illegal memory access occur.

Minor:

   - Import of relevant TPS manifest sections
   - Requirement refinements
   - PROBLEM 63156: Added test for duplicate Skeleton construction for SomeIP and IPC deployment
   - STORY 59553: Add and update requirements for the slow event receiver scenario
   - WI 63017: Improve logging for shm_open sporadic fail
   - Quality improvements, specifically SCA fixes
   - STORY 60691: Created IAM-BT environment and an OfferService grant check BT


COM Release 10.3.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

   - STORY 60690: IAM - Apply OfferService grant check during Skeleton construction
   - STORY 60701: IAM - Apply grant check during Start/FindService request
   - STORY 58255: Add support for structs without members as datatype

Defect fixes:

   - DEFECT 62728: FindService uses wrong default VERSION-DRIVEN-FIND-BEHAVIOR
   - DEFECT 63126: Crash when executing future lambda in context of .then()

Minor:


COM Release 10.2.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

Defect fixes:

   - DEFECT 57416: Com failing to compile with -O2.
   - DEFECT 57916: Fix tuple with non trivial types.
   - DEFECT 61881: Fixed wrong startup behavior of arapipcd.
   - PROBLEM 60473: App segfaults if COM Client config file is missing.
   - PROBLEM 35359: Fix Relation operators issue for InstanceIdentifier.
   - PROBLEM 40896: Service is offered without the correct deployment configuration on the specific target machine.

Minor:

   - Introduction of AUTOSAR SWS CM requirements as stakeholders requirements and related restructuring of COM requirements.
   - Quality improvements.
   - Infrastructure adaptations for code coverage measurements.


COM Release 10.1.1
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

Defect fixes:

Minor:
   - Update variant_config version to [~2.17.0]


COM Release 10.1.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

Defect fixes:

Minor:

   - Quality improvements (SCA cleanup, increased code coverage).
   - Introduction of specific IPC requirements.


COM Release 10.0.1
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

Defect fixes:
   - PROBLEM 59410: Size annotation was not read correctly for fire and forget methods.
   - DEFECT 59150: Fix "Local failure has been detected by the network binding" when repeatedly invoking ara::com Method.

Minor:


COM Release 10.0.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

- COM Client file config. See :ref:`CONCEPT_ROLLOUT_IPC_DEPLOYMENT`.
- Explicit IPC deployment. See :ref:`CONCEPT_ROLLOUT_IPC_DEPLOYMENT`.
- Methods with VOID returns.

Defect fixes:

- DEFECT 54722: `<skeletonInstance>.Send(data)` and `<skeletonInstance>.Update(data)` didn't return an error in case the service was not offered.
- PROBLEM 57697: Fixed too many InstanceSpecifiers generated. When using composition, Users must set PortPrototypeInExecutableInstanceRef.contextComponentPrototype in correct order. This will affect Users that currently use composition and did not have set PortPrototypeInExecutableInstanceRef.contextComponentPrototype.
- DEFECT 57887: In case of ProfileCheckStatus == kError, a value (Result::FromValue) instead of an error (Result::FromError) was returned with a nullptr. Trying to access the value led to a crash of the application.

Minor:

- STORY 58993: Corrected safety_level from QM to ASIL-B for binaries :need:`SB_EXE_ARAPIPCD` and :need:`SB_LIB_PIPC`.
- STORY 58993: Corrected safety_level from QM to ASIL-B for requirements :need:`SWS_CM_EXT_10447_1`, :need:`SWS_CM_EXT_10308`, :need:`SWS_CM_EXT_10428_1`, :need:`SWS_CM_EXT_10430` and :need:`SWS_CM_EXT_10370`.
- STORY 58993: Decision to split requirements :need:`SWS_CM_EXT_10308` and :need:`SWS_CM_EXT_10430`.


COM Release 9.2.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

Defect fixes:

Minor:

- Applied changes for core-types 3.0.0 compability


COM Release 9.1.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

Defect fixes:

Minor:

- Maximum number of ara::com processes that can run in the same machine increased from 64 to 255.


COM Release 9.0.1
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

Defect fixes:

- DEFECT 55024: Skeleton pure virtual functions were generated incorrectly if the "out" arguments were specified first in .hadl files. 
- DEFECT 55009: fix introduces an updated mechanism to adjust the stride size of a sample. A User can pass a sample size with HADLs @size annotation, which is not a multiple of eight now. PIPC will allways round up to a multiple of eight. 

Minor:

COM Release 9.0.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

- Support for transmitting and receiving application errors as possible Method result via IPC and SOMEIP communication. See :doc:`interaction/interaction` for further details on application error usage.
- Changed the composition of InstanceSpecifiers. Old instance specifier Executable/RootSwComponentPrototype/CompositionSwComponent/SwComponentPrototype/CompositionSwComponent/SwComponentPrototype/.../AdaptiveApplicationSwComponentType/PortPrototype . New instance specifier : Executable/RootSwComponentPrototype/SwComponentPrototype/SwComponentPrototype/.../PortPrototype.

Defect fixes:

Minor:
- Skeleton and Proxy Methods' generated arguments now have the actual name passed from the configuration files instead of input0...N.
- Crypto package split


COM Release 8.5.1
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

Defect fixes:

Minor:

- Updated Conan package generation that the user_info includes the updated ecucfgdsl path.


COM Release 8.5.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

- Enable user config for a number of chunks in P-IPC
- Subscription sample count limit is now supported

Defect fixes:

- DEFECT 50385: User segment registry becomes full if the same proxy is constructed and destructed multiple times

Minor:


COM Release 8.4.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

Defect fixes:

Minor:

- Revert temporary usage of a feature-branch version of the VariantDataPackage from non-stable channel to roll out the new vrte_fs_processor_cli version.


COM Release 8.3.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

Defect fixes:

Minor:

- Update to com-someip 9.x


COM Release 8.2.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

Defect fixes:

Minor:

- Moved the SecOC structs & enums from global namespace to ara::com::secoc (acc. to SWS_CM_11283)
- Disabled ara_com_CT. This test was intended to verify the synchronization of setting and reading the process identifier environment variable between EXM and PIPC.
  The previous assumption that EXM defines and sets the PROCESSIDENTIFIER is wrong. Therefore the user must configure the PROCESSIDENTIFIER in the execution manifest arxml.


COM Release 8.1.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

Defect fixes:

- DEFECT 47687 - deadlock when there is a onSomeIpAvailabilityChange() and onSocketOffline() at the same time.
- DEFECT 48366 - not all messages were received by the daemon.
- DEFECT 48367 - The p-ipc user registry was getting full if proxies were created and destroyed.

Minor:

- USER STORY 28558 - The maxSampleCount of COM's AUTOSAR subscribe API is now natively supported by PIPC, called maxSubscriptionSampleCount. A Provider sends Loans just to those Subscribers which have free Sample Slots.


COM Release 8.0.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

Defect fixes:

Minor:

- The mechanism for detecting process shutdowns has been reworked and support for OS netlink sockets is not required anymore.
- Updated PIPC Migration Notes: Added maximum number of processes and services.
- Update to core-types 2.x; log-framework-if 5.x; com-someip 8.x; exm-executionclient-lib 6.x; secoc-lib 6.x; flatcfg-lib 5.x


COM Release 7.1.1
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

Defect fixes:

Minor:

- Update of p-ipc submodule with corrected exported CMake targets.


COM Release 7.1.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:
- Enum Datatypes used in a S2S deployment mapping are supported now. Also Arrays of Enums as long as the Basetype is uint8_t (see SWS_COM_00675).

Defect fixes:

- DEFECT-44191: Sending S2S Event fails when multiple Service Interfaces have the same namespace, instance ID, and event name but different signal name.
- DEFECT-FIX-27179/FEATURE-38512: Support for Fields, that an Event is sent once a User subscribed successfully. It implements Point 1 of SWS_CM_EXT_00120 and PRS_SOMEIP_00909. 

Minor:

- arapipcd on Linux can now be accessed by apps without root rights. If you want to execute user apps without root on Linux or QNX, make sure that you are allowed to lock memory (mlock sys call).
- Removed the limitation that implementation datatype namespaces need to be all-lowercase. But, this limitation had actually already been resolved in COM Release R23-01.
- Removed outdated limitation regarding: Service Interfaces with the same short name but located in different namespaces cannot be used
- Removed iox ac3log from the public headers
- Removed event group parsing from COM flat buffer.
- Update com-someip version 7.x.
- Update arxmls for vrte_fs 8.x.
- Add virtual destructors for Proxy and Skeleton base classes. This avoids undefined behavior when destroying an instance of a derived class through a pointer to the base class.


COM Release 7.0.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

- E2E protection for fields is now supported, for further information which profiles are supported refer to known limitations.
- Updated to flatbuffers 4.x: flatbuffers, flatbuffers-lib, flatcfg-lib.

Defect fixes:

Minor: 

- Updated com-someip version 6.x.


COM Release 6.3.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

Defect fixes:

- AZB-43402: Array length field has the correct size when configuration is missing. 

Minor: 

- E2E protection for FireAndForget methods with void input is now supported.


COM Release 6.2.1
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

Defect fixes:

Minor: 

- Fixed an issue where a Field with just a notifier configured resulted in not compilable code.
  The issue is minor, because the issue is fixed before it was pushed to an external release.


Additional Notes for the xAAP-Release R23-04
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Deprecated ac3log: We will remove the ac3log (old Iceoryx logging mechanism) with the next release
Changed SDG for size (of events, methods, fields): Current release understands old and new definitions, the next release only the new. Regeneration of arxml from hadl needed.


COM Release 6.2.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

Defect fixes:

Minor: Test updates


COM Release 6.1.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

Defect fixes:

- DEFECT 36992: It is now possible to have methods cofigured with > 120MB (as long as the operating system is also configured to allow creation of such large shm files). 
- DEFECT 41067: Fixed problem that size annotation was not read successfully from arxml files, that were generated by newer adaptive tools from .hadl files. Older arxml files are still supported, but it is recommended that users regenerate their arxmls, that contain size annotation in .hadl, with newer adaptive tools (version 7.0.0 or above).

Minor:


COM Release 6.0.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

Defect fixes:

Minor:

- Removed ProcessNextMethodCall(ExecutorT &&) due to unclear requirements.
- Secoc dependency update


COM Release 5.2.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

Defect fixes:

Minor:

- Changed to new vrte_fs processor version 7.0.0. It fixes the configuration and generation of Enums and Bit-fields. Please see the Known Limitations regarding Bit-fields.

COM Release 5.1.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:


Defect fixes:

- DEFECT-39336: It is now guaranteed, that Proxy/Skeleton APIs with InstanceSpecifiers work in all cases.
- DEFECT-38589: Fixed possible deadlock situation when constructing a Proxy within the FindServiceHandler.

Minor:

- Removed a workaround which allowed an unconfigured SOME/IP instance to be offered and found locally.
  Thus SOME/IP instances now need to be properly configured in all cases.


COM Release 5.0.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:


Defect fixes:


Minor:

- Major version update due to LOG major version update


COM Release 4.4.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

- It's now possible to configure fields with only set or get or notify (or any combination of these).
- Removed all old style casts. 


Defect fixes:

Minor:

- Documentation bugfix: Updated SWS_CommunicationManagement top level chapter to indicate correct AUTOSAR version R21-11, which was introduced in the R23-01 release already.


COM Release R23-01
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

- COM 4.3.0
    - Generated flatcfg files from COM are named com__SWCL_1_flatcfg.* instead of com_flatcfg now and don't have to be renamed manually anymore
- COM 4.2.0
    - Service Versioning
    - Parallel method execution of one skeleton method now works
    - User can configure ANY instance id for required services
- COM 4.0.0
    - User API changed to be compliant with R21-11
    - Removal of ara::runtime

Defect fixes:

COM Release R22-11
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

- SecOC for events
- Crashing processes are now detected properly and can register at arapipcd again when restarting
- Shmem segments used by Proxy Methods are now cleaned up properly when the Proxy is destroyed
- If a Proxy Method is called when the Skeleton side is not available, the call is now buffered and sent as soon as the connection is established.
  The first call is buffered - further calls will override this buffer and invalidate the previous call by setting its promise to an error

Defect fixes:

- Sporadic SEGFAULTs when destroying a Proxy or Skeleton, in which a component concurrently receives a message


COM Release R22-08
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Iceoryx is removed and replaced by PIPC, which also additionaly handles the method transport

- RouDi is no longer part of the delivery
- The new IPC-daemon is arapipcd which also handles IPC-method communication which was done by the GW in previous releases
- The serialized size of all input parameters of a method call or the serialized size of a method reply can now be defined by the user. (before we had a limit of 130KB)

COM Release R22-06
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New feature:

- E2E protection for Method with 4M profile

COM Release R22-04
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New features:

- Byteorder support for serialization
- E2E protection for S2S events

COM Release R22-01
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New feature:

- COM works with ara::com API in AUTOSAR R20-11 flavor

Defect fix:


Minor:

COM Release R22-01
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New feature:

- COM works with ara::com API in AUTOSAR R20-11 flavor

Defect fix:


Minor:



ARA::COM API Changes in R22-01
""""""""""""""""""""""""""""""

For the ara::com ``FindService`` call for proxies. You could write prior to R22-01

.. code-block:: cpp

   auto serviceHandles = proxyType::FindService(instance);

With R22-01 you have to refactor to something similar to:

.. code-block:: cpp

   auto serviceHandlesResult = proxyType::FindService(instance);
   if (!serviceHandlesResult.HasValue())
   {
      // handle error
   }
   auto serviceHandles = serviceHandlesResult.Value();

For the ara::com ``Allocate`` method of a data element in a skeleton. You could write prior
to R22-01:

.. code-block:: cpp

   auto l_topic = l_skeleton.DataElement.Allocate();

With R22-01 you have to refactor to something similar to:

.. code-block:: cpp

   auto allocate_result = l_skeleton.DataElement.Allocate();
   //unwrap the result-type
   auto l_topic = std::move(allocate_result).Value();

COM Release R21-10
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

New feature:

- COM works with configuration files in the AUTOSAR R20-11 flavor
- Functionality still following AUTOSAR R19-11 APIs
- All method modes (kPoll, kEvent, KEventSingleThreaded) now supported
- ...

Defect fix:


Minor:


COM Release R21-08
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

- VRTE functionality in the flavor of AUTOSAR R19-11


COM-SOMEIP Release 2.0.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT2.0.0

New feature:

- Implementation of VLAN Priority.


COM-SOMEIP Release 1.3.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT1.3.0

New feature:

- Support validation of events and field notifiers to eventgroup assignment.

Defect fix:

- Support receiving empty event (empty struct, sizeOfStructLengthField = 0).

Minor:

- Remove ecucfg-lib from dependencies.


COM-SOMEIP Release 1.2.1
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT1.2.1

Minor:

- Switch to caret ranges for Conan dependencies.


COM-SOMEIP Release 1.2.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT1.2.0

Minor:

- Support core-types/[~1.2.0]


COM-SOMEIP Release 1.1.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT1.1.0

Minor:

- Support core-types/[~1.1.0]


COM-SOMEIP Release 1.0.3
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT1.0.3

Defect fix:

- Revert requirement for core-types/[~1.1.0]

Minor:

- Support core-types/[~1.0.2]


COM-SOMEIP Release 1.0.2
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT1.0.2

Defect fix:

- Fix REQUEST_RESPONSE_DELAY handling for PRS_SOMEIPSD_00417, PRS_SOMEIPSD_00419.
- When using FindService with any InstanceId, availability_handler is now called immediately.

Minor:

- Support core-types/[~1.1.0]


COM-SOMEIP Release 1.0.1
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT1.0.1

New feature:

- Support SomeIpBurstTransmission

Defect fix:

- Fix SD behavior when reboot detected

Minor:

- add AA and SD JSON constraints
