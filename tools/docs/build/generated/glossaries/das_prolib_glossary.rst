:orphan:

..
   This file 'das_prolib_glossary.rst' has been generated automatically by the makeglossaries extension and should therefore not be altered manually.

DAS-ProLib-Glossary
===================
This glossary is about transferring terms from the
https://abt-prolib.de.bosch.com/stages/#/workspace/203/_vv/process/guidance/_TJAugFNNWqejBs7CGeg99g

Glossary Terms
--------------
A 'Glossary Term' is the parent class for terms that are specialized as
"Business Terms', 'Industry Terms' or 'Technical Terms'.

.. glossary::
   :sorted:

   Release and Delivery Strategy
      Refer to work product Release and Delivery Strategy

   Regression Test
      Retest of already tested systems, components or modules after their modification with the aim to provide evidence that through the change the once detected defects are resolved and no further defects occurred.

   Software Safety Requirements
      Software safety requirements are safety requirement to be met by software. They are derived from technical safety requirements allocated to software and are specified within the project.

   System Architecture and Requirements Team (SART)
      Team in charge of system design and requirements.

   Software Requirements Specification (SWRS)
      Refer to work product Software Requirements Specification (SWRS)

Business Terms
--------------
A 'Business Term' is a concept that will be realized as a data element.
The business term specifies:  the definition and usage of the business
term amongst the different Lines of Business, the physical instantiation
of the data including the authoritative source, acceptable data quality
rules for measuring the business terms, and the owners and partners
responsible for creating and defining the usage of the term.

