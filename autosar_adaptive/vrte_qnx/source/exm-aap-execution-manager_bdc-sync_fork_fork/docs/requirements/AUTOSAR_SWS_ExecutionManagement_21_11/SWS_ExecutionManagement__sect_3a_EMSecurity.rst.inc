Security
========


.. _chap_3a_Truted_Plaorm__3ae216d3:

Trusted Platform
----------------

From a security perspective, it is essential that all software executed on the Adaptive Platform is trusted, i.e. the integrity and authenticity of the software is ensured. `Execution Management`_ - as the entity responsible for `process`_ creation - shall take over this task.

A key requirement for a trusted Adaptive Platform is a Trust Anchor on the `Machine`_ that is authentic by definition (hence that alternative name, "root of trust"). A Trust Anchor is often realized as a public key stored in a secure environment, e.g. in non-modifiable persistent memory or in an HSM. The trust has to be passed to `Execution Management`_ by appropriate means, e.g. by a chain of trust. If the `Machine`_ does not exhibit a Trust Anchor, it cannot be ensured that the Adaptive Platform is trusted.

.. sw_req:: Availability of a Trust Anchor
   :id: SWS_EM_02299
   :dng_id: 198865
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by: "todo"
   
   If there is no Trust Anchor available on the `Machine`_, the following requirements may be ignored: [:need:`SWS_EM_02300`], [:need:`SWS_EM_02301`], [:need:`SWS_EM_02302`], [:need:`SWS_EM_02303`], [:need:`SWS_EM_02304`], [:need:`SWS_EM_02305`], [:need:`SWS_EM_02306`], [:need:`SWS_EM_02307`], [:need:`SWS_EM_02308`], [:need:`SWS_EM_02309`].
   
   (`RS_EM_00014`_)
   
   .. verify:: It is possible to run the ExM without Trust Anchor functionalities
      :id: VC_SWS_EM_02299
      
      It is possible to run the ExM without Trust Anchor functionalities
   
There are many ways to verify the integrity and authenticity of the Adaptive Platform. A `Trusted Platform`_ can be realized e.g. (but not limited to) by

- Verification of the complete Ramdisk by the Bootloader
- Verification of individual `Executable`_ and data files, e.g. using OS-functionalities or a trusted third-party process
- Verification of individual memory pages upon being loaded, e.g. using OS-functionalities or a trusted third-party process

.. sw_req:: Integrity and Authenticity of Machine configuration
   :id: SWS_EM_02300
   :dng_id: 198862
   :status: in clarification
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by: "todo"
   
   `Execution Management`_ shall ensure that the integrity and authenticity of Machine information from the processed `Manifest`_ are checked before use.
   
   (`RS_EM_00014`_, `RS_EM_00015`_)
   
   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_02300
      
      <Verification criteria text> "todo"
   
.. sw_req:: Integrity and Authenticity of each Executable
   :id: SWS_EM_02301
   :dng_id: 198861
   :status: in clarification
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by: "todo" 
   
   `Execution Management`_ shall ensure that for every `process`_ that is about to be started, the integrity and authenticity of the `Executable`_ itself are checked.
   
   (`RS_EM_00014`_, `RS_EM_00015`_)
   
   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_02301
      
      <Verification criteria text> "todo"
   
.. sw_req:: Integrity and Authenticity of shared objects
   :id: SWS_EM_02302
   :dng_id: 198860
   :status: in clarification
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by: "todo"
   
   `Execution Management`_ shall ensure that for every `process`_ that is about to be started, the integrity and authenticity of each related shared object are checked.
   
   (`RS_EM_00014`_, `RS_EM_00015`_)
   
   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_02302
      
      <Verification criteria text> "todo"
   
.. sw_req:: Integrity and Authenticity of processed Execution Manifest configurations
   :id: SWS_EM_02303
   :dng_id: 198859
   :status: in clarification
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by: "todo" 
   
   `Execution Management`_ shall ensure that for every `process`_ that is about to be started, the integrity and authenticity of its corresponding processed `Manifest`_ are checked.
   
   (`RS_EM_00014`_, `RS_EM_00015`_)
   
   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_02303
      
      <Verification criteria text> "todo"
   
The information validated by [:need:`SWS_EM_02303`] includes all manifest information, e.g. Service Instance information, and not just the information directly used by `Execution Management`_.

