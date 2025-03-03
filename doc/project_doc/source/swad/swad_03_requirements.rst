.. include:: common_includes.txt

.. _swad-section-requirements-and-use-cases:

Requirements and use cases
==========================

.. Tip::

    This section defines what the SW system is expected to do.

    Add references to or definitions of requirements, uses cases and
    important use case scenarios. Make sure to cover hidden and internal
    requirements, e.g. caused by non-functional requirements, quality
    attributes, SW Roadmap, manufacturing, error handling, standards for
    automated testing and debugging.

    Corresponding test cases must be defined according to the process
    description in stages (`Ref_sw_integration_process`_).
    Please add a reference to the test documentation in section
    :ref:`swad-section-references`.

.. _swad-requirements:

Requirements
------------

.. Tip::

    List the relevant architecture driving functional and non-functional
    requirements and/or refer to the requirement management e.g. the
    doors module where to find the overall requirements.

======= ================ =====================================================================================
Req No  Scope            Details
======= ================ =====================================================================================
 R1     Functional Req   https://rb-alm-13-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-4147106800294823-M-14b330004d4a0
 R2     Safety Req       https://rb-alm-13-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-4147106800294823-M-14b330004a700
======= ================ =====================================================================================

.. _swad-sw-requirements-without-architectural-relevance:

Software Requirements without architectural relevance
-----------------------------------------------------

.. Tip::

    This section is :green:`optional`. SW requirements that are relevant for the
    SW construction and do not influence the SW architecture itself
    (e.g. the application of a specified subset of MISRA rules) shall be
    listed here to avoid redundancies and to provide a single point of
    information for the developers. This section may include instead
    also a link to a project-wide specification and specific section
    where this is described.

