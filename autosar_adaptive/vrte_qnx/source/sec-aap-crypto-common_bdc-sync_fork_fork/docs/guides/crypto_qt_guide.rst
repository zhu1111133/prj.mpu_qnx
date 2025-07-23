===========================
About Qualification Testing
===========================

Terminology
===========

.. list-table:: 
   :header-rows: 1
   :widths: 5 25
   :stub-columns: 1

   *  -  Abbreviation
      -  Description
   *  -  QT
      -  Qualification testing
   *  -  CT
      -  Component testing
   *  -  UT
      -  Unit testing
   *  -  IT
      -  Integration testing
   *  -  FC
      -  Function cluster
   *  -  Black-box test
      -  A test executed without knowledge of the implementation
   *  -  Environment delivered by the xAAP platform
      -  This refers to the release of the xAAP platform towards internal project teams on RB and DN side
   *  -  External xAAP platform requirements
      -  This refers to requirements that are directly imported from AUTOSAR as well as RB-/DN-specific extension requirements
   *  -  Internal xAAP platform requirements
      -  This refers to requirements that are FC-internal or issued by one xAAP FC against another xAAP FC to realize external xAAP platform requirements


Scope
=====

Goals of QT
--------------

**1) Qualification Testing must verify correct implementation of requirements in the environment delivered by the xAAP platform.**

| As each function cluster has a defined set of requirements, the scope of QT is limited to the verification of requirements per FC.
| Note: this is in contrast to system integration testing where requirements are verified that can only be realized by the interaction and contribution of different FCs.
| However, this does not mean that it is sufficient to verify implementation of a FC out of context, i.e. without the proper environment that is also deployed as delivered by the xAAP platform.

| To ensure external xAAP platform requirements are fulfilled, testing has to be performed as a black-box test in the full xAAP environment.
| Practically this means qualification tests must be executed in an xAAP environment with the minimum configuration and presence of other FCs.
| Such a FC is for example execution management, but might also include communication management or any other dependency of the FC under test.

| Note: qualifying implementation in the presence the described FC dependency might sound like a system integration test. 
| This is not the case, because the dependency is not of unknown provenance (i.e. as in a system integration test). On the contrary, the dependency is chosen by the FC being qualified as part of the pre-conditions, whereby the quality of the dependency is precisely specified. 
| Practically this means a dependency is always stable and fully qualified!


**2) Qualification tests must be reproducible during xAAP platform release preparation.**

| Ideally the target sample (system under test) is not altered or manipulated in any way by the test framework used.
| This ideal cannot truly be reached, since you always alter what you observe and sometimes certain modifications are necessary retrieve the test result (e.g. logging).
| However, in order to control for such mandatory injections of otherwise unnecessary alterations, every such instance must be adequately documented.
| One typical example to illustrate the point: a test executing perfectly fine with logging enabled fails without logging; the reason - a timing issue obscured by the additional CPU time taken by logging.

| Another aspect of reproducibility relates to the test environment used. 
| To improve efficiency and reduce efforts during continuous integration, the employed test framework (scripts, tools, methodology) should be harmonized between all FCs.
| Using the same test framework and methodology will allow continuous integration and testing based on the same xAAP testing image, modified between executions of FC-specific QTs by the differences in the (minimum) configuration.


**3) Qualification tests must be implementable by a 3rd party.**

| The documentation of QTs must be sufficiently precise and complete such as to be implementable (or rather re-implementable) by a 3rd party such as a project team or an external auditor.
| In some instances a project team might want to (or even must) implement a specific QT - for example to verify and ensure their own correct configuration vs. a bug in the implementation.
| Such re-implementations are not common due to the effort involved, but can be the last resort in case of otherwise inexplicable behavior. 
| Much more common however is the usage of QT documentation as a first step of analysis by the project team before filing a problem ticket with the FC dev team. 
| Similarly, the project team might extract detailed documentation of testing efforts to address specific topics raised during their own development.