.. sw_req:: Integrity and Authenticity of processed Service Instance Manifest
   :id: SWS_EM_02304
   :dng_id: 198858
   :status: in clarification
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by: "todo" 
   
   `Execution Management`_ shall ensure that for every `process`_ that is about to be started, the integrity and authenticity of its corresponding processed `Service Instance Manifest`_ are checked.
   
   (`RS_EM_00014`_, `RS_EM_00015`_)
   
   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_02304
      
      <Verification criteria text> "todo"
   
From a security perspective, the rationale for choosing these items is as follows:

- `Executable`_: Modifying the Executable itself allows an attacker to execute arbitrary code on the machine;
- Manifests: `Machine Manifest`_, `Execution Manifest`_ and `Service Instance Manifest`_ describe what and how something should be executed and are thus an obvious attack vector on the Adaptive Platform;
- Shared Objects: Shared objects can either contain code that is executed within the context of the `process`_ or data that (potentially) influences the execution of a `process`_ accessing this data. A modified shared object could consequently be used to compromise the system.

In order to establish a `Trusted Platform`_, it must be ensured that only trusted software is launched. Therefore, a system designer has to ensure that `Execution Management`_ is started authentically. For instance, this could be realized by a chain of trust as described in `DOC_EXP_2d_PlatformDesign`_.

`Execution Management`_ in turn shall ensure that all `Executable`_ code on the Adaptive Platform is authenticated before being executed. The complete authenticated start-up sequence looks like this:

.. _`Authenticated start-up sequence`:

.. figure:: img/startup_authentic.png
   
   Authenticated start-up sequence
   
The integrity and authenticity of persistent data stored by applications is not considered here. The `Functional Cluster`_ Persistency takes care of the integrity of this data.


Handling of failed authenticity checks
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

If the integrity and authenticity has been verified successfully, the system shall continue with its regular start-up process. If the integrity and authenticity check has failed, however, `Execution Management`_ shall offer a configuration option on how to proceed with the start-up process.

.. sw_req:: Failed authenticity checks
   :id: SWS_EM_02305
   :dng_id: 198850
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by: "todo" 
   
   `Execution Management`_ shall select the trusted platform mode based on the value of :ref:`Machine<ARMetaClass_Machine>`.\ `Machine.trustedPlatformExecutableLaunchBehavior`_.
   
   (`RS_EM_00014`_, `RS_EM_00015`_)
   
   .. verify:: It is possible to configure ExM in a Strict Mode and Monitoring Mode
      :id: VC_SWS_EM_02305
      
      It is possible to configure ExM in a Strict Mode and Monitoring Mode
   
The configuration of the two modes is done via the `Machine.trustedPlatformExecutableLaunchBehavior`_ attribute within the processed `Manifest`_. The configuration option shall only be processed after the integrity and authenticity of the relevant processed `Manifest`_ has been verified.

.. sw_req:: Launch Behavior Validation
   :id: SWS_EM_02306
   :dng_id: 198848
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by: "todo" 
   
   `Execution Management`_ shall stop the start-up sequence of the Adaptive Platform if the integrity or authenticity check of the processed `Manifest`_ containing the `Machine.trustedPlatformExecutableLaunchBehavior`_ selection has failed.
   
   (`RS_EM_00014`_, `RS_EM_00015`_)
   
   .. verify:: ExM only processes the Machine Manifest and conducts start-up if the security checks for the Machine Manifest are successful.
      :id: VC_SWS_EM_02306
      
      ExM only processes the Machine Manifest and conducts start-up if the security checks for the Machine Manifest are successful.   
   
The integrity and authenticity check applies to all trusted platform modes; to do otherwise would leave the system open to attacks that maliciously corrupt the Manifest information. Reaction to a failure is limited as, by definition, no Adaptive Applications other than `Execution Management`_ are running and hence are restricted to implementation defined actions such as OS-level logging.


Monitoring Mode
"""""""""""""""

In Monitoring Mode, the integrity and authenticity checks are performed, but the start-up process is not affected. Hence, the Adaptive Platform starts up even if the file system has been compromised.

Monitoring Mode is useful when the integrator wants the system to keep running, even if the platform is not considered trusted. In this case, the integrator might use additional measures outside the scope of Adaptive AUTOSAR, like e.g. restricted key access when using an HSM that supports this feature.

Monitoring Mode is also useful during development phase, when frequent changes on the Adaptive Platform are performed and keeping the authentication tag (e.g. signatures) valid is a tedious task.


Strict Mode
"""""""""""

