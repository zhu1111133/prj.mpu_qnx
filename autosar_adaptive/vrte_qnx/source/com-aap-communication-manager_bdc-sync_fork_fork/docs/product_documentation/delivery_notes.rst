##############
Delivery Notes
##############

Release rxx-yy
~~~~~~~~~~~~~~

New feature(s)

Defect fixes

Minor Changes

Included versions

- from x.y.z to x.y.z, see :doc:`change_log`


Release r24-08
~~~~~~~~~~~~~~

New feature(s)

- Added configurability for pre-allocation of listener threads, refer to :ref:`CONFIGURATION_ALLOC_MODE_LISTENER_THREADS`.
- Implementation of platform logging for PIPC
- Added support for :ref:`STRUCT_TLV`

Defect fixes

- DEFECT 72575: COM does not recover properly from abort
- DEFECT 73594: Connection refused by the arapipcd for already connected processes

Minor Changes

- STORY 64989: Document new behavior for Methods and provide user example
- STORY 69121: Remove heap usage for S2S proxy events
- STORY 69116: Remove heap allocations in S2SEventPublisher/S2SSerializer
- STORY 68960: Fix A18-5-8 SCA warning
- STORY 68957: Fix A0-1-1 SCA warnings
- STORY 68949: Fix remove_max_maintainable_code_lines SCA warnings (Astree): COM (incl. ftl generated code)
- STORY 68968: Fix AUTOSAR M0-5-15 SCA warnings (Coverity): COM (incl. ftl generated code)
- PROBLEM 72472: Fix SCA violation OVERRUN in ObjectStorage
- TASK 73551: Fix clang error leading to SCA error

Included versions

- from 11.0.3 to 11.3.3, see :doc:`change_log`


Release r24-06
~~~~~~~~~~~~~~

New feature(s)

- Support E2E for application errors in case of SOMEIP communication.
- STORY 65392: Added IPC deployment for gateway SecOC services, refer to :ref:`IPC_DEPLOYMENT_SECOC_SERVICES`.
- STORY 65384: Pre-allocation of listener threads to avoid heap usage during kRunning, refer to :ref:`CONFIGURATION_ALLOC_MODE_LISTENER_THREADS`.

Defect fixes

- DEFECT 66157: Service Discovery findServiceId collision.
- DEFECT 66159: SD server does not cleanup correctly on process disconnect.
- DEFECT 69544: Remove recursion from createProxy & createSkeleton.
- PROBLEM 71262: bad_function_call exception in MethodServerSerializedBase::writeAppErrorOutput() for field getters/setters.
- DEFECT 71729: Waiting for Method-Calls to finish is done at the wrong place.

Minor Changes

- STORY 65663: Update to gcc11 to prepare for yocto-kirkstone
- TASK 33297: Conan recipe cleanup for package 'com-communication-manager'
- STORY 62163: Replaced throw with abort outside of constructors.
- PROBLEM 67791: Allow code to compile with C++17
- PROBLEM 67888: Add someipdeployment constraints to ecucfgdsl.
- PROBLEM 67373: Documentation of shutdown behavior of Proxy and Skeleton, refer to :ref:`SHUTDOWN_PROXIES_SKELETONS`.

Included versions

- from 10.5.3 to 11.0.2, see :doc:`change_log`


Release r24-04
~~~~~~~~~~~~~~

New feature(s)

- Add support for using structs without members as datatype in hadl
- Local Identity Access Management (Local IAM). See :ref:`INTERACTION_LOCAL_IAM`.
- Handling of slow Event receivers to not affect other Event receivers. See :ref:`CONFIGURATION_SLOW_EVENT_RECEIVERS`.

Defect fixes

- DEFECT 57916: Fix tuple with non trivial types.
- DEFECT 61881: Fixed wrong startup behavior of arapipcd.
- DEFECT 62728: FindService uses wrong default VERSION-DRIVEN-FIND-BEHAVIOR
- DEFECT 63126: Crash when executing future lambda in context of .then()
- DEFECT 63873: Fix that if the LengthField value of String is smaller than BOM and Termination(0x00), illegal memory access occur
- PROBLEM 60473: App segfaults if COM Client config file is missing.
- PROBLEM 35359: Fix Relation operators issue for InstanceIdentifier.
- PROBLEM 40896: Service is offered without the correct deployment configuration on the specific target machine
- DEFECT 64092: Fix unaligned access of onPipcHasSubscribersTid in EventPublisherDelegate on ARM.


Minor Changes

Included versions

- from 10.2.0 to 10.5.2, see :doc:`change_log`

Release r24-01
~~~~~~~~~~~~~~

new features(s)

- COM Client file config. See :ref:`CONCEPT_ROLLOUT_IPC_DEPLOYMENT`.
- Explicit IPC deployment. See :ref:`CONCEPT_ROLLOUT_IPC_DEPLOYMENT`.
- Methods with VOID returns. The user of FireAndForget methods now has to annotate a *fireAndForget* keyword to the hadl description. See :ref:`COM_FIREANDFORGET_METHOD`.

Defect fixes

- DEFECT 54722: `<skeletonInstance>.Send(data)` and `<skeletonInstance>.Update(data)` didn't return an error in case the service was not offered.
- PROBLEM 57697: Fixed too many InstanceSpecifiers generated. When using composition, Users must set PortPrototypeInExecutableInstanceRef.contextComponentPrototype in correct order. This will affect Users that currently use composition and did not have set PortPrototypeInExecutableInstanceRef.contextComponentPrototype.
- DEFECT 57887: In case of ProfileCheckStatus == kError, a value (Result::FromValue) instead of an error (Result::FromError) was returned with a nullptr. Trying to access the value led to a crash of the application.
- PROBLEM 59410: Size annotation was not read correctly for fire and forget methods.
- DEFECT 59150: Fix "Local failure has been detected by the network binding" when repeatedly invoking ara::com Method.

Minor Changes

-

Included versions

- from 9.2.0 to 10.1.0, see :doc:`change_log`


Release r23-10
~~~~~~~~~~~~~~

New feature(s)

- Support for transmitting and receiving application errors as possible Method result via IPC and SOMEIP communication. See :doc:`interaction/interaction` for further details on application error usage.
- Changed the composition of InstanceSpecifiers. Old instance specifier Executable/RootSwComponentPrototype/CompositionSwComponent/SwComponentPrototype/CompositionSwComponent/SwComponentPrototype/.../AdaptiveApplicationSwComponentType/PortPrototype . New instance specifier : Executable/RootSwComponentPrototype/SwComponentPrototype/SwComponentPrototype/.../PortPrototype.
- Increased maximum number of ara::com processes which can run on the same machine increased from 64 to 255.

Defect fixes

- Defect-55024: Skeleton pure virtual functions were generated incorrectly if the "out" arguments were specified first in .hadl files. 
- Defect-55009: Introduction of an updated mechanism to adjust the stride size of a sample. A User can pass a sample size with HADLs @size annotation, which is not a multiple of eight now. PIPC will allways round up to a multiple of eight. 

Minor Changes

- Skeleton and Proxy Methods' generated arguments now have the actual name passed from the configuration files instead of input0...N.

Included versions

- from 9.0.0 until 9.1.0, see :doc:`change_log`