Limitations of QT
-------------------

| As mentioned above the primary goal of qualification testing is to ensure the product delivered by the xAAP platform executes/behaves exactly according to requirements. This implies that the system under test must be qualified in the environment delivered.
| However, special requirements exist that cannot be verified with this approach. Here three categories can be defined:

(1) Non-functional requirements

| Such requirements do not affect functionality and hence cannot be directly observed in the delivered xAAp platform (and thus cannot be independently tested).
| Non-functional requirements typically describe how a system shall perform or how it should be. They serve the purpose of quantifying quality attributes of the system.
| Examples: "The implementation shall be efficient", "The implementation shall not use dynamic casts", "The binary must be less than 100kB".
| Verification shall be done by independent review (tooling, 3rd party), i.e. a review by the implementer is unacceptable.

(2) Intrusive requirements

| Some requirements specifying details of the implementation fall in this category. Such requirements cannot be verified without inspecting the source code.
| It can be argued that such requirements do not make sense in the first place and should be rejected. However, if accepted  must be respected, e.g. the project-team might consider re-engineering their own solution from implementation fragments (this situation depends on the project-team and their relation to "the vendor").

| If intrusive requirements are accepted, they usually can only be verified by component tests (CT) or component integration tests (IT).
| In this case CT/IT can also be used for qualification, however a different scope/format/guideline might be necessary as these QT guidelines focus on qualifying functionality testable in an unmodified xAAP platform delivery.

(3) Internal requirements

| This category includes lower level requirements, intended to enforce a specific design or architecture, and inter-FC requirements (e.g. requirements from UCM towards Crypto), intended to realize external requirements towards one FC that require cooperation with another FC. 
| Internal requirements might also be used to formally document (fix) specific implementation details or to clearly split implementation between sub-groups/teams.
| Testing this category of requirements could also be classified as qualification, but rather "internal qualification" and therefore is equally out of scope of this guideline.
| Testing internal requirements can be achieved by CT/IT.


Workflow
========

To ensure a minimum quality of both test specification and test implementation, the tasks of writing the test specification and implementing it must be split between two separate team members.

**The Editor**

The Editor role is responsible for writing the test specification, which at the same time serves as documentation of and blueprint for the test implementation. In this role the assigned team member must ensure that every aspect of the test is fully explained and every information is available. 
Such information includes configuration aspects (keystore, application design), test data (input, expected output) and test pre-conditions (e.g. OS booted, application started, etc.).
Other aspects of the test are documentation of covered requirements; detailed definition of each necessary test step with documentation of tested requirement or brief hint why a test step is needed but does not verify a requirement; and verification criteria or specification of verification procedure in case of complex verification.


**The Executor**

| The Executor role is responsible to correctly implement the test specification provided by the Editor. This responsibility also includes commenting the implementation such that a code review by a 3rd party is made possible without detailed expert knowledge of the FC. 
| In practice this means that every test step must be enclosed by comments specifying 
| a) the test step implemented
| b) which requirement is being tested 
| c) and, in case of a test step spanning multiple lines, adequately commenting each line.


This role split is intended to avoid "implementer's blindness", i.e. a tendency of someone to miss documentation of details that seem obvious to him, since he implemented it, but are missing pieces of the puzzle for anyone else.
On the other hand this approach is also able to avoid "specifier's ignorance", i.e. the tendency of a specification editor to miss seemingly trivial or "obvious" details, because they are not core part of the specification, but which are a vital part of implementation.

As neither Editor nor Executor are perfect the workflow will be iterative until both artifacts (spec, impl) are matching and covering the relevant requirements.

.. uml::

           :The Editor: as editor
           :The Executor: as exec
           artifact a1 as "Test-Specification"
           component a2 as "Test-Implementation"
           editor -> a1 : writes specification
           a1 ..> exec
           a2 <- exec: implements specification
           editor <.. a2


(optional/recommended) **The Reviewer**