In Strict Mode, the Adaptive Platform ensures that no `process`_ are executed, where the integrity and authenticity of the corresponding `Executable`_, manifests or linked library could not be verified.

.. sw_req:: Strict Mode - Execution manifest
   :id: SWS_EM_02307
   :dng_id: 198842
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by: 
   
   In Strict Mode, `Execution Management`_ shall not initiate the execution of an Executable if the integrity or authenticity check of the corresponding processed `Execution Manifest`_ has failed.
   
   (`RS_EM_00014`_)
   
   .. verify:: ExM in strict mode does not start Executables if their Execution Manifest is not authentic
      :id: VC_SWS_EM_02307
      
      ExM in strict mode does not start Executables if their Execution Manifest is not authentic
   
.. sw_req:: Strict Mode - Service Instance manifests
   :id: SWS_EM_02308
   :dng_id: 198841
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by: "todo"
   
   In Strict Mode, `Execution Management`_ shall not initiate the execution of an Executable if the integrity or authenticity check of at least one of the corresponding processed `Service Instance Manifest`_ has failed.
   
   (`RS_EM_00014`_)
   
   .. verify:: ExM in strict mode does not start Executables if their Service Instance Manifest is not authentic
      :id: VC_SWS_EM_02308
      
      ExM in strict mode does not start Executables if their Service Instance Manifest is not authentic
   
.. sw_req:: Strict Mode - Executables
   :id: SWS_EM_02309
   :dng_id: 198840
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by: "todo" 
   
   In Strict Mode, `Execution Management`_ shall start a `process`_ only if the integrity and authenticity of the corresponding `Executable`_ was successfully verified.
   
   (`RS_EM_00014`_)
   
   .. verify:: ExM in strict mode does not start Executables if a configured executable file is not authentic
      :id: VC_SWS_EM_02309
      
      ExM in strict mode does not start Executables if a configured executable file is not authentic
   
Executable code can be provided by executables and by statically linked shared objects linked by the executable. `Execution Management`_ cannot determine dynamically linked shared objects and thus these needs to be validated through an alternative, implementation specific, mechanism.

Example: Consider an Adaptive Platform in Strict Mode. `Execution Management`_ has started several `Executable`_ after successfully verifying the integrity and authenticity of the `Executable`_, its related shared objects and its processed `Execution Manifest`_. Now, `Execution Management`_ wants to start another `Executable`_, where the authenticity check has failed. `Execution Management`_ does not launch this `Executable`_, because it is not trusted. The other `Executable`_ that passed the authenticity check may however continue to run. When `Execution Management`_ attempts to start another `Executable`_ it can be started as long as all authenticity checks are passed.


Identity and Access Management
------------------------------

Following the "Principle of Least Privilege", Identity and Access Management (IAM) was introduced in the Adaptive Platform. IAM allows to assign a minimal set of permissions to access public Functional Cluster Interfaces to `Modelled Process`_. Hence, `Modelled Process`_ have to be identifiable during runtime in order to lookup and enforce permissions accordingly.

`Execution Management`_ starts `process`_ based on `Modelled Process`_. Hence `Execution Management`_ is able to maintain the association between the two. `Execution Management`_ supports IAM by revealing information about this association. This allows IAM to authenticate processes during runtime with the help of the operating system and `Execution Management`_.

.. sw_req:: Properties of IAM-configuration assigned to processes
   :id: SWS_EM_02400
   :status: in clarification
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by: "todo" 
   
   `Execution Management`_ shall associate `Modelled Process`_ identity with `process`_ during `process`_ creation.
   
   (`RS_EM_00111`_, `RS_EM_00015`_)
   
   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_02400
      
      <Verification criteria text> "todo"
   
The form of identity is implementation specifc but could, for example, be the process identifier, a cryptographic token, user ID, etc.

Based on implementation requirements, `Execution Management`_ may expose interfaces that allow IAM to retrieve information about the association between `process`_ and `Modelled Process`_ identity. The exact form of this interface is implementation defined.