======= ================ =====================================================================================
Req No  Scope            Details
======= ================ =====================================================================================
 R1     All               Components must maximize OSS portions in order to reduce engineering complexity and efforts contribution Components and frameworks (e.g. ASF) shall use OSS whenever a proper package is available instead of trying to re-invent same functionality again. 
                          Contribution of missing features is preferred against proprietary code development.
 R2     All               Own tooling such as TTFis, Build Product PL, … must be converted into dedicated OSS approaches contribution.
                          Applies to all SW developments independent from the operational area the SW is used in. Both target software and tooling used to connect to, compile, build, debug running on a device like PC needs to be harmonized with this requirement.
 R3     All               All communication mechanisms, especially INC, must be switched to OSS approaches contribution
 R4     All               Software intended to be executed on 64bit Processor (CPU) and a 64bit Operating System (OS) needs to be 64bit clean, backwards compatible to 32 bit.
 R5     All               Ensure C++17 compatibility.
                          It must be ensured, that the entire source code is upwards compatible for C++17.
                          A stable C++17 development environment must be provided.
 R6     All               Every Component shall estimate and measure its Critical Computer Resources (CCR) according to the following template: https://hidms.de.bosch.com/docushare/dsweb/Services/Document-736749
 R7     All               Check validity of external data.
                          All (sub)components shall check validity and structural correctness of all external data (read wired or received wireless) before processing it. External data is all data that was neither validated nor created within the vehicle.
 R8     All               Refactor CCA Services and Clients to a non-proprietary IPC CCA shall no longer be used and needs to be replaced.
 R9     All               Deprecation of APIs follow: https://inside-docupedia.bosch.com/confluence/display/cmarchitecture/Deprecation+of+APIs
 R10    All               Reviews shall be done for each SW contribution according to review rules which are linked by:https://mtlynch.io/human-code-reviews-1/
 R11    All               Trace log will be implemented as ring buffer to cover ~ 2 months of normal operation without overwriting (even with usage of automated tests
 R12    All               To follow guidelines for using error memory and Trace/DLT has to be forced by project management
 R13    All               For device analysis it is neccessary to have the possibility to read out memory content (e.g. also SDC, OTP ,...) and to write this content back to the target device
======= ================ =====================================================================================

.. _swad-quality-attributes:

Quality attributes
------------------

.. Tip::

    Select relevant quality attributes (the system "ilities.") as
    specified in ISO 25010 to derive use cases and quality scenarios.

    Examples: maintainability, portability, reusability, learnability,
    etc..

    Make use of the quality tree (as defined in the Architecture
    Tradeoff Analysis Method). Align or directly link to more detailed
    quality documents related to the project like the Software Project
    Specific Quality Assurance Plan (SW-PSQAP).

.. list-table:: 
   :widths: 35 25 25 45
   :header-rows: 1

   * - Quality Characteristic
     - Comments
     - Weight 1=low,5=high
     - Derived Quality Objective
   * - **Reliability**

       Error-free performance under predetermined application conditions and while predetermined application duration
     - - Tickets evaluated with Basket Method are tracking via JIRA.

       - SW release is planned in project schedule

       - Coverity used for static code analysis; Risk1/Risk2 issues are in focus for the first step.
     - 4
     - **QO3**

       Deliver reliable, errorfreeand mature software to the customer.
   * - **Robustness**

       Ability to show a predetermined performance(i.e. transfer to a stable state) even in faulty SW environment (HW, input or operation error)
     - Release tests are executed to check functionality and performance.
     - 3
     - \-
   * - **Completeness & Correctness**
     
       Implementation of specification. The correctness indicates if the finished program fulfils the functions required in the target specification.
     - - Customer requires compliance to specification.
       - SW tests on several levels defined in the V&V plan.
       - SW architecture shall cover all SW requirements.
     - 5
     - **QO4**
       Deliver software with complete and correct functionality according to agreement with customer
   * - **Efficiency(performance)**
    
       Required time and hardware for the program execution in a predetermined HW/SW system,
     - - software requirements compliance to specification.
       - BRT execution for performance test.
     - 4
     - **QO5**
       
       Deliver high performance software that uses runtime efficiently.
   * - **Efficiency(memory)**
      
       Required memory and additional software for the program execution in a predetermined HW/SW system
     - CCR and SW metrics measurement done and memory size estimation is performed.
     - 4
     - **QO6**
     
       Deliver software that efficiently uses the available memory.
   * - **Changeability**
    
       Ability for modification because of changed user requirements and/or unexpected changes of operating environment
     - Changeability is provided by the SW design and architecture.
     - 2
     - \-
   * - **Testability&Maintainability**

       Openness of the program for tests (i.e. possibility of tests on module level, trace outputs) as well as applicability of the program to detect error causes (i.e. onboard diagnosis, error memory) and to eliminate errors (i.e. debug interfaces, simple architecture, modularisation)
     - - Level tests are defined in the V&V plan.
       - SCA metrics are measured/ provided by Coverity.
     - 4
     - **QO7**
       Deliver well-designed code that is open for comprehensive tests and maintenance.
   * - **Safety: internal&external**
       
       No threat to life or physical condition
     - - Horizon provided safety manual meterials.
       - Fusa team provided safety concept document based on safety manual and external requirements.
       - SW architecture design should be based on safety requirements.
     - 1
     - \-
   * - **Security**
       Protection against unauthorized external access/damage
     - - Standard Security Engineering Process implemented and followed.
       - Reports of OSS scans and vulnerability scans are monitored.
     -
     -
   * - **Portability**

       Ability for the use in different predetermined HW and/or SW systems
     - Porting besides the already planned porting to different SoC CPUs for High, Low variants is not planned.
     - 1
     - \-
   * - **Re-usability**

       Ability to be used as totality or as partial program in software systems with different objectives
     - Platform project is possible
     - 1
     - \-
   * - **Re-use**

       Ability to use the re-usable libraries, re-usable components, usable legacy code
     - Re-use is provided by the SW design and architecture.
     - 1
     - \-

.. _swad-quality-scenarios:

Quality scenarios
-----------------

.. Tip::

    Describe or reference a document about the quality scenarios as
    derived from the quality attributes listed in section
    :ref:`swad-quality-attributes`. Align or directly link to
    more detailed quality documents related to the project like the
    Software Project Specific Quality Assurance Plan (SW-PSQAP).
    Consider the quality scenarios for the conceptual work. The quality
    scenarios are needed to systematically evaluate the architecture
    against the quality requirements.

.. list-table:: 
   :widths: 25 25 45
   :header-rows: 1

   * - No
     - Name
     - scenarios
   * - SC-1
     - Hot Swapping
     - Hardware groups are powered down when not needed. On demand of the hardware, the hardware and the related software parts are fully operable.
   * - SC-2
     - BSP Abstraction
     - The BOSCH driver modules interact seamlessly with the existing upper software stacks.
   * - SC-3
     - Build regressions
     - Integrating a module, regressions are detected in the CI build before the complete software stack is integrated and built. Zero errors are expected.
   * - SC-4
     - Access the secure OS from Guest OS
     - The Linux (RichOS) and QNX domain access the Secure OS using a standardized API. Upper software layers can be re-used without modification.
   * - SC-5
     - Layered Architecture Design
     - Changing the chip supplier. All adaption are done in the PSP. No changes in upper software layers are expected.

.. _swad-quality-assurance:

Quality assurance
-----------------

.. Tip::

    This section describes the requirement tracking process refers to
    guidelines (e.g. coding styles) and checklists in use. Align or
    directly link to more detailed quality documents related to the
    project like the Software Project Specific Quality Assurance Plan
    (SW-PSQAP).


======================================================== =================================================================================
 Quality Item                                             Description                                                                    
======================================================== =================================================================================
 Tests are source code                                    Tests are part of the source code repository. Tests should be placed next to the source code in an own folder. 
 Self-documenting tests                                   Small test cases are easier to read and to understand.                         
 No ordered tests                                         A test must not rely on the state of a previous executed test.                
 Deterministic tests                                      The behavior of a test is deterministic, e.g. no sleep statements in tests.    
 Test first                                               When you implement a new feature or process a bug report, write a test first with the intention to get the expected test to fail. Then add the new feature or correct the bug to make the test pass.
 Root Cause Analysis                                      If you have a problem, e.g. a test failure, grab the root cause instead of shutting off the symptoms.
 Compare against agreed design                            If you analyze an error or implement a new feature, check the current design against agreed design and do not assume.
 Keep the build green                                     Fix broken builds immediately - do not add additional commits on other topics. Each test failure on the master branch needs to be fixed immediately, when detected on the Continuous Integration server.
 Automatic tests                                          No manual tests. Add all your tests in a manner that they will be executed in the Continuous Integration setup.
 Keep the build fast                                      Test execution is part of the build. Therefore test execution should be as fast as possible.
 Write your code HW independent                           HW dependency shall be limited to the lowest possible layer. Therefore all SW running above the lowest layer shall use abstractions e.g. symbolic names. 
 Design your component to allow extensions and variants   If your code has variants extend your design to allow re-use of the common code. Add extension points or variants to the common part. Do not copy code. 
======================================================== =================================================================================

.. _swad-sw-architecture-evaluation-criteria:

Software architecture evaluation criteria
-----------------------------------------

.. Tip::

    To ensure the SW architecture can be used as a base for the
    specified SW system, it must be evaluated before the implementation
    of the SW system and can be tested against the SW requirements.
    Therefore, it is important to define evaluation criteria and
    corresponding test cases and to implement test stubs that execute
    the test cases early.


======= ================ =====================================================================================
Eval    Scope            Details
Crit No
======= ================ =====================================================================================
1       Security          An SW component has a vulnerability after SOP and it is responsible for handling external data; a security mechanism shall secure that no vehicle function is influenced.
                          
                          **Quality scenario**: An exploit that uses the vulnerability is triggered by external data. The security concept ensures that no unauthorized access to vehicle data or user data is possible.
2       Calibration       Power loss during calibration of the device (data is written in different domains)
            
                          **Quality scenario**: Device calibration is triggered via diagnostics and data is written in different domains. At some arbitrary time during calibration, a power loss occurs. The system calibration concept ensures that inconsistent data are detected after reboot and are not used. The system is able to notify a diagnostic tester about this state. 
3       SWUpdate          OTA/DoIP SW Update rollback.

                          The system receives an update over the air and the update is performed. The update introduces a bug and the system does not perform properly after the update (several sub-scenarios must be considered:
                          
                          - Kernel does not boot
                          - Applications do not boot
                          - Applications start but are not able to perform essential functions (to be defined, e.g. update service not able to start).

                          This situation must be recognized and handled by reverting to a known working system state.
                          
                          Quality scenarios:

                          - **Quality scenario**: After system start, the kernel can not be booted. The system is able to detect this situation starts and is able to rollback to an old SW version if available.
                          - **Quality scenario**: Same for Applications not able to start
                          - **Quality scenario**: Same if Base functions not available
4       LCM               Start up over all domains(MCU Domain and Main Domain)
                          
                          **Quality scenario**: System is started from power off (coldboot) .The system startup concept ensures that all required system components are started in deterministic and optimized order.
5       Safety            The usage of a security domain must to be free from interference for the safety functions by using the hardware support of the Horizon J6E device.
                          
                          **Quality scenario**: The system shall use dedicated mechanisms to ensure the integraty of communication between MCU Domain and Main Domain safety modules.
6       OSS               Bosch's company strategy is to prevent proprietary implementation solutions/concepts if standards or community solutions are available. This requires a study to search for standards/community solutions with an assessment if such solutions fulfill the requirements and can be used (including legal and commercial topics also). The study result has to be part of the SWCDD document and agreement with ESA is needed.
                          
                          **Quality scenario**: For planned newly developed concepts (incl. implementation) it is needed to check the solutions based on industrial standards or community solutions. The result including the decision has to be documented inside SWCDD.
======= ================ =====================================================================================

.. _swad-architectural-risks:

Architectural risks
-------------------

.. Tip::

    This section describes potential risks, known problems and technical
    debts or refers to a project focus area matrix (e.g. BES-FAM)

======= ================ =====================================================================================
Eval    Scope            Details
Crit No
======= ================ =====================================================================================
1        Freedom of       Freedom of Interference means the usage of a security domain must to be free from interference for the safety functions by using the hardware support of Horizon J6E. The system requirements defines the need of Trust Environment (called TEE) available within the J6E processor. This usage has some influence to the SW processing situation of the ARM cores. A concept is Safety relevant software parts within the Main Domain. Thermal countermeasures such as CPU hot plugging, and the GPU thermal management might also impact safety relevant parts. A thermal monitoring concept for the Main Domain is needed to detect negative side effects for safety relevant software components.
         Interference
2        Requirement      The requirements are not finally delivered for all feature areas by customers. As a consequence the SW architecture and related documentation have to be updated in incremental steps during development phase.]
         clarification    
3        Calibration      The project require one software to support diffferent variant and hardware configuration.
4        Stability        Safety modules should be stable avoiding exiting Automotive Drive mode as much as possible. 
======= ================ =====================================================================================