As a final step before merging the test specification and test implementation into the develop branch a review by a third team member is recommended.
The Reviewer role shall be taken by a team member that was not involved in either specification or implementation as the goal of a final review is:

- to ensure the specification is complete and understandable
- to verify the implementation matches the specification

The final review might be skipped once the team members have acquired sufficient routine with the aforementioned workflow.
Rational: independent reviews will be executed anyways at some later point in time by other stakeholders that are not necessarily part of the team.
However, as such reviews must be expected, it is recommended to perform this additional review within the dev team (first) in order to reduce unnecessary review findings as much as possible.


Structure of the test specification
====================================

A QT shall consist of the following parts

(1) Base configuration
(2) Test objective and summary
(3) Incoming links from tested requirements to the QT
(4) Outgoing links from individual test steps to tested requirements
(5) Pre-conditions
(6) Specific configuration/test-data
(7) Detailed test steps with verification criteria


**(1) Base configuration**

| This part shall document the basic configuration of keystore and adaptive application design and machine integration. All documentation shall be reflected in at least valid keystore and arxml deployment manifest files.
| Such documentation may be specified once and re-used for different QTs, if similar or the same base configuration can be used.

| The keystore layout and concrete content must be specified in every detail that is necessary to create an instance of the keystore.
| On the other hand, application design and deployment configuration may summarized, if this part (design/integration) mandatory but trivial and does not directly affect core content of tested requirements.


**(2) Test objective and summary**

| QTs shall be granular enough such that the intended objective of the test can be formulated.

| Elaboration: a test always has a concrete objective. The most basic is to test one specific requirement. 
| But it can also be to test multiple requirements that together realize a certain feature. 

| Examples:
|  - Single requirement: "This test verifies error handling of the BlockCipherCtx::SetKey interface." The test steps include all necessary implementation until the SetKey interface can be called. As there are multiple errors defined, each error condition is tested by another test step.
|  - Multiple requirements: "This test verifies authenticated encryption is available." The test steps include invocation of many different interfaces, each of which executes a small part of the functionality needed for authenticated encryption and each of which has a functional requirement.

| Similarly, after the test objective has been stated, the test shall be summarized to allow quick apprehension of the test content and procedure.
| Example: "This test executes message authentication on known data (message, key, MAC) by importing a known key-material and using it to verify a known message against a known MAC."


**(3) Linking tested requirements to the QT**

| QTs shall list all tested requirements in the ":tests:" attribute; sphinx will then generate outgoing and incoming links to/from the tested requirement.


**(4) Outgoing links from individual test steps to tested requirements**

| Test steps shall be annotated by a custom sphinx directive and receive a test step ID as well as an additional attribute "verifies" that shall be set to the requirement ID verified by a specific test step.
| Note: this part is currently not possible and requires more investigation how it can be realized while keeping the test step documentation compact.


**(5) Pre-conditions**

| To shorten the overhead of necessary but repetitive test steps a set of pre-conditions may be defined. Such pre-conditions include for example:

- the state of the adaptive machine under test (booted/running)
- the state of the FC (initialized, configured)
- the availability of certain FC-specific object instances such as KeyStorageProvider, a specific CryptoProvider or even loaded CryptoObjects

| Note, that the usage of pre-conditions cannot serve as a way of obfuscating test steps!
| Any pre-condition must be reproducible by a 3rd party just as any test step. This can be achieved by, for example, referring in a pre-condition to another QT that precisely documents how to reach the mentioned pre-condition.
| Of course the other possibility is to document in detail how to reach the desired state as part of the pre-condition; however re-use of such documentation should be considered.


**(6) Specific configuration/test-data**

| If a base configuration is used that is shared between different QTs, any deviation or QT specific addition to this configuration shall be documented.
| In addition any test data used for input as well as expected output data shall also be documented as part of the QT specific configuration.
| Note: if an independent verification of the resulting output data is necessary to judge the success of test execution (e.g. RSASSA-PSS), this must also be documented in this part.
| In this case an additional independent tester implementation is needed as part of the used test framework.