.. glossary::
   :sorted:

   Advanced Driver Assistance System
      ADAS are electronic systems, that assist drivers in driving and parking functions.
      For example: Advanced Cruise Control (ACC), Automatic Emergency Brake (AEB), Blind Spot Detection (BSD), Lane Keep Support (LKS), Remote Park Assist (RPA).

   ADAS Control System
      ADAS Control System specifies the scope of the projects.The scope of this ADAS Control System may vary for different projects. It can include e.g. DASy, Radar, Video, Ultrasonic, Lidar.
       
      Additional information 1: There is a main advantage of an ADAS Control System to just the sum of single Systems: in an ADAS Control System  the functionalities of each dedicated System are combined in such a way, that the ADAS Control System is then forming itself a new higher level system. This higher level system offers more functionality than just the sum of the systems.
       
      Additional information 2: The so defined ADAS Control System on the other hand is an integrated System of more than one "System Elements"(see related Glossary description), it is at the same time a special case of a System Composite. 
       
      Example: PJ-1R1V is an ADAS Control System project containing the development of an integrated system using the System Composites Radar and Video Camera.
       
      Example: A project containing the development of an integrated system using the System Composites Radar, Camera, DASy is an ADAS Control System.

   Abteilungsleiter (German)
      Abteilungsleiter (German), Department Manager (Management)

   Advanced Product Quality Planning
      Advanced Product Quality Planning

   Automotive Safety Integrity Level
      The Automotive Safety Integrity Level (ASIL) is one of four levels (A, B, C, D) to specify the product's or element's necessary requirements of ISO 26262 and safety measures for avoiding an unreasonable residual risk with D representing the most stringent and A the least stringent level. The ASIL determination is based on a hazard analysis and risk assessment considering the combination of the probability of occurrence of harm (exposure), the severity of that harm (severity) and the avoidance of the specified harm or damage through the timely reactions of the persons involved (controllability).
       
      Note: However, if a hazard is classified only with QM (Quality Management), then the application of a certified quality management system is sufficient and the further application of ISO 26262 to the development process is not required.

   ASIL decomposition (das_prolib_glossary:ASILDecomposition)
      (Source: ISO IS 26262) Apportioning of safety requirements redundantly to sufficiently independent elements, with the objective of reducing the ASIL of the redundant safety requirements that are allocated to the corresponding elements.

   Automotive open system architecture
      International board for standardization of automotive software in cooperation with OEMs and supplier.
      See http://www.autosar.org.

   Algorithm Worth Monitoring
      Refer to "Codex Concern"

   Angebotszeichnung
      Offer Drawing

   Agile Team
      An agile team encompasses a set of competencies (Roles) to achieve the expected results in a development project.
      An agile team:
      
      
       Is responsible for shippable product including fulfillment of DoD (Definition of Done).
      
      
       Decides how results are achieved.
      
      
       Takes mutual responsibility for delivery on time and according to specification.
      
      
       Strives for commercial success, e.g. searches for cost saving potentials or possibilities to increase profitability via change requests.
      
      
       Thrives for continuous improvement of the team performance.
      
      
       Is responsible for managing dependencies with other teams.
      
      

   Application Data
      Refer to work product Application Data

   Application parameter
      This term is used by Automotive SPICE. The following description shall describe the relationship between this term and related terms in DAS Process Landscape (SW Build Configuration Data and Application Data).[Quotes from VDA ASPICE Guideline]A parameter containing indispensable/essential data applied to the system affecting overall system functions, behavior or properties.Application parameter is expressed in two ways:1) the logical specification (including name, description, unit, value domain or threshold values or characteristic curves, respectively). Note: In DAS Process Landscape this is part of System Requirements Specification (SysRS) / Software Requirements Specification (SWRS)2) the actual quantitative data value it receives by means of data application.  See SW Build Configuration Data, Application DataExamples of application parameters are the code selection at …a) compile-time: Code variants can be determined at compile-time by e.g. preprocessor commands or preprocessor variable settings of e.g. the programming language C; as a result, the built program only contains code that is to be executed. See SW Build Configuration Datab) runtime: the expected executed code can also be determined later, i.e. at runtime, depending on application parameter values evaluated if-clauses. The SW makes the system behave acc. to the stored application parameter data not containing any executable or interpretable code e.g. the configurability of specific features of an ACC system such as the availability of radar or video sensors. See Application DataIn both scenarios, a) and b), the actual data set can be flashed into the system by e.g. diagnosis jobs or end-of-line. Such configurability has an impact on the SW in terms of different SW builds or of its application.

   Arbeitspaket
      Arbeitspaket (German), work package
      It's a planning element, which can be allocated to a responsible person (e.g. developer) for further planning and development. For a work package you define content, extent (approximations) and work results.

   Architecture Description
      The architecture description expresses the architecture by means of artifacts.

   Architecture View and Viewpoint
      Term definitions from ISO42010 (page 2f)Architecture viewpoint = “set of conventions for the creation, interpretation and use of an architecture view”Architecture view = “information part (3.14) comprising portion of an architecture description”Page 9f:An architecture description contains one or more architecture views. An architecture viewpoint governs one or more of these architecture views. A specification of an architecture viewpoint establishes the conventions for creating, interpreting, presenting and analysing a view to address the concerns framed by that viewpoint.The SPES modeling framework distinguishes between the following four viewpoints: Requirements, Functional, Logical, Technical (page 5).

   Artefact (das_prolib_glossary:Artefact)
      In terms of Configuration Management: all work products (documents of prototype states, documents, records, HW-states, etc.). An artefact is a synonym for product / element. Any products which are created in the framework of the development process are called artefact.

   Assessment
      Measurement or investigation activity for comparing miscellaneous characteristics of an organization / unit with specified requirements and for detection if each characteristic is achieved.

   Attribute (DOORS)
      DOORS stores information of modules and objects (e.g. requirements) as attributes. An attribute consists of attribute type,  attribute definition and attribute value. E.g. the status of a requirement is stored in the attribute DA_Status_Variant, which is an enumeration with different status values (submitted, agreed, rejected, …).
       
      Note: attributes can be displayed as columns in DOORS.

   Audit
      An independent check of one or more work products to evaluate compliance to specifications, standards, contractual agreement or other criteria.

   Aufzeichnung
      Record: a not changeable document (e.g.: measurement results, tape records and so on).

   Bosch Engineering System
      Bosch-overall process landscape from the product idea to after market

   Bosch Human Resource System
       (Bosch-overall human resource processes)

   Bosch Initiative for Software determined Systems
      Bosch Initiative for Software determined Systems

   Business Improvement Team
      Business Improvement Team: review board for process tasks on group manager level

   Blockschaltbild
      Block diagram

   Baseline (das_prolib_glossary:Baseline)
      The "Baseline" is a set of versioned items belonging together within a version control system. For instance, assume an "System Architecture" with multiple "Components" whereby each "Component" is individually under version control. The Baseline denotes for each "Component" the version which has to be considered for a specific release of the "System Architecture".

   Bitbucket
      Bitbucket is a web-based file hosting service for software development projects which uses Git, which is a free distributed version control system for files.More details can be found here.

   Beobachtungswürdiger Algorithmus
      Refer to "Codex Concern"

   Bill of Material
      set up in SAP is the list of all needed parts/components and documents for assembly and plant test. Refer to work product SAP-BOM.

   Bosch GlobalNet
      The "Bosch GlobalNet" is the name of the Bosch Group intranet as defined in CD 04330 The Bosch Group Intranet Bosch GlobalNet (BGN).

   Bosch Product Requirements Specification (RBRS)
      The "Bosch Product Requirements Specification" (Pflichtenheft) contains "Requirements" for all involved Domains.
      
      
      
      
       
      
      
      Subject
      
      
      Cardinality
      
      
      
      
      Bosch Product Requirements Specification:
      
      
      "System Requirements Specification"
      
      
      Single (required)
      
      
      
      
      "Software Requirements Specification"
      
      
      Single (required)
      
      
      
      
      "Hardware Requirements Specification"
      
      
      Single (required)
      
      
      
      

   Budget approval/baseline (YAP)
      The baseline of a project budget is also an approval of the project budget and is handled with the creation of an MCR version called "YAP". For more details how this process works see Link - iGPM MCR (Docupedia).

   Business Plan
      For more details of the BU process see Link - Strategic R&D Planning & Current Forecast (CF) (Docupedia).

   Change Control Board
      Change Control Board

   CFR-Index
      Criticality-, Feasibility- and Risk-Index (CFR-Index, see Method - How to Analyze Requirements

   Capability Maturity Model Integration
      Capability Maturity Model Integration

   Conformity of Production
      Conformity of Production

   Commercial off-the-shelf
      Commercial off-the-shelf are mass-produced products from the electronic or software sector which are sold in huge quantities and which are build totally similar.

   Cockpit Chart
      Cockpit Chart

   ClearQuest
      ClearQuest; obsolete tool for tracing changes - Change & Defect

   Change Request
      Change Request

   Customer Requirements Server
      Customer Requirements Server concerns all  generic requirements specified by the customer which are valid across divisions and/or projects (or products). Link to CRS: Tool - Customer Requirement Server (CRS).

   Closing Vehicle Warning
      Closing Vehicle Warning

   Calibration data
      "Calibration Data" is a term used by ISO26262 which is related to the XC-DX term / work product "Application Data".

   Cascading failures
      Failure of an element causing another element or elements of the same item to fail (according ISO 26262-1 Clause 1).

   Closed Variation Point
      The "Closed Variation Point" is a "Variation Point" that has a clearly defined set of enumerated Variations. The set of "Variations" is defined at the design phase of the "Variation Point". In contrast to the "Open Variation Point", the set of Variations is fixed and cannot be extended after its design phase.

   Codex Concern
      Codex Concern is a function / feature / characteristic / service that might be non-compliant with the principles of the Product Compliance Code (RBGF182). For example:- Compliance with laws and regulations- Compliance with State of the Art- Prohibition to develop functions for cycle/ test recognition- Prohibition to optimize an application purely to a test cycle- Compliance with the Bosch principle "Invented for Life" and the management policies derived from it (Codex Management Policies), if applicable.Note: the predecessor term for Codex Concern was the Algorithm Wort Monitoring (AWM) or Beobachtungswürdiger Algorithm (BoA in German).

   Codex Management Policy
      Codex Management Policies are mandatory guidelines set by Bosch management that have been derived from the principle "Invented for Life". For a list of currently valid Codex Management Policies, see Information - Released Codex Concerns List, sheet "Codex Management Policies".

   Commitment
      Refer to Product Commitment

   Common cause failure
      Failure of two or more elements of an item resulting from a single specific event or root cause (according ISO 26262-1 Clause 1).

   Compliance
      Refer to Product Compliance

   Configuration Data
      "Configuration Data" is a term used by ISO26262 which is related to the XC-DX term / work product "SW Build Configuration Data".

   Confirmation measures
      Confirmation measures are confirmation reviews, functional safety audits, functional safety assessments (ISO 26262-2 Clause 6).

   Conformity
      Refer to Product Conformity

   Constraint (das_prolib_glossary:Constraint)
      A "Constraint" limits the "Solution Space". "Constraints" are described by Resource Requirements which specify available development and implementation resources. Development and implementation resources can be:
      
      Technologies (e.g. sensing technologies, algorithms,...)
      E/E resources (e.g. computing power, memory capacity, network bandwidth, power consumption,...)
      Installation conditions (e.g. high, width, weight,...)
      Organizational ones (e.g. costs, manpower, time,...)
      

   Contracting
      Internal contract between the line organization and the project (analogue to Project Charter).

   Contractual Obligations
      All agreements between Bosch and the Customer which are agreed in the contract, e.g. homologation / type approval, standards to be applied.

   Control Plan (CP)
      Describes process- and test steps relevant for (sample) production. Refer to CDQ0301 Management of Characteristics.

   DAPAS
      Editor for the creation of test and alignment rules.

   Deckungsbeitrag
      Contribution margin

   Development Interface Agreement
      Agreement between customer and supplier in which the responsibilities for activities, evidence or work products to be exchanged by each party are specified (according ISO 26262-1 Clause 1).

   Dienstleister
      Service Provider

   DOORS
      Dynamic Object-Oriented Requirements System, a Requirement Engineering Tool from IBM 

   Design Review based on Failure Mode
      Refer to the work products System DRBFM and HW DRBFM

   Delivery Release of Product
      Refer to Method - Delivery Release of Product (DROP) Guideline

   Deviation List
      Deviation List

   Dauer
      Difference in time (e.g. in days) from start to finish of a task (minus non-working days). Duration= Effort/Resources + interruptions.

   Definition (das_prolib_glossary:Definition)
      Prefix of process resource, which is binding and has to be followed/used (e.g. mandatory document). For details please refer to Definition - Process Resource Naming Convention.

   Delta-Quality Assurance
      Successional Quality Assurance activity for inspection of the deviation of the previous QA activity

   Delta-Quality Gate
      Subsequent Quality Gate (QG) for checking of the deviation of the previous QG; for versions of a product

   Design (das_prolib_glossary:Design)
      A "Design" is a concept that determines one or more elements of the "System Architecture". More precise it is a translation step from the "System Breakdown Structure" to the "System Architecture".

   Design Review Documentation
      Design Review Documentation is the documentation of the performed review of the architecture/design; refer to Architecture / Design Work Product section.

   Design for Reliability
      
      All activities from product innovation to product conception serving to design a design element in such a way that for stated requirements stress will not exceed strength.Design for reliability comprises:
      
      The gathering of reliability requirements
      The optimization of stresses via solution principle and design
      The optimization of the strengths via solution principle, design, material and manufacturing processes.
      
      For more details, refer to Information - DfR Overview.
      

   Definition of Done
      The Definition of Done (DoD) is doing the thing right and the Acceptance Criteria is doing the right thing. That’s why it is very important to combine both concepts: doing the right thing right.For agile teams using SAFe® method several more detailed information is available in the web.

   Domain (das_prolib_glossary:Domain)
      A "Domain" is a dedicated field of knowledge within a System. Typical Domains are the software and hardware domain. In parallel to that, processes or tests can be separate "Domains". For example, a system design/concept for protection of an ECU against destructive temperatures may contain the following tasks/activities, which are mapped to different "Domains":
      
      Identify temperature-critical HW parts: Organizational/department domain
      Place temperature sensor next to critical HW parts, e.g. CPU: HW domain
      Based on received temperature values, reduce calculations on CPU: SW domain
      Prohibit the customer to use the ECU in ECU-destructive temperature ranges: OEM domain
      

   Dynamic Architecture
      The dynamic architecture focuses on behavioral aspects of an architecture. This includes interactions between particular architectural elements, communication protocols or call sequences, activity flows, state transitions and signal timings.

   Dynamic Software Architecture
      The "Dynamic Software Architecture" is one part of the "Software Architecture". It provides a "Dynamic Architecture View" of the "Software Architecture".

   Earnings Before Interest and Taxes
      Earnings Before Interest and Taxes

   Engineering Change Request
      Refer to work product ECR Record

   Electronic Control Unit
      Electronic Control Unit

   E/E product
      Product that consists of electrical and/or electronic elements, including programmable electronic elements (according ISO 26262-1 Clause 1).

   E/E system
      System that consists of electrical and/or electronic elements, including programmable electronic elements (according ISO 26262-1 Clause 1).

   EMC/EMV
      Electromagnetic Compatibility (Elektromagnetische Verträglichkeit in German)

   Entwicklungsmuster
      Development Sample

   Engineering Process Group
      
       Board of process experts.
      Exchange and decision board of process experts.
      Operative support of the project PJ-ENP in the implementation of the strategic process standards. Adjustment of the process definitions over process borders. Definition, maintenance and improvement of the processes which are required from the organization. The EPG creates and checks procedure directives and supporting material (Templates, work flow diagrams, Checklists, etc.) for the development areas. Additionally the EPG supports the projects in appliance of general processes for the fulfillment of project requirements.
      

   Erstwerkzeugsanschaffungskosten
      Initial Costs for Special Tools

   Erzeugnisklasse
      Product Class

   Enterprise Dashboard
      Enterprise Dashboard was a database for handling project status data. It was replaced by a successor tooling. Refer to the work product Metrics Report for details.

   Estimation Conclave
      An "Estimation Conclave" is the execution of estimations in the team. Several people are discussing together how each estimation object has to be evaluated from the view of the overall project. This usually leads to a valuation, which is accepted from all people involved, with the following advantages:
      
      
      everybody is aware of the unsteadiness in the project.
      
      
      everybody has the same level of information.
      
      
      everybody accepts the estimated value because of the consensus.
      
      

   Estimation Method
      An "Estimation Method" describes the substantial procedure at the execution of an estimation. There are very many estimation methods which provide on the basis of different approaches a result of a measurement for the outline of an estimation object. On the basis of the underlying metric the effort (or similar) is detected. Possible approaches of a method: counting numbers of requirements / Feature-Points / LoC, etc.

   Estimation Object
      The "Estimation Object" defines the subject of the estimation. Typical estimation objects in XC-DX:
      
      
      the project size (e.g. number of bumper applications, number of releases, LoC, number of requirements)
      
      
      the effort (in hours)
      
      
      critical CR (e.g. RAM, ROM)
      
      

   Estimation Procedure
      An "Estimation Procedure" is an estimation method which is provided with detailed instructions, often tool-supported.

   Estimation Process
      The "Estimation Process" is about with regard to content and time the workflow of the estimation in the framework of processing the overall project.

   Estimation Time
      The transaction of estimation is a question of a continuous task at certainly defined Estimation Times. The nearer the estimation time is at the end of the project the more sure the estimation gets. Depending on the estimation time different estimation methods can be used.

   Example
      Prefix of process resource, which shows an example e.g. of a filled template. For details please refer to Definition - Process Resource Naming Convention.

   Focus Analysis Matrix
      Refer to work products System Focus Analysis Matrix (FAM), SW Focus Analysis Matrix (FAM) and HW Focus Analysis Matrix (FAM).

   Freedom From Interference (das_prolib_glossary:FFI)
      See Freedom From Interference

   FLUX
      Flux is a tool to model the software architecture. More details can be found here.

   Failure Mode and Effects Analysis
      Failure Mode and Effects Analysis (FMEA). The FMEA is an analytical method of preventive quality management in product development and process development.
      
      Process FMEA:The Process FMEA analyzes the design of processes in terms of quality, from incoming goods to delivery to the customer.  Refer to work product Process FMEA.
      Design FMEA:The Design FMEA is a method to analyze the design of the product, product parts and their interfaces in terms of their quality and identify technical risk in a systematic Approach. Refer to work products Design FMEA System and Design FMEA Component.
      

   Failure Modes, Effects and Diagnostic Analysis
      The FMEDA is used for verification of the ASIL levels for each of the functional safety requirement. Safety analysis, i.e. evaluation of failure rates, failure modes, diagnostic coverage and the related metrics is performed and the consequent HW safety requirements and HW related SW safety requirements are derived.

   False Negative
      Missing triggering of an actuator although it is required in the traffic situation, e.g. no braking to a pedestrian in critical distance in front of the vehicle.

   False Positive
      Undesired triggering of an actuator although it is not required in the traffic situation, e.g. autonomous braking without critical traffic situation.

   Field Performance Issue
      Obsolete for Field Performance Issue. Field Performance Issue (FPI) has been renamed into "Performance Issue" since R18.3.
      A Performance Issue can also base on a FP/FN.

   First Pass Yield
      First hit quote in the development, QAs, in the production, is used in the TTM-measurement of the SW-Development.

   Functional Safety Management
      Functional Safety Management

   FSW
      Fahr-Software

   Fail Safe Concept
      The Fail-Safe concept is a safety concept for prototypes that enables the "safe" use of test vehicles on public roads or on test sites. The Fail-Safe concept consists of several additional technical measures (e.g. modified test vehicle with test equipment, modified Device Under Test (DUT)) and appropriately trained test drivers (incl. driver instructions) as well.

   Failure (das_prolib_glossary:Failure)
      Termination of the ability of an element, to perform a function as required NOTE Incorrect specification is a source of failure (source: ISO IS 26262).

   Fault (das_prolib_glossary:Fault)
      Abnormal condition that can cause an element or an item to fail (source: ISO IS 26262).NOTE 1: Permanent, intermittent and transient faults (especially soft-errors) are considered.NOTE 2: An intermittent fault occurs time and time again, then disappears. This type of fault can occur when a component is on the verge of breaking down or, for example, due to a glitch in a switch. Some systematic faults (e.g. timing marginalities) could lead to intermittent faults.

   Fault tolerance time interval
      Time-span in which a fault or faults can be present in a system before a hazardous event occurs (according ISO 26262-1 Clause 1).DX-specific interpretation: time from point at which a wrong request is sent to a partner subsystem (e.g. brake, engine) on the bus interface due to a fault in the system until the point at which the sending of the wrong request is corrected.

   Feature (das_prolib_glossary:Feature)
      A Feature describes a partial property of a System-Function (see related Glossary description). Several Features together build the whole content of an overall defined "System-Function"(see related Glossary description). All Features in a project are therefore part of a breakdown structure of all customer requirements.Additional information 1: System-Functions and Features are mainly needed to enable proper planning and simultaneous engineering. System-Functions are therefore used to break down the project development scope, which is defined by the Stakeholder Product Requirement Specification, into smaller work packages. Those smaller work packages are then further broken down into smaller sub-work packages, defined as Features.Additional information 2: A Feature is a part of a System (see related Glossary description) that can be experienced from outside. It is delimitable and provides value for requirements stakeholders, such as customers. The set of features defines the visible "System" behavior.Additional information 3: Two "Systems", with "Features" that behave the same, can not be discriminated from each other. A "System"(see related Glossary description) must have at least one "Feature", otherwise it could be replaced by nothing and would still do the same.Additional information 4: As Feature is a systemic term, it is only relevant and used in projects with a systemic development scope. E.g. the term is not used in the project PJ-IF, as this is a project with only Software-Scope. It is also not used in PJ-RC, as this is a project with only Hardware Scope.Examples: "Identify Warning Signs“ and "Identify Information Signs“ are Features of the System-Function "Traffic Sign Recognition".
      

   Focus Project
      For definition please refer Information - Focus vs Non-Focus Project.

   Focus Project Review Meeting
      The purpose and scope of Focus Project Review Meeting is described in Information - Focus Project Review Meeting (Docupedia).

   Freedom From Interference (das_prolib_glossary:FreedomFromInterference)
      Absence of cascading failures between two or more elements that could lead to the violation of a safety requirement (according ISO 26262-1 Clause 1).

   Freeze
      "Freezing" of the actual state of defined documents at a defined date.

   Functional Requirement
      Functional Requirements are statements that identify what a product  must accomplish to produce required behavior and/or results. For more details refer to Definition - Requirements Types.

   First Sample Test Report
      First Sample Test Report

   GAUDI
      Programming language for Bosch End of Line Test Systems

   Generic Goal
      Generic Goal

   Geschäftsleitung
      Geschäftsleitung (German), Company Management

   Generic Practice
      Generic Practice

   Global Quotation Evaluation-Sheet
      Global Quotation Evaluation-Sheet

   Git
      Git is a free distributed version control system for files. More details can be found here.

   Good Practice
      Prefix of process resource, which optionally can be followed/used. For details please refer to Definition - Process Resource Naming Convention.

   Gruppenleiter
      Group Manager

   Hardware
      Hardware

   HW Component
      Consists of either the electronic, mechanical, optical, firmware ... HW Modules. See Good Practice - HW Architecture Elements Hierarchy - Video.

   Hardware Entwicklung
      Hardware Development

   HW Module
      Provides a HW-function (i. e. Bus-Interfaces, power-supply, voltage-monitor, reset-circuit, housing, ...), it consists of several HW-parts. A HW-Module is integrated by RB. See Good Practice - HW Architecture Elements Hierarchy - Video.

   HW Part
      Primitive/physical HW-Building block, realized as electronic part (i.e. resistor, capacitor, transistor, IC, screw, lenses, and so on), listed in the BOM.See Good Practice - HW Architecture Elements Hierarchy - Video.

   HW Part Qualification
      ISO26262: Component Qualification

   HW-related SW
      HW-related SW is SW implemented on HW components to enable the HW to run.E.g. each Microcontroller has a specific SW which is usually provided by the supplier and need to be configured by the project for the intended use.

   Hardware as a Product
      Hardware as a Product (HaaP) - this is a HW only product which is SW independent. Hardware as a Product description as defined in the document: "Business Model Archetypes (V1.0 Jul.20) | BBF — BBM Business Framework", see MSN Library - Whitepapers - Welcome to the M/MSN - New Business - Community Wiki (bosch.com)."The business model archetype "HaaP" reflects the singular provision of hardware to the customer through a physical supply chain. The hardware is (developed and) produced by Bosch based on its own (off-the-shelf product) and/or customer specifications (customized product). The hardware may or may not contain software to trigger its intended functionality, which is embedded into the hardware."
      See more: Definition - Product Type.

   Hardware Architecture
      The "Hardware Architecture" is that part of the "System Architecture" which covers the hardware Domain.
      It may be decomposed into the sub-domains Mechanical Hardware, Low Frequency Electrical Hardware, and High Frequency Electrical Hardware.
      The "Hardware Architecture" describes the "Hardware Elements" including interfaces and assigns responsibilities to each of them. There may be a hierarchy regarding those elements. The "Hardware Architecture" includes static as well as dynamic aspects – the Static Hardware Architecture and the Dynamic Hardware Architecture.

   Hardware Feature
      Property of the hardware element which characterizes required behavior, e.g. tightness, vibration robustness, EMC robustness, processability, disposability …

   Hardware Requirement
      A Hardware Requirement is a Requirement for Hardware Elements that describes the characteristics, parameters and tolerances in relation to verification conditions. Constraints are also Hardware Requirements but with a limited degree of freedom for the implementation.

   Hardware Requirements Specification (HWRS)
      Artefact; Part of RBRS; Contains hardware implementation requirements.

   Hardware Safety Requirement
      Hardware safety requirements are safety requirement to be met by hardware. They are derived from technical safety requirements allocated to hardware and are specified within the project.

   Hazard (das_prolib_glossary:Hazard)
      Potential source of harm/endangerment, on vehicle level referring to physical injury or damage to the health of people (CDQ0303).

   Institute of Electrical and Electronics Engineers, Inc.
      Institute of Electrical and Electronics Engineers, Inc.

   Individual Evaluation Sheet
      Individual Evaluation Sheet

   Innovation Gate
      Check of certain criteria in innovation management.

   ISO (TS, 12207, 15504, 16949, ... )
      International Standards Organization (Technical Specification)

   Implementation (das_prolib_glossary:Implementation)
      One of the core process workflows in the software engineering process whose purpose is to produce and test units and components.

   Implementation Composite
      An "Implementation Composite" is an element that structures a "Component" into a sub element group. The "Implementation Composite" contains zero or more "Implementation Composite" and zero or more "Implementation Module".The following relations shall be defined for the Implementation Composite:
      
      
      
      
       
      
      
      Subject
      
      
      Cardinality
      
      
      
      
      Implementation Composite:
      
      
      "Element Description"
      
      
      Single (required)
      
      
      
      
      "Implementation Module"
      
      
      Multiple
      
      
      
      
      "Implementation Composite"
      
      
      Multiple
      
      
      
      

   Information
      Prefix of process resource, which contains background information. For details please refer to Definition - Process Resource Naming Convention.

   Integrated Software
      Refer to work product Integrated Software

   Integration Test (das_prolib_glossary:IntegrationTest)
      Integration test checks the correct functionality of all standalone elements (e.g. modules, components) after their integration. The goal of the integration test is to find error conditions in the interfaces and the interaction between the standalone elements.

   Integrity (das_prolib_glossary:Integrity)
      Integrity in the context of configuration management is an important safety requirement. The integrity of information is guaranteed, if the information is unchanged during a defined time frame (e.g. during transport from A to B, or the storage in a file system). Each data element remains as it was left by its authorized user. Data integrity covers all aspects which supports and secures correct and reliable working with databases.

   Item
      System or array of systems to implement a function at the vehicle level, to which ISO 26262 is applied (source: ISO IS 26262).

   JIRA
      Jira is a proprietary issue tracking product developed by Atlassian that allows bug tracking and agile project management. Refer to term "T&R".

   Kraftfahrt- Bundesamt
      Federal Office for Motor Traffic

   Kundenspezifikation
      Kundenspezifikation (German), Customers Specification

   Kernteamsitzung
      Steering Committee

   Kostenverfolgungstafel
      Refer to work product Cost and Effort Estimation Table

   Key Milestones
      Key Milestones are quality project milestones where Quality Gates have to be planned. Major SW Releases should be planned with SYS-SW QG’s. Major SW Releases between Key Milestones should be planned with the Release Evaluations.

   Life Cycle
      Life Cycle

   Lane Change Assist
      Lane Change Assist

   Life Cycle Management
      Life Cycle Management

   Lane Departure Warning
      Lane Departure Warning

   Lane Keeping Support
      Lane Keeping Support

   Lessons-Learned
      Lessons-Learned

   Lieferantenmanagement
      Supplier Management, refer to process Supplier Agreement Monitoring (MAN_SAM).

   List of Open Point
      List of Open Point, refer to term "OPL"

   Long Range Radar
      Long Range Radar

   Label
      Labels are used for products / items under software configuration management control. A label must be created manually by the designated user and should include a unique version number, and if necessary a brief description.

   Limitation
      Limitation is
      
      
      a restriction of the product functionality or
      
      
      the known risk for a restriction of the product functionality which bases on a Problem as defined in Definition - Problem.
      
      
      Further additional information requested by the customer/stakeholder regarding deviations from project or delivery scope can be communicated as Limitation.

   Link
      Prefix of process resource, which contains a link to external content of DAS Process Landscape. For details please refer to Definition - Process Resource Naming Convention.

   Lines of Codes
      Lines of Codes

   Letter of Nomination
      Letter of Nomination

   Measurement and Analysis
      Measurement and Analysis

   Maschine Anlage Einrichtung
      Maschine Anlage Einrichtung (German), high-value assets

   Mitarbeitergespräch
      Goal & Performance Dialogue

   Method Description
      Method Description

   Measurement Data Desciption
      Measurement Data Desciption

   Measurement
      Measurement

   MKS
      Tool for configuration management. Application to freeze documents especially software documents like files etc. (deprecated)

   Monocular Video Object Detection
      Monocular Video Object Detection

   Mitarbeiter
      Staff

   Master-Testplan
      The master-testplan is prepared by the (main) test coordinator. The main goal of the master-testplan is the documentation of the project organization for test activities and test strategies.

   MeasDB
      MeasDB was a database for handling project status data. It was replaced by a successor tooling. Refer to WP Metrics Report for details.

   Measurement indicator
      Measurement indicators contain the reporting unit as well as further units which are necessary for the internal project steering, but are not mandatorily reported in the KTS.

   Method (das_prolib_glossary:Method)
      Prefix of process resource, which is binding and has to be followed/used (e.g. mandatory method description like guideline). For details please refer to Definition - Process Resource Naming Convention.

   Metric
      A quantitative measurement of the implementation of predetermined characteristics / attributes for a system, component or process.

   Milestone (das_prolib_glossary:Milestone)
      A planned event to reach a defined goal. It is often used to monitor progress.

   Night Vision Lane Departure Warning System
      Night Vision Lane Departure Warning System

   Night Vision
      Night Vision

   Non-Functional Requirements
      Non-Functional Requirements are statements that identify properties of a system that are not linked to specific behavior. They define criteria to judge the overall operation of the system, SW or HW. Non-Functional Requirements typically address concerns relating to
      
      legal and standards to be used
      quality and performance
      reliability
      manufacturability, etc,..
      
      Non-Functional Requirements are handled in the same way as functional requirements, i.e. trace to SWRS or HWRS, to architecture and verification is mandatory.  For more details see Definition - Requirements Types.A textual example for a Non-Functional Requirement is: "The system shall be operational for at least 100000 drive cycles" or " The SW shall use less than 24kB of stack".

   Non-PEP Project
      Non-PEP project is e.g. organizational development project, IT project, or manufacturing relocation project (according to the CD06202).
      Non-PEP project is characterized by all of the following pre-conditions:
      
      
      The non-recurring temporary endeavor undertaken contains sufficient uncertainties (risks) and therefore requires project management
      
      
      The activities do not result in a product of a XC product class
      
      
      The duration is more than 6 months
      
      
      More than two line organizations are involved
      
      
      Other activities shall not be described as a Non-PEP project.Once the requirements above are fulfilled, the sponsor contacts PMO for selecting the appropriate project manager. The project manager then consults with PMO for the selection of adequate tools, processes, templates and conducting of a PIA workshop.For a Non-PEP project the central directive MP-201.03 XC Manage non-PEP projects is applicable. The ProLib Project Management process does not further specify BU specific procedures for Non-PEP projects.

   Non-Technical Requirement
      Non-Technical Requirements are requirements which do not specify any properties of the product. They specify any other aspects like project organization, documentation or test procedure which do not affect the properties of the product. Non-Technical Requirements are usually handed-over with other technical stakeholder requirement specifications. During Requirements Elicitation Non-Technical Requirements shall be identified, agreed and referenced to its evidence (e.g. with external link to realization and comment or separate document on RBRS level for non-technical requirements). In contradiction to technical requirements, it is not mandatory to derive non-technical requirements to other requirements levels. For more details see Definition - Requirements Types.A textual example for a "Non-Technical Requirement" is “The feature planning of the supplier has to be updated on a monthly basis".

   On Board Diagnosis
      is a system for vehicle diagnostics which ensures that the vehicle meets the emission limits over the whole useful lifetime. Regulated by laws.

   Original Equipment Manufacturer
      Original Equipment Manufacturer

   Open Points List
      Refer to work product Open Point List (OPL)

   Open Source Software
      Open Source Software

   On Time Delivery
      On Time Delivery; Indicator for meeting deadlines. Term of TTM Initiative.

   Operating Value Contribution
      Operativer Wertbeitrag (German)

   Open Variation Point
      The "Open Variation Point" is a "Variation Point" where the set of its "Variations" is not defined at the design phase of the "Variation Point". Therefore, the "Open Variation Point" can be extended at a later point in time.

   Prüf- und Abgleichvorschrift
      Test and Calibration Specification, refer to PAV Specification

   Predictive Brake Assist
      Predictive Brake Assist

   Predictive Collision Warning
      Predictive Collision Warning

   Project Development Plan
       Obsolete, now: Project Management Plan (PMP)

   Predictive Emergency Braking
      Predictive Emergency Braking

   Produktentstehungsprozess
      The Product Engineering Phase (PEP) Model is a basic phase model providing an overview of the life of a product from the start of innovation to the end of fulfilment. It consists of the following standard product phases:
      
      Innovation phase defined in PA-203 - XC Create Innovations.
      Acquisition phase defined in PA-204 - XC Acquire Business.
      Realization phase defined in PA-201 - XC Configure and Steer Development Endeavors.
      Fulfilment phase defined in PA-208 - XC Fulfill Orders.
      
       
      Refer to Definition - Product Engineering Phase Model (PEP)

   Platform
      Platform

   Project Management Plan
      
      
      
      
      Project Management Plan (PMP) describes in detail the plans and strategies regarding how the project will be executed, monitored and controlled to reach the project targets.
      Refer to work product Project Management Plan.
      
      
      
       
      
      
      

   Prüfmittelüberwachung
      Laboratory scopes (updates and new documents) have to be published in process ORG_PMÜ as part of quality management system documentation.
      Refer to Prüfmittelmanagement (ORG_PMÜ)

   Production Part Approval Process
      Which is described in Release Management (MAN_REL) process

   Planned Production Cost
      Planned Production Cost (German: PHEK Planherstellkosten)

   Process Steering Committee
      PSC is used for several topics:- Process Steering Committee, for more details see role description PSC.

   Part Change Notification
      Refer to work product Part Modification Notification.

   Part Information Notification
      Part Information Notification

   Part Termination Notification
      Refer to work product Part Modification Notification.

   Policy
      "Division-Principle (strategy, guidelines). A guideline which is introduced by the upper management, erected on a project or an organization for affecting and causing decisions."

   Problem
      
      
      
      
      Refer to Definition of the term "Problem
      
      
      
      

   Product Type
      See Definition - Product Type.

   Project Charter
      
      
      
      
      Project Charter (PjC) is a document which formally authorizes the existence of the project and provides the project management roles with the authority to apply organizational resources to achieve the project targets.It establishes a partnership and determines (internal and external) agreements between the performing and requesting organizations.
      Refer to work product Project Charter
      
      
      
      

   Project Impact Category
      PIC must be calculated for any PEP-project based on the Definition - Product Engineering Phase Model (PEP):
      
      For a platform project the calculation is done with Platform Project Impact Category during the innovation management process.
      For a customer project including a minor change the calculation is done with Acquisition / Project Impact Category during the acquisition process.
      
      When the project is started, the PIC must be recorded in the Project Management Plan (PMP) in the chapter for project classification.The PIC determines certain tailoring possibilities described where relevant in the process landscape.
       
      See Definition - Project Impact Category (PIC)

   Project Setup
      
      
      
      
      The project setup depends on the way a project is braking down, planning, scheduling and executing its project scope.The recognized project setups are:
      
      
      Classic (Waterfall)
      
      
      Agile e.g. SAFe or any other scaled agile framework
      
      
      Hybrid i.e. mix between classic and agile
      
      
      
      
      
      

   Project Steering Customer
      Project Steering Customer, for more details see Method - Project Steering Guideline.

   Project Type
      See Definition - Project Type.

   Pull Request
      The Pull Request is a mechanism that triggers a code review and merges the proposed changed code into the official development branch, i.e. a request to pull the changes from one branch into another, e.g. Feature Branch into Develop Branch. This mechanism ensures that all committed changes are reviewed prior merging to the official development branch.Further Information: https://en.wikipedia.org/wiki/Distributed_version_control

   Quality Management
      Quality Management

   Quality Gate
      Quality Gates are milestones in a development project, at which the approval of the next project step is decided based on clearly defined quality criteria. Refer to Definition - Quality Gates for more details.

   Risk Assessment
      Refer to work product Risk Assessment Report

   RASIC
      
      
      
      
      R - Responsible: The responsible of a process activity has to do/perform/execute the respective process step, and generates the respective work products.He is responsible for the result of the corresponding process step including its output work products.Additional info:
      
      
      The responsible role may delegate the execution of the activity or parts of the activity to another role after agreement with the project managers. The responsibility for the correct execution and fulfillment of the activity remains with the main role originally named in the process description.
      
      
      The responsible may (actively) request support from supporting roles (S).
      
      
      Has to inform (actively) roles which are to be informed (I).
      
      
      A - Approving: Has to approve the result of a process step and output work products.
      S - Supporting: Has to provide requested support. The responsible person (R) has to request actively.
      I - Informed: Has to be informed about the progress of activities and / or results. The responsible person (R) has to inform (push principle)!C - Consulting: Advises on the work package. If needed, can be consulted according to content of work product; No responsibility for work package result.
      
      
      
      

   Resource Management & Planning
      Tool for Resource Management & Planning

   Return on Investment
      Refer to work product ECR Profitability Calculation

   Re-use
      Takeover and adaptation (if necessary) of existing content (e.g. from platform, supplier, etc.) to fulfill the project requirements.A detailed definition related to re-use of content is described in the following instruction Method - Re-use Guideline
       
      For the re-use of SW components not developed according to ISO26262 a additional description is provided in the following instruction Information - Qualification of re-used SW Components (ISO26262).
       
      Re-use of HW element:The re-use of HW modules/parts from other products with functional safety aspects are defined as part of the HW Detailed Design and Implementation process.For the re-use of parts and assemblies and, if existing, from mechanics design catalog follow the HW Detailed Design and Implementation Process.

   System Safety Requirements
      Refer to term Technical Safety Requirement

   Requirements Exchange Procedure
      Refer to work product Requirements Exchange Procedure

   Resource Consumption
      The "Resource Consumption" denotes the actual resources allocated by a "Component" within a "System Architecture". Mandatory resources for which the "resource consumption" has to be noted are:
      
      the RAM and ROM consumption
      the runtime consumption
      
      The runtime consumption is only relevant for "Components" containing "Runnables". "Components" that do not have any "Runnable" are considered as framework "components" which do not consume any runtime by themselves but indirectly by other "Components" having a "Runnable" that uses this framework component

   SAE Level Classification
      SAE (Society of Automotive Engineers) Level classification according to SAE J3016:
      
      Level 0: No Driving Automation
      
      Level 1: Driver Assistance (German: Assistiertes Fahren)
      
      
      Level 2: Partial Automation (German: Teilautomatisiertes Fahren)
      
      
      Level 3: Conditional Automation (German: Hochautomatisiertes Fahren)
      
      
      Level 4: High Automation (German: Vollautomatisiertes Fahren)
      
      
      Level 5: Full Automation (German: Fahrerlos/Autonom)
      
      
      

   System Architecture Team
      System Architecture Team

   SDR
      System/Software Delivery Responsible, refer to role SDR: System/Software Delivery Responsible

   Software Engineering Group
      Software Engineering Group - A combination of responsibles of the SW-Development and the project maintenance from management and technology (that means requirements analysis, design, code and test).

   Security Engineering Process
      Refer to Security Engineering Process (ENG_SEP)

   SESAM
      Software/System Engineering Self Assessment Method

   Start of Production
      Start of Production

   Safety of the Intended Functionality
      
      
      
      
      Refer to process Safety of the Intended Functionality (ENG_SIF)
      
      
      
      

   Specific Practice
      Specific Practice

   SPICE
      Software Process Improvement and Capability Determination (ISO/IEC 33020); derived thereof is Automotive SPICE

   Software Quality Responsible
      Software Quality Responsible

   Slide View Assist
      Slide View Assist

   SW-Maturity Metric
      Metric for measuring the completeness of the implementation and of the artefacts.

   Software as a Product
      SaaP is a SW only product which is HW independent.
      Description as defined in the document: "Business Model Archetypes (V1.0 Jul.20) | BBF — BBM Business Framework", see MSN Library - Whitepapers - Welcome to the M/MSN - New Business - Community Wiki (bosch.com)."The business model archetype “SaaP” reflects the singular provision of software to the customer through a digital distribution channel (i.e. CD, memory stick, download), which is independent from hardware. The software is written/coded by the supplier on the basis of its own, or the customer's specification.The customer obtains the right to use the software permanently/perpetually. The usage rights are therefore not limited to a defined term. Any usage rights granted to the customer shall be non-exclusive, i.e. Bosch keeps the right to use and commercialize the software beyond the specific customer. In general, source code as well as documentation, which offers the possibility to generate the source code, shall not be made available.The usage rights of the customer with respect to the software have to be defined in detail with regard to the following: necessary scope of the project, non-exclusivity, target market (restriction as to place/ region), transferability and the ability to sub-license. Further rights (e.g exclusive usage rights, modification rights, distribution rights) shall not be granted.". Example product: One Driving functions.
      See Definition - Product Type.

   Safe state (das_prolib_glossary:SafeState)
      Operating mode of an item without an unreasonable level of risk (source: ISO IS 26262).Example: Intended operating mode; degraded operating mode; switched-off mode.

   Safety Element out of Context (SEooC)
      Safety-related element which is not developed in the context of a specific item.
      Note: a SEooC can be a System, a combination of Systems, a Software Component, a Software Unit, a Hardware Component or a Hardware Part.

   Safety Goal
      Top-level safety requirement as a result of the hazard analysis and risk assessment (according ISO 26262-1 Clause 1).

   Safety Plan
      Plan to control and guide the safety activities of a project including dates, milestones, tasks, deliverables, and responsibilities. (according ISO 26262-1 Clause 1). The safety plan is either a separate work product or included in the project's time schedule. The confirmation plan is part of the safety plan. For XC-DX and XC-AD the Safety Plan is managed in three work products: Project Management Plan (PMP), Document Plan and Project Schedule (T&R).

   Security Goals
      In a Threat and Risk Analysis of the project identified not accepted risks regarding security and data protection.

   Service note
      Documentation of safety information to be considered when performing maintenance procedures for the item (source: ISO IS 26262).
      Example: safety operation that can be required during maintenance in a workshop.

   Software Component
      Software Components are architectural elements to fulfill architectural responsibilities.They provide and/or require interfaces and are connected to each other through ports. It contains zero or more Runnable elements.A Software Component represents the lowest level elements of the Software Architecture.For each Software Component a SW Detailed Design is defined.

   Software Interface
      A "Software Interface" is an "Interface" that is provided by a "Software Component". Since the Interface basically consists of an "Element Description", the actual specification containing exact data type descriptions with their value ranges (min, max, physical unit) is provided by the mapping of "Unit" elements to this "Software Interface".
      The following relation shall be defined for the Software Interface:
      
      
      
      
       
      
      
      Subject
      
      
      Cardinality
      
      
      
      
      Software Interface:
      
      
      "Unit"
      
      
      Multiple (required)
      
      
      
      
      Interface:
      
      
      "Element Description"
      
      
      Single (required)
      
      
      
      

   Software Runnable
      A "Software Runnable" is a Runnable that is realized within the software. "Software Runnables" are units that could be called by the middleware.

   Solution Space
      The "Solution Space" represents the "System Architecture" and its implementation. It covers the realization of a product according to "Requirements Stakeholder" expectations. Therefore it includes also the set of all concepts, architectures and derived implementation requirements formulated in a dedicated implementation oriented language. Comparing to the classic V-model it reflects everything but the upper left side. See also "Problem Space".

   State of the Art
      State of the Art Documentation represents the detailed documentation of the SotA relevance and the SotA fulfilled for the product developed by this project.
      Refer to work product State of the Art Documentation

   Special Characteristics
      Special Characteristics are functional relevant characteristics, which are “not functionally robust” and/or “not manufacturing method robust” and cannot be manufactured with the required process quality. Special Characteristics are product characteristics or production process parameters. For more details, refer to the work product Special Characteristics List.

   Stakeholder (das_prolib_glossary:Stakeholder)
      A Stakeholder is somebody with an interest in the project respectively the result. He is not part of the project team but gets involved according to his interests.
      Note: the Stakeholders will be identified and documented in the Stakeholder-Analysis.
      Refer to the generic role stakeholder.

   Static Software Architecture
      Static Software Architecture

   System under Development
      
      Describes that part of the System of Interest (SoI) which the development team is responsible for.SuD is a subset of the SoI. The development team has to consider all relevant system lifecycle aspects.
      Additional information: a SuD can have several SoI.
      Additional information: for Bosch it is important, that the system boundaries of the SuD  are clearly described, to avoid misunderstandings with the customer. The SoI typically is in the authority and responsibility of the customer and Bosch is typically only paid for the SuD.
      

   System (das_prolib_glossary:System)
      A "System" is a set of "System Elements" of usually different Domains that together form new functionalities by appropriate interaction between each other, which is defined in the "System Architecture".Additional information 1: the scope of a "System" is defined with the Stakeholder Product Requirements Specification (RE Tool).Additional information 2: not every Project PJ-XX can be considered as a System.
      Example 1: a Radar Sensor performing defined functionality is a System.Example 2: a Video Camera performing defined functionality is a System.Example 3: a "System of Systems"(see related Glossary description) is also a System (in this case a very complex System).Example for no system: the development and delivery scope of the project PJ-IF (delivers only Software) is no system, but it can be the SW-part of a System. Per definition the delivery of PJ-IF is a "Component Composite"(see related Glossary description).

   System Architecture Breakdown Structure
      The "System Architecture Breakdown Structure" is the decomposition of the "System Architecture" into smaller pieces. It is part of the Solution Space. The "System Composite" is always decomposed into "Components". Non-trivial "Architectures" may require the insertion of additional layers, the "Component Composite".There can be an arbitrary number of such layers between the "System Composite" and the "Component". However, the ratio between the number of sub elements within one layer and the depth of the layer hierarchy should be well balanced. 
      

   System Composite
      The "System Composite" element is the "System Architecture's" root "System Element" of the "System Architecture Breakdown Structure". It may be partitioned by "Component Composites" and "Components".Since it is the root "System Element", it may not be part of any other "System Element" and has no Component Ports to other "System Elements". The absence of the term “system” as root node is intentional, as the system term is ambiguously used (see "System").The following relation shall be defined for the System Composite:
      
      
      
      
       
      
      
      Subject
      
      
      Cardinality
      
      
      
      
      System Composite:
      
      
      "Requirement Allocation"
      
      
      Multiple (required)
      
      
      
      
      "Element Description"
      
      
      Single (required)
      
      
      
      
      "Component Composite sub element"
      
      
      Multiple
      
      
      
      
      "Component sub element"
      
      
      Multiple
      
      
      
      

   System Element
      The "System Element" is the catch all term for everything under the "System Composite" node.

   System Function Design
      The "System Function Design" represents the concept and defines the tasks that need to be realized by the "System" in order to fulfill the "Requirements" of a "System Function". It thereby represents the selected solution of the ("Design") goals of a "System Function" and refers to the solution decision documented in the according "Design Decision Documentation".

   System of Systems (SoS)
      A System of Systems (SoS) brings together a set of systems for a task that none of the systems can accomplish on its own. Each constituent system keeps its own management, goals, and resources while coordinating within the SoS and adapting to meet SoS goals.
      The wording is commonly used within the projects to specify the scope of the projects which is not 100% correct. Therefore make a clear definition for the project scope with using the term ADAS Control System.
      To specify the development socpe within the project use the terms System under Development (SuD) and System of Interest (SoI).
      Additional information: The term SoS often is used, to illustrate, that the system under consideration is very complicated. Yet, just using the term SoS usually does not help. Instead, it is recommended to avoid abstract definitions and describe the specific content and context.

   System Requirements Specification (SysRS)
      Refer to work product System Requirements Specification (SysRS)

   Test Coverage Analysis
      Test Coverage Analysis

   Technical Customer Documentation
      Technical Customer Documentation (TCD) is the technical description of the Bosch product. It contains all information regarding product functions and properties that Bosch has agreed to.The objective of the TCD is to provide a clear description of the scope and limits of the product's function in order to meet legal requirements and enable customers to use the product as intended.RASICR: Acquisition: TAM, Project lifecycle: TPjM/CPOA: see Review and Approval section belowS: PCM/POI: -C: -
      Refer to work product Technical Customer Documentation (TCD)

   Technical Key Player
      Technical Key Player

   Technische Kundenunterlagen
      Refer to term "Technical Customer Documentation (TCD)"

   Training Program
      Training Program

   TR Status
      Trouble Reports Status

   Technical Solution
      Technical Solution

   Typ-Teile-Nummer
      Typ-Teile-Nummer (German), part number

   TVV-Index
      Test-Validation-Verification-Index

   T&R
      Track & Release (Atlassian JIRA), for more details refer to Information - Tool Guides & Links

   Tailoring
      Adjustment of the generic process to the individual requirements of a project.

   Tailoring-Guidelines
      Rules for the adjustment of a process to the project-owned requirements.

   Target Market Countries
      Target markets are countries where the Bosch product is intended to be distributed, consumed or used as an independent component or as part of a Customer product.
      
      Bosch Target Markets are countries where Bosch delivers its product to (e.g. Customer plant, Bosch plant).
      Customer Target Markets are countries where the Customer places the Bosch product on the market (e.g. where Customer sells its vehicles, Customer plant).
      

   Technical Data Packet
      The technical data packet provides a broad description of the products during the whole life cycle. It represents the necessary basis for the development, the production and the supervision of series production of a product. This is realized at XC-DX in the processes project management, configuration management and Hand-over-to-Plant by providing the relevant artefacts. The relevant Artefacts are:
      
      
      management documents (PMP)
      
      
      TCDs (Use-Cases, operation mode, restrictions, functionality)
      
      
      requirements and design descriptions
      
      
      architectural decisions
      
      
      FMEAs
      
      
      connection diagrams, object list, graph, manufacturing instructions, PAVs
      
      
      Code
      
      
      Test result
      
      
      Release-Notes
      
      

   Technical Debt
      In software-intensive systems, technical debt consists of design or implementation constructs that are expedient in the short term but that set up a technical context that can make a future change more costly or impossible. Technical debt is a contingent liability whose impact is limited to internal system qualities — primarily, but not only, maintainability and evolvability.
       
      Technical debt is not …
      … incomplete work for features (If, e.g., the test set is incomplete or reviews are not done, this rather violates process rules. Or, in terms of agile development, the work item has not been completed according to the "definition of done".)
      … a missing feature, or a missing enabler (e.g., in architecture and infrastructure)
      … a Problem. 
      Notes:Although the term is used in software development primarily, it can also be applied to other professions.Further explanation and examples of the use of this term are listed in the Software@Bosch WIKI "2. Understanding Technical Debt".

   Technical Performance Indicator (TPI)
      A Technical Performance Indicator is a Requirement which specifies the performance of the system or the software. To verify a TPI, detailed verification criteria are needed, e.g. scene catalogues, points of interest database. Usually the specified performance is a development target, whose achievement has to be tracked over several releases. For TPIs the same process steps are mandatory as for any other technical requirements. For more details see Definition - Requirements Types and Method - How to Use the Requirement Attributes.A textual example for a TPI is "The system shall classify defined objects with a true positive rate of 90%." or "The SW shall detect picture representations from the xy-database in the input picture within 30 processing steps." or "The system shall send default messages after a maximum start-up time of 200ms."

   Test Summary Report
      Refer to work products System Test Summary Report, System Integration Test Summary Report, Software Test summary Report, Software Integration Test Summary Report and SW Unit Test Summary Report

   Three-Point Estimate (3PE)
      The 3-Point-Estimate is a method for effort estimation in project management. It's an estimation of the effort range. This means the range of possible yields defined through involvement of three individual estimations: best case, worst case and best estimate. The individual estimates can be completed in different methods, e.g. through the analogy-method or the expert-estimate.

   Tier 1
      First supplier, i.e. supply directly to the client

   Tool
      Prefix of process resource, which contains a link to a Tool. For details please refer to Definition - Process Resource Naming Convention.

   Top-Down
      The Top-Down-Approach attaches at the upper level of the effort estimate. The effort will be estimated for the whole project and a division of the total effort into the individual phases of the development process or individual activities takes place.

   Type Approval
      Legislation (of countries / states) defines the products which require a confirmation (common synonyms: certification, homologation) before they can enter a market.It states that the product fulfills all applicable laws and regulations of that market. The confirmation process is called “type approval”.A type approval will either be issued by government agencies or via a “self-certification” (i.e. CE in the European Union).Responsibility and ownership: Bosch on component level (e.g. Radar). Vehicle manufacturer on vehicle level (unless the contract clearly defines a delegation to Bosch).For more information, refer to Product Compliance @ XC (Docupedia).

   Unified Modelling Language
      Unified Modelling Language

   Uniform Naming Convention
      Uniform Naming Convention

   Verfahrensanweisung
      Method description

   Vertriebs- und Entwicklungssitzung
      Sales- and Development Meeting

   Verkaufshaus/Regional-Gesellschaft
      Sales Department / Regional Company

   Verkaufsmuster
      Sales Sample

   V-Model
      The V-Model describes the development process considered only in functional aspects. It does not deal with special organizational models because the system should be used in different competences/companies/organisations. Therefore you have to allocate the activities and roles of the V-Model to the organizational units and the responsible person at the beginning of the project.

   Validation (das_prolib_glossary:Validation)
      According to B.W. Boehm: Examination of the constant functionality: Do you develop the product the customer wants? - On system level ("Are we building the right product?")

   Variant
      Alternative solutions (in MBSE framework: logical or technical system elements) for the same purpose that differ to each other in at least one qualitative or quantitative characteristic (variation point).
      
      E.g. Variant includes: color: green, Detection range: long, Bussystem: CAN
      

   Work Breakdown Structure
      The Work Breakdown Structure is a hierarchical breakdown of the project which is orientated on the work products. It defines the total volume of the project. A knot of the hierarchy (WBS-Element) will be devided into more WBS-Elements and into manageable work packages. The WBS defines and orders the whole amount of the project in management orientated and also in product orientated work products and is the basis for effort estimation and scheduling.

   WorkOn
      This is a functionality available for digital signature of a project document stored in SharePoint. This functionality is accessible through the 'Workflow' menu available for a SharePoint revision.See also Information - WorkOn Approval Handling.

   Work Package
      A Work Package is a planning element which can be allocated to a responsible (e.g. engineer) for further planning and development. For a work package the content, scale (estimation) and work results are defined.

   Workflow
      Prefix of process resource, which is binding and has to be followed/used (e.g. mandatory workflow). For details please refer to Definition - Process Resource Naming Convention.

   XC-DX
      Bosch business unit "Cross-Domain Computing Solutions - Driver Experience". Additional information about XC-DX can be found in XC-DX Wiki.

   Enabled Time-To-Market
      Enabled Time-To-Market

   interner Änderungs-Antrag
      interner Änderungs-Antrag (German), internal Change Request

   Änderungs-Anregungs-Schein (German)
      Refer to the work product ECR Record

   Acceptance Criteria
      The Acceptance Criteria is doing the right thing and the DoD is doing the thing right. That’s why it is very important to combine both concepts: doing the right thing right.For agile teams using SAFe® method several more detailed information is available in the web.

   Bugs after Release
      Note: The official term for "Bug" is "Defect"

   Bugs before Release
      Note: The official term for "Bug" is "Defect"

   Checklist (das_prolib_glossary:CHK)
      Checklist

   CM Item
      CM Items are all work products of a project/program which need to be set under configuration management.The work products which are set under configuration management are labeled with the respective information within the further attributes section (e.g. Version required: yes, Configuration Control and Location, etc.).The Document Plan provides an overview of all CM Items to be considered.

   Checklist (das_prolib_glossary:Checklist)
      Prefix of process resource, which is binding and has to be followed/used (e.g. mandatory checklist). For details please refer to Definition - Process Resource Naming Convention.

   Complex Component
      "Complex Component" is a term used by ISO26262: Complex HW-Part with several functions separately, completely specified to be tested and delivered by it's own.
      E.g. ASIC, populated PCB, etc.

   Component Composite
      The "Component Composite" is an element that structures the "architecture" in grouped sub elements. It may contain "Component Composite" and "Component" elements. Each "Component Composite" specifies its used interfaces by defining "Component Port" elements.
      The following relations shall be defined for the Component Composite:
      
      
      
      
       
      
      
      Subject
      
      
      Cardinality
      
      
      
      
      Component Composite:
      
      
      "Requirement Allocation"
      
      
      Multiple (required)
      
      
      
      
      "Element Description"
      
      
      Single (required)
      
      
      
      
      "Component Composite sub element"
      
      
      Multiple
      
      
      
      
      "Component sub element"
      
      
      Multiple
      
      
      
      

   Component Port
      The port is an association of an element to exactly one interface. A port is always a direct part of the owning "Component Composite", "Component", or "Runnable" element. Other elements must not have ports.

   Component Port Connection
      Component Port Connection

   Configuration
      The combined collection of configuration elements which describes the product at any given time, refer to term "baseline".

   Customer Requirement
      The "Customer Requirement" is a "Requirement" that is given to Bosch by the "Customer". Such a "Customer Requirement" describes a development task without anticipating a solution. They correspond to "Requirements" within the German Lastenheft. Often "Customers" mix their "Requirements" with "Constraints" or specify "Requirements" deep inside the "Solution Space".

   Design Decision Documentation (das_prolib_glossary:DDD)
      Design Decision Documentation

   Design Decision Documentation (das_prolib_glossary:DesignDecisionDocumentation)
      Design Decision Documentation (DDD) describes the design decisions for creating architectures and implementation of requirements; refer to Architecture / Design Work Product section.

   Document
      Prefix of process resource, which is binding and has to be followed (e.g. official document). For details please refer to Definition - Process Resource Naming Convention.

   E/E Architecture
      The electrical / electronic architecture describes the structure of the cars electronics and the electrical wiring. Usually this is condensed into fibex- or arxml files. From the development perspective, the E/E architecture is a "Constraint".

   Erstmusterprüfbericht
      Erstmusterprüfbericht (German), Initial Sample Inspection Report (ISIR), refer to term "ISIR"

   Element
      System or part of a system including components, hardware, software, hardware parts, and software units (source: ISO IS 26262).

   Element Description
      The description of an element must be sufficient in order to get a brief overview of the element. A minimum of three sentences is required. It must be in U.S. English as required by central directive. 

   Errata
      Plural of term "Erratum".

   Erratum
      An Erratum is a Problem, which has to be communicated, if the conditions/criteria described in SUP_PRM activity Problem notification necessary? are fulfilled.

   FTA
      Refer to term Fault Tree Analysis

   Fault Tree Analysis
      Fault Tree Analysis (FTA) is a top down, deductive fault and failure analysis in which an undesired state of a system is analyzed using Boolean logic to combine a series of lower-level events. This analysis method is mainly used in the field of safety engineering and reliability engineering to determine the probability of a safety accident or a particular system level (functional) failure.Refer to work products System Fault Tree Analysis (System FTA) and HW Fault Tree Analysis (HW FTA).

   Freigabekriterium
      German Term for Acceptance Criteria
      The acceptance criteria describes the criteria that have to fulfill the overall test result of a release so that the tested object can be released. The release criteria are defined in the test plan.

   Functional safety concept (das_prolib_glossary:FunctionalSafetyConcept)
      Specification of the functional safety requirements, with associated information, their allocation to architectural elements, and their interaction necessary to achieve the safety goals (source: ISO IS 26262).

   Functional safety requirement (das_prolib_glossary:FunctionalSafetyRequirement)
      Specification of implementation-independent safety behavior, or implementation-independent safety measure, including its safety-related attributes (e.g., information about ASIL) (according ISO 26262-1 Clause 1).

   Initial Sample Inspection Report
      Initial Sample Inspection Report

   Implementation File
      The "Implementation File" is an association of an "Implementation Module" to specific source file (for instance a \*.c file). It acts as a direct link to the source file within the sandbox.

   Implementation Module
      A set of units which cope with a defined logical purpose. A module lives within a component. It is neither self-contained nor pluggable and does only interact with other modules of that component.The "Implementation Module" is an element that contains one or more "Implementation File" elements. Usually, an "Implementation Module" represents a translation unit. For instance, when using a C compiler, an "Implementation Module" contains either zero or one \*.c file and one or more \*.h files. Additionally, all Unit elements contained within the "Implementation File" elements of this "Implementation Module" must be associated to this "Implementation Module".The following relations shall be defined for the Implementation Module:
      
      
      
      
       
      
      
      Subject
      
      
      Cardinality
      
      
      
      
      Implementation Module:
      
      
      "Requirement Allocation"
      
      
      Multiple (required)
      
      
      
      
      "Element Description"
      
      
      Single (required)
      
      
      
      
      "Implementation File"
      
      
      Multiple (required)
      
      
      
      
      "Unit"
      
      
      Multiple
      
      
      
      

   Interface (das_prolib_glossary:Interface)
      The interface is the description of the capabilities of an element’s interface. It is either required or provided by an element’s "Component Port".
       
      The following relation shall be defined for the Interface:
      
      
      
      
       
      
      
      Subject
      
      
      Cardinality
      
      
      
      
      Interface
      
      
      "Element Description"
      
      
      Single (required)
      
      
      
      

   Konfigurationsmanagement Plan
      Management Plan for Configuration Management, which gives a concrete structure and guideline for a specific project. Refer to work product Configuration Management Plan. 

   Konfiguration
      Refer to term "Configuration"

   Kunde
      Refer to role Customer

   Maturity Level
      ML A: Standard processes do not need to be applied.   Exception: Requirements Elicitation process for a Feature shall be completely finished before starting the development of this Feature.ML B: Standard processes have to be applied for the existing contents.   That means: All standard processes are applied, and all respective work products are available, but e.g. system and/or SW requirements are not necessarily completely available, and tests are not necessarily complete (e.g. no negative tests needed).ML C: All engineering artifacts are complete and according to the standard processes.ML D: Verification is done with series parameter setting (ML D is not relevant for platform projects).
       
      More (definition of Maturity Level and Performance Level) can be found in this document: Definition - Maturity Level and Performance Level.

   Measurement variables
      Measurement variables include both the reporting sizes and other sizes that are necessary for internal project management, but don't necessarily have to be reported in the KTS. 
      German term: Mess-Größen

   Mess-Größen
      Measurement variables include both the reporting sizes and other sizes that are necessary for internal project management, but don't necessarily have to be reported in the KTS.

   Module
      Modules are units in terms of function or content which can be combined to a whole
      
      
      SW: Modules are the combination of a .c file (or .cpp file or .inl file) and the related .hpp files. A module consists of classes and/or functions and arises out of the component design. A module has a defined scope of operation, a defined interface and is located in the config management system within the component. For C++ modules a module is generally made up of one class, but also several classes with strong dependency, with internal helper classes or similarity are possible. A module can exceptionally have more than one .c or .cpp file if there are good reasons to divide the functionality is separated files with strong dependency (e.g. separation of generic functionality and specific configuration or separation of generated and handwritten code)
      
      
      HW Components/Moduls: ...
      
      

   Module test
      Modul test checks the isolated module against its specified requirements. Only module internals are checked, no interaction with other modules is checked.

   Prüfumgebungsvorschrift
      Test Environment Specification; refer to work product PUV Document

   Performance Level (PL)
      The definition of Maturity Level and Performance Level can be found in this document: Definition - Maturity Level and Performance Level.

   Process Development
      The defining and describing of a process. This can include planning, architecture, design, fulfillment and validation.

   Product Commitment
      Product Commitment means the Bosch internal requirements which the Bosch product must fulfill, mainly the requirements of RBGF182. For more details, refer to Bosch SOCOS-C.

   Product Conformity
      
      
      
      
      Product Conformity means the Bosch external statutory and regulatory requirements which the Bosch product must fulfill, mainly State of the Art, State of the Science and Technology, acknowledged rules of technology and statutory regulations of target countries. Examples:
      
      
      Bosch is in charge of the Homologation/Type Approval of a specific product, e.g.
      
      
      Radio Frequency Regulation for Radar, VMPS, NRCS with WLAN
      
      
      EMC acc. to UN R10 for Truck products, Ultrasonic ECU for Customer Honda
      
      
      Health and Safety certification/registration for US authorities FDA for Radar, Ultrasonic Sensors, VMPS, Lidar
      
      
      
      
      Bosch is requested to deliver documentation to support vehicle Homologation/Type Approval (e.g. OBD /UN documentation)
      
      
      
      
      
      

   Project Planning Process
      is the description for all activities of the project manager which deviate a project plan for the departments from given project goals
      
      
      Project-dates
      
      
      Project-Resources
      
      
      Project-Cost/-Budget
      
      
      Project-Organisation (includes Teamstructure and integration of the project in the organisation)
      
      

   Project Steering Process
      is the description for all activities of the project manager which navigate the workflow of the project according to the projectplan by exert influence on the project steering measurement.

   Quality Assurance
      Quality Assurance

   Quality Assurance Activities
      In general, the Quality Assurance activities to ensure work product and process quality are derived from the central Quality Strategy and their implementation is reflected in the defined processes in DAS Process Landscape e.g. in the Quality Management process.

   Requirement Engineering Tool
      Requirement Engineering Tool

   Release (das_prolib_glossary:Release)
      A Release is a combination of work products which belong together. It is at a defined date which guarantees the delivery of a particular state in the development phase. There are internal and external releases. Internal releases are used as part of a milestone or transfer to the user or costumer of the development department. External releases are delivered to customers.

   Release Evaluation
      Release Evaluation is used to check the status of a Major SW Release between the Key Milestones based on the Release Note. Refer to work product Release Evaluation Report for more details.

   Requirement Engineering
      The "Requirement Engineering" is a systematic and disciplined approach to the specification and management of "Requirements" with the following goals (see IREB Glossary):
      
      Knowing the relevant "Requirements", achieving a consensus among the stakeholders about these "Requirements", documenting them according to given standards, and managing them systematically,
      Understanding and documenting the "requirements stakeholder" desires and needs,
      Specifying and managing "Requirements" to minimize the risk of delivering a System that does not meet the "requirements stakeholder" desires and needs.
      

   Requirements Specification
      The "Requirements Specification" is a systematically represented collection of "Requirements", typically for a system or component, that satisfies given criteria.See work products System Requirements Specification (SysRS), Hardware Requirements Specification (HWRS), Software Requirements Specification (SWRS) or Stakeholder Product Requirements Specification (RE Tool).

   Runnable
      The "Runnable" describes a basic functional block within a Component. Runnables on system level are used to create timing simulations, before it is decided whether the component is realized as hardware or as software component.A runnable element has exactly one corresponding "Component element" and may have zero or more ports. Depending on the owning "Component" (software or hardware) the "Runnable" is implicitly either a "Software Runnable" or "Hardware Runnable".The following relation shall be defined for the Runnable:
      
      
      
      
       
      
      
      Subject
      
      
      Cardinality
      
      
      
      
      Runable:
      
      
      "Element Description"
      
      
      Multiple (required)
      
      
      
      
      "Requirement Allocation"
      
      
      Multiple (required)
      
      
      
      
      "Runtime consumption"
      
      
      Single (required)
      
      
      
      

   Software (das_prolib_glossary:SW)
      Software

   SW Item
      A "SW Item" is an integrated software consisting of:
      
      
      source code
      
      
      software elements like SW Units or other SW Items
      
      
      executable code
      
      
      configuration files
      
      
      Documentation, which:
      
      
      describes and identifies source code
      
      
      describes and identifies software elements
      
      
      describes and identifies configuration files
      
      
      describes and identifies executable code
      
      
      describes software life-cycle status
      
      
      describes archive and release criteria
      
      
      describes compilation of SW Units
      
      
      describes building of SW Item
      
      
      
      

   SW Unit
      Refer to work product SW Unit
      A SW unit is a coding artifact e.g. one single C function or one single C++ class and can be subjected to standalone testing. Hint: SW unit verification starts with public functions and methods, but it tests e.g. class invariants and other testable properties as well.
      The SW Unit
      
      follows established coding standards (as appropriate to the language and application):
      
      
      commented
      structured or optimized
      meaningful naming conventions
      parameter information identified
      error codes defined
      error messages descriptive and meaningful
      formatting - indented, levels
      
      
      follows data definition standards (as appropriate to the language and application):
      
      
      variables defined
      data types defined
      classes and inheritance structures defined
      objects defined
      
      
      Entity relationships defined
      Database layouts are defined
      File structures and blocking are defined
      Data structures are defined
      Algorithms are defined
      Functional interfaces defined
      

   Safety mechanism
      Technical solution implemented by E/E functions or elements, or by other technologies, to detect faults or control failures in order to achieve or maintain a safe state (according ISO 26262-1 Clause 1).

   System of Interest
      System of InterestThe system whose life cycle is under consideration  [Incose Handbook, 4th edition].The System of interest (SOI) describes the relevant part of a higher integration level that is required to describe the intended user functions and system behavior of the system under development (SuD). A SoI is also referred to as the context of a SuD.

   Software Requirement
      A Software Requirement is a Requirement for Software Elements that describes the functions, performance, design constraints, and attributes of the software and its external interfaces (see ISO/IEC/IEEE29148 - Systems and software engineering — Life cycle processes — Requirements engineering).

   Stakeholder Product Requirements Specification (RE Tool)
      Refer to work product Stakeholder Product Requirements Specification (RE Tool)

   Static Architecture
      The static architecture focuses on structural aspects of an architecture. This includes the presentation of architectural elements, their interfaces and dependencies. The static architecture also points out hierarchical relations among the particular "System Elements" like "Component Composites", decompositions or layers.

   System Architecture
      Refer to work product System Architecture

   System Function
      A System Function is a functional part of the System, which defines an essential topic/category/cluster of the System's functionality needed to realize one or more system use cases. All System Functions together cover all the essential functionalities of the System, such that all System Requirements can be mapped to defined System Functions. The topic/category/cluster of a System functionality contains the following aspects:Automotive functions, Data measurement, Data preprocessing, Data interpretation, Infrastructure, Cross-sectional tasks.Additional information 1: System-Functions are mainly needed to enable proper planning and simoultaneous engineering. System-Functions are therefore used to break down (see also Feature Implementation Plan and System Breakdown Structure) the project development scope, which is defined by the Stakeholder Product Requirements Specification (RE Tool), into smaller workpackages. Those smaller workpackages can then be assigned to System-Function-Responsibles, who are responsible to develop this part of the project scope.Additional information 2: System-Functions are then further broken down into smaller sub-workpackages, defined as "Features"(see related Glossary description).Additional information 3: Breaking down a System into System Functions and Features is done within the System Breakdown Structure which is the initial step of the System Architecture development.Additional information 4: As System-Function is a systemic term, it is only relevant and used in projects with a systemic development scope (development scope containing HW and SW). E.g. the term is not used in the project PJ-IF, as this is a project with only Software-Scope.Additional information 5: A System is ideally broken down into System Functions along the chain of effects ("Functionality“), not crossways to the chain of effects ("Components“), because a System-Function is a solution free breakdownExamples: "Traffic Sign Recognition“ and "Automatic Emergency Braking“ are System Functions.
      

   System Requirement
      A System Requirement
      
      
      is a requirement that describes the goals (the required functionality) of a System as derived from stakeholder requirements (e.g. StakeholderRS, internal (platform) requirements, legal obligatory)
      
      
      covers e.g. functional, non-functional and performance details, design constraints, signals and attributes
      
      
      Refer to work product System Requirements Specification (SysRS)

   Technical Safety Concept
      Specification of the technical safety requirements and to allocate them to system elements for implementation by the system design (according ISO 26262-1 Clause 1). Refer to Technical Safety Concept (TSC).

   Template (das_prolib_glossary:Template)
      Prefix for mandatory process artefacts which provide a standard format for a work product (document, file). For details please refer to Definition - Process Resource Naming Convention.

   Test Environment
      A Test Environment contains the combination of the used HW version, SW version and the related Test Platform including configuration for test execution. It is part of Test Execution documentation.

   Unit (das_prolib_glossary:Unit)
      Refer to term SW Unit

   Verband der Automobilindustrie
      German Association of the Automotive Industrie

   VDA Risk Classification
      The VDA Risk Classification of a project is provided by the customer in case the customer requires VDA compliance. VDA Risk Classification has an impact mostly on the way the project maturity assessment is performed e.g. for VDA Risk Classification A the Bosch QGs must be performed together with the Customer, therefore an agreement must be made with the customer how this should be done and the agreement must be recorded and baselined in the project documentation (e.g. PMP) as a project strategy. For more details regarding the VDA Risk Classification see VDA Joint Quality Management in the Supply Chain.

   Variation Binding
      The "Variation Binding" is the selection of a Variation within a design for a concrete Architecture. This step brings the "more than 100%" solution a "100% solution". In case of a "Closed Variation Point" the "Variation Binding" corresponds to the selection of one of the explicitly defined Variations alternatives. For "Open Variation Points" the "Variation Binding" corresponds to the integration of an element.

   Verification (das_prolib_glossary:Verification)
      According to B.W. Boehm: Examination if a development step is coherent, thus it is performed correctly ("Are we building the product right?").

   Verification review
      Verification (1.137) activity to ensure that the result of a development activity fulfils the project requirements, or technical requirements, or both (according ISO 26262-1 Clause 1).

   Work Product Artifact
      The "Work Product Artifact" is a specific part of a "Work Product".

   Objectified Hazard Analysis and Risk Assessment
      Objectified Hazard Analysis and Risk Assessment. Determination of failure activation rate to be complied with the classifiers. Determination of ASIL based on real driving situations (to be balanced with classic H&R)

   Architecture (das_prolib_glossary:Architecture)
      is a theoretical structure with the intend to help solving a given problem. The solution is modelled in a way, such that different views could be generated from it. It represents the structure of the functions or components and allows the identification of building blocks, their boundaries and their interfaces.

   Configuration Management
      Refer to process Configuration Management (SUP_CFG).

   Change Management
      Change Management refers to processes Change Request Management (SUP_CHM), Part Change/Termination Analysis Series (PCN/PTN) (SUP_PCN) and Engineering Change Management Series (SUP_ECM).

   Customer (das_prolib_glossary:Customer)
      A "Customer" is the one who motivates our system development. Typical "Customers" are:
      
      Original Equipment Manufacturers (OEM) for Bosch customer projects
      Bosch Product Management (PRM) for Bosch platform projects.
      
      Refer to role Customer.

   Gefahren & Risiken
      Hazards and Risks Analysis

   Konfigurationsmanagement
      Refer to term "CM"

   Problem Space
      The "Problem Space" represents the requested "System Functions". It covers all the "requirements stakeholders" expectations regarding a product functionality arising from their use cases. Therefore it includes the set of all "System Requirements" formulated in a dedicated, problem oriented language. Comparing to the classic V-model it reflects the upper left side.
      

   Product Compliance
      Product Compliance means fulfillment of Product Commitment and Product Conformity, for more details refer to the respective Glossary entries.
      

   Product Requirement
      The "Product Requirements" are "Requirements" that specify the product that is delivered to the "Customer". The Product Requirements are derived from the "Stakeholder Requirements" and correspond to "Requirements" within the German Pflichtenheft. The sum of all "Product Requirements" together build the "Bosch Product Requirements Specification".

   Project (das_prolib_glossary:Project)
      A project is a temporary endeavor undertaken to create a unique product, service, or result, i.e. it has a beginning and an end and contains sufficient uncertainty (risk) associated with the project outcome to require its management. This applies to all kinds of project life cycles (e.g. plan-driven, hybrid, agile).

   Project Manager
      Project Manager (PjM) is a role (taken by one or more persons based on the project size and complexity) which has the overall responsibility for a project, and this role is represented in a project by one of the following project roles based on the project PPIC/APIC and the project setup:
      
      TPjM for classic project setup or CPO+CAgM for agile project setup, valid for projects with any PPIC or APIC A/B. Usually the person(s) taking these roles are from the engineering organization.
      CPjM for any project setup, valid for projects with APIC C/D/E. Usually the person(s) taking this role are from the sales organization.
      
      Regardless of the role which represents the Project Manager (PjM) in a project, the detailed tasks in the project management process are split and in responsibility of the respective project management role which has the relevant skills to perform the tasks e.g. TPjM is responsible for all technical topics (e.g. TCD, etc...), CPjM is responsible for all commercial topics (e.g. EBIT bridge and measures, aftermarket, logistics, etc...).
       
      See Information - Project Manager (PjM).

   Project Phase
      A project is divided in different project phases which are margined by milestones (e.g. releases).

   Requirement Allocation
      The "Requirement Allocation" is the formal assignment of a single "Requirement" to a single architectural element. This ensures the traceability between requirements management and architecture.

   Safety Concept
      The safety concept consists of the functional safety concept and the technical safety concept. The Functional Safety concept is the specification of the functional safety requirements, with associated information, their assignment to architectural elements, and their interaction necessary to achieve the safety goals, (according to ISO26262). The Technical Safety Concept is the specification of the technical safety requirements to implement and to allocate them to the system design (according ISO 26262-1 Clause 1). N102 FS001 RB-CoC Functional Safety - Safety Glossary offer consistent definitions of the terms relating to product safety, and the use of the terms varies in different contexts.

   Technical Safety Requirement
      Requirement derived for implementation of associated functional safety requirements (according ISO 26262-1 Clause 1).

   Variation
      The "Variation" is an explicit definition of an available alternative within an "Open Variation Point" or a "Closed Variation Point". A "Variation" must not be associated to more than one "Variation Point".

   Variation Point
      The "Variation Point" identifies a diversification of alternatives within the solution. At this point multiple alternatives (Variations) can be chosen (see Figure below). For instance, within an Architecture there might be the option to choose between two Components that perform the same task but using a different approach.
      
      The "Variation" Point is always categorized into two different sub types: Open Variation Point and Closed Variation Point (see Figure below).
      The usage of "Variation Points" result in a “more than 100%” solution that covers multiple alternatives in one model. Typically, within a customer project the "Variations" of the "Variation Points" of the “more than 100%solution” are explicitly selected by eliminating the unused "Variations" from the solution via "Variation Binding".
      

   Work Product
      The "Work Product" is a bundle of "Work Product Artifacts". It is an essential output of a process.

   Änderungsmanagement
      Refer to term "Change Management"

   Component (das_prolib_glossary:Component)
      
      
      
      
      A "component" is a structuring element of a system within the software/hardware architecture structure break down. It encapsulates a defined functionality that contributes to the realization of the system functionality. Essential functionality of a component is that it is decoupled from other components via clearly defined interfaces. A component is designed for reusability. In general, a component consists of one or more unit(s) or components. A component is a replaceable element, which can be replaced at design time or at run time by another component with the same functionality and interfaces.
      
      The following relations shall be defined for the Component:
      
      
      
      
       
      
      
      Subject
      
      
      Cardinality
      
      
      
      
      Component:
       
      
      
      "Requirement Allocation"
      
      
      Multiple (required)
      
      
      
      
      "Element Description"
      
      
      Single (required)
      
      
      
      
      "Solution Space Description"
      
      
      Single (required)
      
      
      
      
      "Design Decision Documentation"
      
      
      Single (required)
      
      
      
      
      "Runnable"
      
      
      Multiple
      
      
      
      
      "Resource Consumption"
      
      
      Single
      
      
      
      
       
       
      
      
      
      

   Hazard Analysis and Risk Assessment
       is a method to be applied in order to identify and categorize hazardous events of products and to specify safety goals and ASILs related to the prevention or mitigation of these hazards in order to avoid unreasonable risk (according ISO 26262-1 Clause 1).

   Software Element
      A "Software Element" is an element that is realized in software. It is either a software component, a software runnable, a software process, an implementation composite, an implementation module, an implementation file, or a unit.

   Requirement (das_prolib_glossary:Requirement)
      A requirement is a condition or capability that must be met or possessed by a system, system component, product or service to satisfy an agreement, standard, specification, or other formally imposed documents (see IEEE 24765-2017).Note: in practical terms, a requirement describes the required (agreed) behavior or characteristics of a system or system component (e.g. HW, SW).

..
   This file 'das_prolib_glossary.rst' has been generated automatically by the makeglossaries extension and should therefore not be altered manually.