**(7) Detailed test steps with verification criteria**

| This part represents the core of the QT test specification. A QT may be structured like a common use case with arbitrarily complex usage pattern.
| What is meant by this is that the QT may follow a simple use case but also include additional usage patterns available to the user like mis-use of APIs or call sequences (i.e. to test error handling), querying additional meta-data, or constructing more complex use cases by adding steps to a simple use case (e.g. persist key after KDF).

| Whatever the "QT story" is, it must be told in detail. For this each individually identifiable part must be described as a test step with verification criteria.
| "Individually identifiable" in this case means that a step in the test procedure can be associated with an individual requirement (e.g. SetKey).
| A test step must reflect this level of granularity, if the requirement associated is in a target for this QT. However, if one or more steps have already been tested in another QT, the test step documented as part of "this" QT may be formulated by way of summarizing multiple test steps documented (and verified) in the other QT - a link from this test step to the respective QT is then mandatory.
| Example: the procedure for loading a persistent KeySlot and instantiating a SymmetricKey object may be part of one QT, but this sequences of steps is actually also needed in many other QTs. In this case it would be sufficient to document that a specific KeySlot shall be loaded, opened and the content instantiated with a outgoing link to the QT verifying this part.


QT implementation guidelines
=================================

(1) Default data format
(2) Inverse crime
(3) Test data
(4) Key-material

**(1) Default data format**

| The default format for all documented test data is hexadecimal representation. 
| Deviations are acceptable, if they improve readability e.g. for small values or common usage in a different format ("KeySlot 10" vs "KeySlot 0x0A").


**(2) Inverse crime**

| As a general rule the system under test shall not be used to verify its own results. 
| For FC Crypto this means for example that a signature produced by the crypto-stack (lib and daemon) to be qualified cannot be verified by its own VerifierPublicCtx. 
| For FC Com this means that a service offer cannot be consumed by the corresponding proxy implementation.
| For FC Exm this means that the successful start of a process cannot be verified by the notification callback from the started process alone (an external independent observer should confirm this).

| However, an acceptable solution might be to verify output of the system under test using a previously qualified version of the same system.
| Note: in this case there's a chicken-and-egg problem, such that in practice verification is best done completely independent of the system under test.
| Another caveat is that verification might not even be possible by a previously qualified system as a new feature was not available previously.


**(3) Test data**

| Where possible test data shall be obtained from standardized sources such as NIST, HIS/SHE, ietf/rfc, etc.
| If test data is unavailable from such sources or otherwise does not match test requirements, then a reference implementation can be used.
| Such a reference could be any well maintained and documented public crypto-library like Java/BouncyCastle, C++/Botan, C/TomCrypt or even educational software such as CrypTool2.

| In any case the used test data must be 1) itself documented (input, expected output) and 2) its provenance specified.


**(4) Key-material**

| To minimize configuration effort in case of adding/updating QTs key-material shall be imported by means of the CryptoProvider::ImportSecuredObject interface.
| This approach can be applied for all QTs that do not explicitly test key-store features (or parts of it).
| In case a QT objective is related to key-store requirements the key-store based configuration and documentation shall be used.


A. Exemplary QT with configuration (template by example)
=========================================================

A.1.Keystore
-------------

.. test_conf:: Default key-store configuration
    :id: TC_DEMO_KeyStore

    This configuration describes content of the key-store used by QTs.


.. _KeySlot-1:

KeySlot-1
~~~~~~~~~

Identification
   - Uid: 1000
   - InstanceSpecifier: "master/symmetric/key"

KsHeader
   - ArVersion: 2011
   - Encoding: 0
   - UpdateCounter: 0
   - CryptoProvider: 0

PrototypeProps
   - SlotType: 1
   - AlgId: 0
   - SlotCapacity: 4096
   - ObjectType: 0
   - AllocateSpareSlot: false
   - AllowContentTypeChange": true
   - MaxUpdateAllowed: -1
   - ExportAllowed: true
   - ContentAllowedUsage: 0

ContentProps
   - COUID.GeneratorUid: 0x b17b8383 50434faa a169c477 eebe22fa
   - COUID.VersionStamp: 1
   - AlgId: 1
   - ObjectSize: 16
   - ContentAllowedUsage: 512
   - ObjectType: 1

Payload
   - Type: LOCAL
   - Byte-Length: 16
   - Value: 0x00010203 04050607 08090A0B 0C0D0E0F


A.2. Secured Key Import
------------------------

.. test_conf:: Secured CryptoObjects for import
    :id: TC_DEMO_SecuredKeyImport
    :links: TC_DEMO_KeyStore

    This configuration file describes secured data blobs to import for use in QT test cases.

.. _KeyData-1:

KeyData-1
~~~~~~~~~

| Key-Encryption-Key : :ref:`KeySlot-1`
| Key-Wrapping-Scheme : AES-KeyWrap

.. literalinclude:: aes_ctr.json
   :language: json
   :linenos:


Secured data (raw byte-array) = 0x

.. literalinclude:: aes_ctr.txt
   :language: none
   :linenos:


A.3. MAC QT Example
---------------------

.. test_spec:: Verify MessageAuthnCode
   :id: TS_DEMO_QT_MAC
   :links: TC_DEMO_SecuredKeyImport
   :tests:

   **DEMO** :tests: SWS_CRYPT_01200, SWS_CRYPT_20746, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_01211, SWS_CRYPT_22118, SWS_CRYPT_01203, SWS_CRYPT_01204, SWS_CRYPT_01207, SWS_CRYPT_22110, SWS_CRYPT_22112, SWS_CRYPT_22115, SWS_CRYPT_01210, SWS_CRYPT_22116

Qualification tests in this test specification verify all functional requirements for the implementation of the virtual class MessageAuthnCodeCtx.

| **<Pre-Conditions>**
|   1) ECU started and AP machine booted with all configured apps running
|   2) CryptoProvider instantiated

| **<Configuration>**
|   C1) :ref:`KeyData-1`
|   C2) CryptoAlgId	= "CMAC/AES-128"
|   C3) (plain-text) ReadOnlyMemRegion = 0x 00010203 04050607 0809A0B0 C0D0E0F0 b17b8383 50434faa a169c477 eebe22fa
|   C4) (expected MAC) byte-vector = 0x 0cfa6296 fa878bfd 5a43225e 097c5846

QT-1 : MAC generate 
~~~~~~~~~~~~~~~~~~~~~

| **<Objective>**
| Verify generation of message authentication codes.

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx, set a known key and, generate a MAC on a known message.
| Verify correct execution against the expected message authentication code.

.. list-table:: 
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Import and instantiate a SymmetricKey from C1)
      -  Valid SymmetricKey returned
      -  See QTs for ImportSecuredObject into VolatileTrustedContainer and LoadSymmetricKey
   *  -  [TS2]
      -  Create MessageAuthnCodeCtx according to C2), and set the instantiated SymmetricKey from TS1 with CryptoTransform::kMacGenerate
      -  Valid MessageAuthnCodeCtx returned and SetKey successful
      -  SWS_CRYPT_01200, SWS_CRYPT_20746, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_01211, SWS_CRYPT_22118
   *  -  [TS3]
      -  Generate MAC on message C3) (hint: Start -> Update -> Finish)
      -  Valid byte-vector returned
      -  SWS_CRYPT_01203, SWS_CRYPT_01204, SWS_CRYPT_01207, SWS_CRYPT_22110, SWS_CRYPT_22112, SWS_CRYPT_22115
   *  -  [TS4]
      -  Retrieve generated MAC (hint: MessageAuthnCodeCtx::GetDigest)
      -  Returned byte-vector matches C4)
      -  SWS_CRYPT_01210, SWS_CRYPT_22116





