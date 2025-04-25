---
header-includes: |
    \usepackage[Format=A4portrait]{bosch}
    \pagestyle{boschrep}
    \RBdepartmentA{XC-AD/ESW4}
    \RBauthorA{Ingo Jauch}
    \RBtitleA{Tool Development Plan for GoogleTest Baremetal}
---

<!-- pagebreak for pandoc pdf generation -->

\pagebreak
## Purpose
The aim of the tool development process and associated tool development plan (TDP) is to provide a tool life cycle to ensure the
required confidence in tools to not introduce or fail to detect any safety or release relevant fault into the product when using
the tools. This process contributes that the state of the art for the product is achieved. It implements the requirements for tools from:

| Document | Title  |
| ---- | ---------------- |
| [ISO 26262-8](https://rb-normen.bosch.com/NormMaster/DirectLink.do?ACTION=VIEW_STANDARD&doknr=ISO+26262-8)                                                                                                                                                                                                           | Part 8: Supporting processes                                                                      |
| [CDQ0214](https://rb-wam.bosch.com/socos-c/SOCOS/finder.cgi?CD-00214-100_XXX_X_EN)                                                                                                                                                                                                                                   | Technical Safety Requirements                                                                     |
| [CDQ0302](https://rb-wam.bosch.com/socos-c/SOCOS/finder.cgi?CD-00302-100_XXX_X_EN)                                                                                                                                                                                                                                   | Quality Requirements for Development of Software and Software determined Systems                  |
| [CC-DD1001-1](http://abt-prolib.de.bosch.com:8080/pkit/go/process/element.do?elementType=Subprocess&elementName=CC-Procedures-English%7C10+CC-internal+measuring+management%7CCC-DD1001-1+Control+of+Inspection%2C+measuring+and+testing+equipment+%2F+internal+laboratory&projectName=proCCess+library%7CQM-System) | Process: CC-DD1001-1 Control of Inspection, measuring and testing equipment / internal laboratory |

and As well this process ensures an efficient and timely tool development.

## Scope
This process regulates the life cycle for tools in XC-DA and XC-AD. It includes the creation, modification and configuration of
tools and the use cases of tools. These activities are considered within the TDP as tool development. Tool development in XC-DA
and XC-AD takes place only in the frame of projects, mandated by projects or in responsible line organizations. In all cases
these development guidelines shall be used.
If tool development takes place in projects according to [CC-DD0301-2](http://abt-prolib.de.bosch.com:8080/pkit/go/process/element.do?elementType=Subprocess&elementName=CC-Procedures-English%7C03+QM+during+CC+development%7CCC-DD0301-2+Project+Management&projectName=proCCess+library%7CQM-System)
which are explicitly dedicated to the development of the tool (tool is delivery item) additional requirements for the development
process might result from project management. The documentation of the process steps in the TPD is recommended in such cases.

The usage of a out of context developed and qualified tool as it is, is not in the scope of this process (e.g. XC-DA and XC-AD
external tool, tool and use case from different project, …). Nevertheless, the TDP can be used also in such cases to manage the
tool life cycle and to confirm the validity of the use cases and Validity of predetermined tool confidence level or qualification
([ISO 26262-8 11.4.2](https://rb-normen.bosch.com/NormMaster/DirectLink.do?ACTION=VIEW_STANDARD&doknr=ISO+26262-8)).

*Note: It is always in the responsibility of the tool user to confirm that the content of the TDP complies with the intended usage
of the tool.*

*Note: The [ISO 26262-8](https://rb-normen.bosch.com/NormMaster/DirectLink.do?ACTION=VIEW_STANDARD&doknr=ISO+26262-8)
only requires measures if there is a risk that functional safety relevant faults might be introduced into the
product. Nevertheless with respect to the DROP (delivery release of a product) there are additional product properties which have
to be accounted for (e.g. SOTIF, security, law compliance, data protection, …) that might not effect functional safety. It is of
big interest that tools supporting these properties are also trustworthy. Therefore the scope of this regulation is beyond
[ISO 26262-8](https://rb-normen.bosch.com/NormMaster/DirectLink.do?ACTION=VIEW_STANDARD&doknr=ISO+26262-8)
and also includes all release relevant product aspects.*


## Definition of Terms

**Tool**: A tool consists of software, if needed additional hardware and the configuration of both. It supports the product creation
process in all relevant phases. It helps to develop, transform, test, analyze, produce, or modify the product, its configuration
or its documentation. A tool is not part of the product.

![Tool definition](./img/tdp_tool.png)

**Tool project**: Activity within a project or created by the line organization to develop a tool.

**Project**: In the scope of this regulation projects are activities according [CC-DD0301-2](http://abt-prolib.de.bosch.com:8080/pkit/go/process/element.do?elementType=Subprocess&elementName=CC-Procedures-English%7C03+QM+during+CC+development%7CCC-DD0301-2+Project+Management&projectName=proCCess+library%7CQM-System)
that might include tool projects and use tools (e.g. platform project, customer project, …)

**Product**: In the scope of this regulation is the final product, which should be launched on the market.

**Use case**: A use case describes the user’s interaction with a tool or a subset of the tool’s functionality and the purpose of using
the tool. It can include requirements for the tool’s configuration and the environment in which the software tool is executed.

![Use case definition](./img/TDP_UseCase.png)

| **Abbreviation**  | **Description**   |
| ----              | ----------------  |
| ASIL                       | Automotive Safety Integrity Level, Risk-based classification scheme (QM, ASIL-A...-D) in automotive industry to determine necessary safety requirements and measures to reduce risks in safety relevant environments. |
| BSD                        | Berkeley Software Distribution                                                                                                                                                                                        |
| SUT                        | Software under test. Here: A SUT can be a software unit or a set of integrated software units. The SUT is the object, which shall be tested during a software test.                                                     |
| GoogleTest Baremetal       | GoogleTest Baremetal. Bosch specific adaptation from GoogleTest and GoogleMock. Equivalent to "googletest_baremetal".                                                                                                |
| GoogleTest and GoogleMock | Original GoogleTest and GoogleMock framework.                                                                                                                                                                      |
| ISO                        | International Standardization Organization. International standard-setting body, which is responsible for various international standards, such as for ISO 26262.                                                     |
| MF                         | Malfunction                                                                                                                                                                                                           |
| MSVC                       | Microsoft Visual C++ Compiler                                                                                                                                                                                         |
| TCL                        | Tool Confidence Level, classification acc. to ISO 26262-8:2018, clause 11.4.5.5                                                                                                                                       |
| TD                         | Tool Error Detection, classification acc. to ISO 26262-8:2018, clause 11.4.5.2 b)                                                                                                                                     |
| TER                        | Tool Evaluation Report                                                                                                                                                                                                |
| TI                         | Tool Impact, classification acc. to ISO 26262-8:2018, clause 11.4.5.2 a)                                                                                                                                              |
| Bitbucket                  | Open git based repository                                                                                                                                                                                             |
| UC                         | Use Case                                                                                                                                                                                                              |


## Tool information

| Variable   | Value            |
| ----       | ---------------- |
| Tool name                | GoogleTest Baremetal                                                                                                                                                                                                                    |
| Tool description (short) | GoogleTest Baremetal is a C++ test framework based on GoogleTest for testing on baremetal targets                                                                                                                                                             |
| Tool release basis       | GoogleTest Baremetal is based on the original commit (GoogleTest and GoogleMock in github), which can be uniquely identified by the git hash [e2239ee](https://github.com/google/googletest/commit/e2239ee6043f73722e7aa812a459f54a28552929) from 12.06.2021 |
| Source, Link             | https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal/browse                                                                                                                                                                      |
| Tool responsible         | XC-AD/ESW                                                                                                                                                                                                                                                     |
| Tool Maturity Level      | ASIL-D, (max. ASIL level, for which GoogleTest Baremetal shall be used at Bosch)                                                                                                                                                                              |
| License                  | BSD,  Bosch                                                                                                                                                                                                                                                   |

### Tool project organization
In every tool development project, the roles defined shall be mentioned explicitly.

The roles shall be provided in tabular form or with a link to an organization chart: [Tool project organization chart](<URL>).

| Domain | Tool roles | Designation      | Tasks, responsibilities |
| ----   | ----       | ---------------- | ----------------        |
| Tool project                               | Tool responsible                                      | Ingo Jauch (XC-AD/ESW4)                                                                                                                                  | Ref. process landscape role description: [Tool responsible](http://abt-prolib.de.bosch.com:8080/pkit/go/process/element.do?elementType=Role&elementName=Generic+Roles%7CTool+Responsible&projectName=proCCess+library%7CDAS)                     |
|                                            | Tool owner                                            | XC-AD/ESW4                                                                                                                                               | Ref. process landscape role description: [Tool owner](http://abt-prolib.de.bosch.com:8080/pkit/go/process/element.do?elementType=Role&elementName=Generic+Roles%7CTool+Owner&projectName=proCCess+library%7CDAS)                                 |
|                                            | Sponsor                                               | Frank Berrsche (XC-AD/ESW)                                                                                                                                | Ref. process landscape role description: [Sponsor](http://abt-prolib.de.bosch.com:8080/pkit/go/process/element.do?elementType=Role&elementName=Organizational+Roles%7CSponsor&projectName=proCCess+library%7CDAS)                                |
| Central                                    | Process responsible                                   | Ref. process landscape [role designation](https://inside-ilm.bosch.com/irj/go/nui/sid/download/blatestvalidversion/70c1824f-1ea2-3110-6a80-a53c75c9a665) | Ref. process landscape role description: [Process responsible](http://abt-prolib.de.bosch.com:8080/pkit/go/process/element.do?elementType=Role&elementName=Organizational+Roles%7CPR%3A+Process+Responsible&projectName=proCCess+library%7CDAS)  |
|                                            | Process expert                                        | Ref. process landscape [role designation](https://inside-ilm.bosch.com/irj/go/nui/sid/download/blatestvalidversion/70c1824f-1ea2-3110-6a80-a53c75c9a665) | Ref. process landscape role description: [Process expert](http://abt-prolib.de.bosch.com:8080/pkit/go/process/element.do?elementType=Role&elementName=Organizational+Roles%7CPE%3A+Process+Expert&projectName=proCCess+library%7CDAS)            |
|                                            | Tool CCB                                              | Tool CCB members                                                                                                                                         | Ref. process landscape role description: [Tool CCB](http://abt-prolib.de.bosch.com:8080/pkit/go/process/element.do?elementType=Role&elementName=Organizational+Roles%7CTool+CCB%3A+Tool+Change+Control+Board&projectName=proCCess+library%7CDAS) |

### Cost and benefit analysis
All effort is tracked in JIRA tickets of this project, the benefit analysis is is implicit in SAFe/Scrum done by the Product Owner. 


### Tool documentation
The GoogleTest Baremetal is based on the GoogleTest and GoogleMock framework. GoogleTest and GoogleMock has been developed by Google for the C and C++ programming languages.
It can be compiled for a variety of different platforms, allows software testing and mocking of C++ source code with minimal (or even without) source modification.

GoogleTest Baremetal has been customized by Bosch to support testing on bare-metal targets via some predefined flags. These modifications can affect features and API functions from the original GoogleTest and GoogleMock framework, but they do not add additional functions (see modification_review [readme.md](./modification_review/readme.md)).


### Environment and planning of usage

Robert Bosch XC-AD plans to use the GoogleTest Baremetal as a C++ test framework in safety-critical embedded software development projects with up to ASIL-D acc. to ISO 26262:2018. for:
-   software unit tests
-   software integration tests
-   software qualification tests (system tests on software level)

Before executing tests a user has to compile the GoogleTest Baremetal source code (or use the pre-compiled libraries), as these are specific for each compiler and operating system environment.

The results of test execution with the GoogleTest Baremetal can either be output into log-files or can be output on standard out.
Via DEFINES a user can enable BAREMETAL capabilities and either run on (real) embedded hardware or via a simulation framework (e.g. Trace32 Instruction Set Simulator). 
Thus, no real target system in hardware is necessary to perform test runs, but the software test can be performed directly within the individual user's development environment.

![Picture not found.](./img/img1.png)  
*Figure: Schematic test setup with GoogleTest Baremetal*

Although the target compilers and the simulation framework are used within the GoogleTest Baremetal Qualification, they are not in scope during this tool qualification process because they are already qualified. Thus, these items are assumed to be safe elements in this tool chain.

Also excluded, but necessary supply elements during tool qualification process, are following elements:

-   example test code,

-   tests and test cases, which are used as qualification- or reference tests and define the test sequences,

-   test output in log files

The user writes one or more tests for the software to be tested under consideration of the GoogleTest Baremetal API. 
Both, SUT and tests respective test cases, are then compiled and linked by one of the target compilers. 
This linked test code can then be executed and evaluated by the user.

Typically, a test consists of calls of the respective interfaces and functions of the SUT, input parameter and conditions for the interfaces of the SUT, some GoogleTest and GoogleMock API-calls and the expected results for those calls. 
The sequence and the combination of the different API and function calls of the SUT defines the respective test.

### Open Source Software (OSS) relevance
GoogleTest Baremetal is base upon the GoogleTest library which is released under the BSD 3-clause license.

### Data protection relevance
No. GoogleTest Baremetal does not save any form of data.

### Security relevance
Tool security is relevant to ensure confidence not to bring a release relevant failure into the product?
No, the cybersecurity related relevance is only applicable to the corresponding GoogleTest Baremetal subcommands. 
The scope of these tools are to be locally run without requiring _INTERNET_ or _DATABASE_ access for example.

# Tool Classification

According to ISO 26262-8:2018, clause 11, the classification depends on the detection of possible tool errors. 
According to this standard, a tool analysis of the respective software tool with regard to Tool Impact (TI), Tool Error Detection (TD) and Tool Confidence Level (TCL) based on the individual use cases of the tool is carried out.

A separate tool qualification must be performed as soon as a TCL 2 or TCL 3 is detected for a use case. 
In dependency of the results of the tool analysis appropriate measures shall be implemented, to validate the tool and to minimize potential risks as identified during tool analysis.

For each individual use case (UC_xx), the potential malfunctions (UC_xx_MFy) are described in detail. 
These potential malfunctions describe individual scenarios that could lead to a faulty behavior of the tool or to faulty test results that are generated with the help of the tool.
The use cases and their respective potential malfunctions are then analyzed with regard to the respective Tool Impact (TI) and the Tool error Detection (TD). 
Both factors are to be determined on the basis of detailed classification according to ISO 26262-8:2018 clauses 11.4.5.2 and 11.4.5.3:

## Tool Impact (TI)

|    |            |
| -- | ---------- |
|         | **Tool Impact (TI)** describes the **possibility that a malfunction** of a particular software tool **can introduce** errors **or fail to detect errors** in a safety-related item or element being developed with that SW tool |
| **TI1** | When there is an argument that there is no such possibility, that a malfunction can introduce errors or fail to detect errors                                                                                                   |
| **TI2** | In all other cases, or in case of doubts or no clear TI determination is possible (default)                                                                                                                                     |

  
## Tool error Detection (TD)

|    |            |
| -- | ---------- |
|         | **Tool error Detection (TD)** describes the **confidence in measures that prevent** the software tool **from malfunctioning** and producing corresponding erroneous output, **or in measures that detect** that the software tool **has malfunctioned** and has produced corresponding erroneous output |
| **TD1** | High degree of confidence, that a malfunction and its corresponding erroneous output will be prevented or detected                                                                                                                                                                                      |
| **TD2** | Medium degree of confidence, that a malfunction and its corresponding erroneous output will be prevented or detected                                                                                                                                                                                    |
| **TD3** | In all other cases, or in case of doubts or no clear TD determination is possible (default)                                                                                                                                                                                                             |

## Tool Confidence Level (TCL)

According to ISO 26262-8:2018, clause 11.4.5.5, table 3,, the respective Tool Confidence
Level (TCL) is determined with the above-evaluated TI and TD based on the following table.

![Determination of the Tool Confidence Level](./img/tool_classification.png)

# Detailed classification (Use Cases)

## UC_01 - Installation GoogleTest Baremetal

| Use Case ID | Use Case description                      |
| ----------- | ----------------------------------------- |
| UC_01       | Installation GoogleTest Baremetal         |

### Detailed description and information

The [GoogleTest Baremetal](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal/browse) (source code) is provided in Bosch's Social Coding repository. 
As any other C++ framework/library the source code (headers) has to be integrated into a software project that is using it. 
GoogleTest Baremetal then needs to be compiled with the software projects compilers and settings.
The respective valid GoogleTest Baremetal version can be identified and retrieved by an unique git hash or tag.

### Input Data

- The correct git hash / git tag for identifying and to retrieve the correct GoogleTest Baremetal version.
- The GoogleTest Baremetal Safety Manual specifying the necessary settings and limitations.

### Expected Output Data

The GoogleTest Baremetal source code compiles successfully in the project environment.

### Evaluation of Use Case
### Potential malfunctions and measures

| **ID**        | **Description of potential malfunction** | **Safeguards and avoidance measures** |
| ----          | --------                                 | --------                              |
| **UC_01_MF1** | User takes an invalid repository/version of GoogleTest Baremetal. The included GoogleTest and GoogleMock version is either invalid, outdated or not qualified. | None by tool. <br>The tool integrator of a project is responsible to integrate the correct version. Only a validated version of GoogleTest Baremetal shall be used.|
| **UC_01_MF2** | Misuse-case: User does no use the correct configuration when compiling the environment.                                                         | None by tool. <br>Instructions are added in the Safety Manual, only certain configurations are qualified. Any reconfiguration results in the loss of the ASIL qualification.                                                                                                                          |


### Determination of Tool Impact (TI)

| **ID of Potential malfunction** | **Argument**             | **Determined Tool Impact** |
| --------                        | ------------------------ | --------                   |
| **UC_01_MF1**                   | An integration of GoogleTest Baremetal does not have impact on safety related SW development.                         | **TI1**                    |
| **UC_01_MF2**                   | Misuse case: If the wrong version is deliberately used or reconfigured, an unqualified software tool will be used later on. | **TI2**                    |


### Determination of Tool error Detection (TD)
 
| **ID of Potential malfunction** | **Argument**             | **Determined Error Detection** |
| --------                        | ------------------------ | --------                       |
| **UC_01_MF1**                   | High degree of confidence: Can be assured by process description and by restricted access to other than to GoogleTest Baremetal source. This has to be checked within audits or safety assessments. <br> Check by comparing the hash of the official tool version (from official sources) with the hash of the current tool version. | **TD1**                        |
| **UC_01_MF2**                   | High degree of confidence: Check by comparing the hash of the official tool version (from official sources) with the hash of the current tool version. The configuration can be easily compared to the qualified reverence.                                                                                                                                                                                        | **TD1**                        |


### Determination of Tool Confidence Level (TCL)

| **ID of Potential malfunction** | **Degree of Confidence** | **Measures for TCL**     |
| --------                        | --------                 | ------------------------ |
| **UC_01_MF1**                   | **TCL1**                 | No further measures required. Recommended addition to the Safety Manual: The git hash/tag of the GoogleTest Baremetal source has to be checked by the project.                                          |
| **UC_01_MF2**                   | **TCL1**                 | No further measures required. <br> Recommended addition to the Safety Manual: <br> Any usage of nonqualified defines and compiler combinations of GoogleTest Baremetal leads to loss of tool qualification. |


### Summary for UC_01

| **Tool confidence level related to UC\_01** | **TCL1** |
| --------                                    | --       |
| No further qualification measures needed for this use case. <br> Recommended addition to the Safety Manual: <br> - The git hash/tag of the GoogleTest Baremetal source has checked by the project. <br>- Any usage of nonqualified defines and compiler combinations of GoogleTest Baremetal leads to loss of tool qualification. |          |

<!-- 
.
.
-->

## UC_02 - Implementation and building of tests

| Use Case ID | Use Case description    |
| ----------- | ----------------------- |
| UC_02       | Implementation and building of tests |

### Detailed description and information

The user writes one or more tests for the software to be tested (SUT), using the API of GoogleTest Baremetal.
Then the tests and SUT are compiled and linked together with GoogleTest Baremetal.

### Input Data

- Qualified GoogleTest Baremetal API (see Safety Manual)
- Compiled GoogleTest Baremetal sources/library
  
Hint: The tests itself have to be implemented in compliance with ISO26262-6 but are not in scope of this document.

### Expected output Data

Specified and implemented tests / test cases.
After compiling and linking the testcode and SUT without errors, an executable (e.g. .elf, .exe, etc.) is generated.


### Evaluation of Use Case
### Potential malfunctions and measures

| ID   | Description of potential malfunction | Safeguards and avoidance measures |
| ---- | --------                             | --------                          |
| **UC_02_MF1** | Implementation of tests or test cases is incorrect due to specification errors. Tests or test cases make no sense, are not complete or may not be compilable due to this. | None by tool. <br>The functional correctness of tests has to be ensured by process (reviews, etc.).|
| **UC_02_MF2** | Implementation of tests or test cases is incorrect due to an incorrect use of test-functions or due to coding errors. Test cases may not be compilable due to this.                                                                       | None by tool. <br>Compiling and linking provides at least a check of the correctness of the particular implementation according to the required coding standards. If a compilation or linking is not possible, the user immediately receives an appropriate response from the system.                                                                                                                       |
| **UC_02_MF3** | User implements not supported features of provided GoogleTest Baremetal.                                                                                                                                  | None by tool. <br>The Safety Manual contains a list with the supported API of GoogleTest Baremetal.                                                                                                                                  |


### Determination of Tool Impact (TI)

| **ID of Potential malfunction** | **Argument**             | **Determined Tool Impact** |
| --------                        | ------------------------ | --------                   |
| **UC_02_MF1 <br> UC_02_MF2**    | In general, test cases typically can not have a direct impact on the software for a real system. In this case the basic test cases are incorrect due to errors, as introduced by a user/tester, but not by the tool. Test cases that are not compilable or linkable have no impact safety-related software tests, except that associated tests can not be performed. No impact on safety related output due to this. | **TI1**                    |
| **UC_01_MF3**                   | Additional features, which are not supported by given GoogleTest Baremetal could be faulty.                                                                                                                                                                                                                                                                  | **TI2**                    |


### Determination of Tool error Detection (TD)
 
| **ID of Potential malfunction** | **Argument**             | **Determined Error Detection** |
| --------                        | ------------------------ | --------                       |
| **UC_02_MF1**                   | High degree of confidence: Specification- and coding errors can be easily detected by reviewing the test specifications and test cases. Compiling and linking is controlled and monitored by predefined compiler.                                                                                        | **TD1**                        |
| **UC_02_MF2**                   | High degree of confidence: Compiling and linking is controlled and monitored by user, which needs to review test cases after implementation. Furthermore: Ignoring not compilable test cases is misuse case. Out of scope of tool qualification.                                                         | **TD1**                        |
| **UC_02_MF3**                   | High degree of confidence: All supported features are clearly described in the Safety Manual that is mandatory to read before usage of this tool. Additionally incorrect used functions can be detected in the code review that has to be performed according to Bosch processes.                                                                                                                                                        | **TD1**                        |


### Determination of Tool Confidence Level (TCL)

| **ID of Potential malfunction** | **Degree of Confidence** | **Measures for TCL**     |
| --------                        | --------                 | ------------------------ |
| **UC_02_MF1**                   | **TCL1**                 | No further measures required. Recommended addition to the Safety Manual: Code reviews of tests and test cases are recommended to be performed, at least once per new or per changed test and test case.                                                                                                                                                                                                                                         |
| **UC_02_MF2**                   | **TCL1**                 | No further measures required. <br> Recommended addition to the Safety Manual: <br> Only compiler / linker options contained in the GoogleTest Baremetal Qualification scripts are qualified. A change (expect ASIL qualified compilers with equal settings) or reconfiguration is not allowed, except adding files to be compiled and tested. A misuse would automatically lead to a loss of tool qualification. |
| **UC_02_MF3**                   | **TCL1**                 | No further measures required. Recommended addition to the Safety Manual: <br>- List of allowed API features of GoogleTest Baremetal is available in the Safety Manual. <br>- Code reviews of tests and test cases are recommended to be performed, at least once per new or per changed test and test case.                                                                                                                                                                                                                                                                                 |

### Summary for UC_02

| **Tool confidence level related to UC_02**                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                  | **TCL1** |
| --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | -------- |
| No further qualification measures needed for this use case. <br> Recommended addition to the Safety Manual: <br> - Code reviews of tests and test cases are recommended to be performed, at least once per new or per changed test and test case. <br> - Qualified compiler / linker combinations are available in the qualification results. <br>A change (expect ASIL qualified compilers with equal settings) or reconfiguration is not allowed, except adding files to be compiled and tested. A misuse would automatically lead to a loss of tool qualification. <br> - List of allowed API features of GoogleTest Baremetal is available in the Safety Manual.                                                         |          |



## UC_03 - Test case execution

| Use Case ID | Use Case description                           |
| ----------- | -----------------------------------------------|
| UC_03       | Test case execution                            |


### Detailed description and information

The test executable (e.g. .exe, .elf) which was produced in UC_02 will be executed in the appropriate environment to obtain the test results. 
The test result can be produced in various formats (e.g. file format or stdout).
The test result contains either ‘PASSED’ or ‘FAILED’ for each test case as well as a summary. 

### Input Data

- Test executable (e.g. .exe, .elf)
- Environment to run the test executable (e.g. Trace32 Simulator, QEMU)



### Expected output Data

- Test Result (via stdout or file)


### Evaluation of Use Case
### Potential malfunctions and measures
Note: These malfunctions don’t cover specification- or coding errors as introduced by user within tests or test cases, since these are already covered in UC_02. These potential malfunctions deal with: 

| **ID of Potential malfunction** | Description of potential malfunction | Safeguards and avoidance measures |
| --------                        | --------                 | ------------------------ |
| **UC_03_MF1** | Bugs in GoogleTest Baremetal implementation can lead to incorrect or incomplete test results. The user trusts in correct results when using GoogleTest Baremetal. A possibly erroneous behavior of the tool can not be detected during the test execution. Potential errors in the safety-relevant functions to be tested can thus be undetected or incorrect behavior could be interpreted as correct. | None by tool. <br>But with the help of additional effort (e.g. reviews of test results) and by testing with other test environments or in  subsequent test levels, such undetected errors in safety relevant software may also be detectable. Completely implausible test results could already be detected by the tester. |
| **UC_03_MF2** | No result is generated.                                                                                                                                                                                                                                                                                                                                                                                                                                   | None by tool.        |


### Determination of Tool Impact (TI)

| **ID of Potential malfunction** | **Argument**             | **Determined Tool Impact** |
| --------                        | ------------------------ | --------                   |
| **UC_03_MF1**                   | Faulty test execution due to internal bugs might lead to undetected faults in safety related SW.                                                                  | **TI2**                    |
| **UC_03_MF2**                   | If no result is available, the whole test needs to be repeated. | **TI1**                    |


### Determination of Tool error Detection (TD)
 
| **ID of Potential malfunction** | **Argument**             | **Determined Error Detection** |
| --------                        | ------------------------ | --------                       |
| **UC_03_MF1**                   | Medium degree of confidence: Hidden bugs in GoogleTest Baremetal can be detected by spending additional effort (i.e. reviews of test result) or by other comparison possibilities (i.e. testing with other test-tools or other -environments on the respective or subsequent test level). | **TD2**                        |
| **UC_03_MF2**                   | High degree of confidence: User can easily determine, if no test result is available. output.                                                                                                                                                                                                                                                    | **TD1**                        |


### Determination of Tool Confidence Level (TCL)

| **ID of Potential malfunction** | **Degree of Confidence** | **Measures for TCL**     |
| --------                        | --------                 | ------------------------ |
| **UC_03_MF1**                   | **TCL2**                 | Tool Qualification needs to be performed. |
| **UC_02_MF2**                   | **TCL1**                 | No further measures required.                                                                                                                                                                                                                                                                                                                                                                                                             |

### Summary for UC_03

| **Tool confidence level related to UC_02**                                                                                                                                                                                                                                                                                                                                                                                   | **TCL2** |
| ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | -------- |
| Tool qualification process needed: <br> - Verification of the correctness of all GoogleTest Baremetal test-functions (API). <br> - Verification of correct interpretation of different programming language features (C++) <br> - Verification of ISO26262-6 test methods to be usable with GoogleTest Baremetal <br> - Performing of reference test cases with an already qualified test environment.   |          |

## Summary: Tool confidence level
Over all use cases the highest TCL is base for the “tool confidence level”.

Concluded GoogleTest Baremetal TCL value is: **TCL2**. 


The tool analysis shows, that a test framework like GoogleTest Baremetal can not have a direct impact on the safety-related software being tested (SUT). 
However, GoogleTest Baremetal is used to make a qualified statement as to whether the safety-related software under test is working correctly (verification) and thus meets the respective expectations and requirements (validation).

The test framework thus provides information about the quality of the tested safety-related software. Therefore, the user must rely on the correct functioning of the GoogleTest Baremetal software unit test framework. This applies in particular against the background that this test framework is to be used for safety-relevant projects with up to ASIL D.

See chapter [Quality Assurance](#quality-assurance) for a description of qualification measures.

# Tool development process 
The development is based on the V-model software development or other A-SPICE, ISO 26262 suitable standard software development models. It shall prevent errors in the developed item and create traceability throughout the development by archiving the developments steps as artifacts. The development is comprised of:

1. Requirements
2. Implementation
3. Testing
4. Verification
5. Release

Traceability between these phases is warranted by using modern software practices and by ensuring all artifacts are stored in the corresponding monitoring systems and Version Control Systems (VCS).

This chapter describes and documents the applied development process.

## Schedule
The release cycle of GoogleTest Baremetal is not fixed. A release will be scheduled in the [Unit Tests and Code Coverage Tracker](https://rb-tracker.bosch.com/tracker/projects/UTAC/issues).

## Requirements management
GoogleTest Baremetal requirements are tracked in the [Unit Tests and Code Coverage Tracker](https://rb-tracker.bosch.com/tracker/projects/UTAC/issues)

## Change Request Management (CRM)
All issues regarding GoogleTest Baremetal are reported in the [Unit Tests and Code Coverage Tracker](https://rb-tracker.bosch.com/tracker/projects/UTAC/issues)

## Configuration management
Configuration management in tool project shall address two aspects:
1. Versioning of SW and HW artifacts shall be carried out in a tool project. Related documents of a tool project must be stored uniformly in a central tools directory.
2. The tool development shall assure or at least support that during tool operation a complete and unique set of result data, artifacts, tool ID, tool configuration, … is
documented that achieved results can be reproduced identically at any later time.


### CM in tool operation
Generated artifacts of GoogleTest Baremetal (test reports) do not contain a version number, therefor its necessary to store additional logs what show which GoogleTest Baremetal version was used.

The artifacts generated by GoogleTest Baremetal only consist of console output or log files during execution.

### Configuration management in tool development
All tool development artifacts for GoogleTest Baremetal and this TDP are under version control in the [GoogleTest Baremetal Bitbucket repository](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal_qualification/browse). This includes:

- Review and test result artifacts for each GoogleTest Baremetal release

Development, release, hot fixes, ... of the "source code" are guided by the [GitFlow](https://datasift.github.io/gitflow/IntroducingGitFlow.html).



## Quality assurance
The following table summarizes the quality measures provided during tool development and release to increase the confidence in GoogleTest Baremetal. 

| Quality assurance measure                     | Description                                                                  | When                               | 
| --------------------------------------------- | ---------------------------------------------------------------------------- | ---------------------------------- | 
| Validation of the Software Tool               | See ISO 26262-8:2018, 11.4.6 1c                                              | Every new/changed compiler configuration        |
| Qualification Results Review                  | Review and approval of Qualification Results                                 | Every GoogleTest Baremetal release |
| Code Review GoogleTest Baremetal modification | Review GoogleTest Baremetal modification                                     | Every GoogleTest Baremetal release |
| Review of open GoogleTest issues              | Check the Google tracker if new issues that affect current version are known | Every GoogleTest Baremetal release |


The qualification of GoogleTest Bosch is described in chapter [Validation of the Software Tool](#validation-of-the-software-tool).
After all this validation measures are successfully applied, within the scope of the verified and validated conditions, the software tool "GoogleTest Baremetal" can be considered as qualified for safety relevant software development up to ASIL D, considering the limitations mentioned in the Safety Manual and the Qualification Report for each configuration.


## Tool acceptance, release and archiving
A GoogleTest Baremetal version is released within BOSCH by tagging a specific version in the master branch of [GoogleTest Baremetal Repository](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal).
For GoogleTest Baremetal the tagging follows the format `release-<origin version>.gtb.<xx>.<yy>(-<z>)` e.g release-1.11.0.gtb.21.01
- \<origin version> refers to origin release of GoogleTest in GitHub
- \<xx> refers to the year of the GoogleTest Baremetal release
- \<yy> refers to minor releases of GoogleTest Baremetal
- \<z> refers to bug/hot fixes. (optional for bugfixes if they exist)

A [GoogleTest Baremetal Qualification Repository](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal_qualification) is also tagged with the following format `release-<GTB version>.gtbq.<xx>` e.g release-21.01.gtbq.01
- \<GTB version> refers to GoogleTest Baremetal version that is qualifying
- \<xx> refers to release version of GoogleTest Baremetal Qualification

As SharePoint with ILM functionality and BitBucket are compliant to RB information governance regulations no additional archiving mechanisms or activities are conducted. Archival period for the relevant documents is set to 35 years as the period of usage is currently unknown.


# Validation of the Software Tool

This chapter describes the validation of GoogleTest Baremetal according to ISO 26262-8:2018 clause 11.4.9. 

![Picture not found.](./img/img2.png)  
*Figure: Block Diagram as overview for validation process*

The following tables gives an overview of the documentation of the qualification to be compliant to ISO 26262-8:2018 clause 11.4.6.2

| ISO Clause | Documented in |
| ----       | ------------  |
| 11.4.6.2 a) | TDP (chapter [Tool acceptance, release and archiving](#tool-acceptance-release-and-archiving)) |
| 11.4.6.2 b) | TDP (chapter [Tool Classification](#tool-classification))                                                               |
| 11.4.6.2 c) | TDP (chapter [Tool Information](#tool-information))                                                                   |
| 11.4.6.2 d) | [Safety Manual](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal_package/browse/safety_manual.md) and respective Qualification Report                                                              |
| 11.4.6.2 e) | Respective Qualification Report                                                     |
| 11.4.6.2 f) | TDP (chapter [Quality Assurance](#quality-assurance))                                                       |
| 11.4.6.2 g) | [Test Results](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal_package/browse/qualification_results) and respective Qualification Report                                       |
| 11.4.6.2 h) | [Safety Manual](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal_package/browse/safety_manual.md) and respective Qualification Report                                                            

## Requirements validation

According to ISO 26262-8:2018 clause 11.4.9.2 a, the validation shall demonstrate that the software tool complies with its specified requirements. 

For GoogleTest Baremetal requirements for the validation were derived from the following documents:

| Input Document | Derived Requirement Category |
| ---            | -------                      |
| ISO26262-6:2018                                  | Requirements describing the test methods, which have to be considered in ASIL D projects (chapters 9 and 10).                                                                                                                  |
| Standard reference list (language features list) | Requirements describing the standard features of the corresponding programming language (e.g. classes, templates, macros, etc.).                                                                                        |
| GoogleTest User’s Guide                | Used for API description for GoogleTest and GoogleMock.                                                                                                                    |
| Use Case from Tool Classification (TDP)                          | Requirements for identification and verification of the SW Tool (GoogleTest Baremetal) were derived from the Use Cases. |


The following figure shows the process on how a requirement passes through within this tool qualification.

![Picture not found.](./img/img3.png)  
*Figure: Flow Diagram for requirement lifecycle*


The requirements are all collected in a [csv file](requirements_specification/requirements_gtest_validation.csv) with the columns "Requirement ID", "Description", "Status" and "Reviewer":
* Requirement ID is the unique identifier.
* Description explains the purpose of this requirement. 
* Status can be "in progress", "not applicable", ready to review" or "done".
* Reviewer is the person who has done the review.

Workflow: A requirement gets a unique Requirement ID and starts with status "in progress". 
If a requirement is not in scope, not applicable or rejected the status is set to "not applicable".
If the requirement is finished, the status is set to "ready to review".
A reviewer will perform a review according to the checklist in the [Qualification Manual](./qualification_manual.md), fill out the column "Reviewer" and set the status either to "done" or back to "in progress".

## Test specification and implementation

Test cases are derived based on the requirements defined in previous chapter.
For each requirement a minimum of one test case is created.
The test specification and test implementation are stored in [Test folder](../source/test) directly as "source code".
For the test specification Doxygen templates are used with the fields "Author", "Status", "Req" and "Reviewer":
* Author is the creator of the test specification.
* Status can be "in progress", "ready to review"  or "done".
* Req contains all requirements which are related to this test specification for traceability purposes.
* Reviewer is the person who has done the review.

Workflow: Each test starts with status "in progress". 
If the implementation is finished, the status of a test specification is set to "ready to review".
Then a reviewer will perform a review according to the checklist in the [Qualification Manual](./qualification_manual.md), fill out the field "Reviewer" and set the status either to "done" or back to "in progress".

## Build and execution of validation tests 

Following activities needs to be performed in GoogleTest Baremetal qualification environment for each different compiler configuration:

- compile GoogleTest Baremetal source code with desired compiler configuration (to obtain object files/library) 
- compile Qualification Tests and link together with GoogleTest Baremetal library (to obtain test executable)
- execute Qualification Tests in the according test environment (e.g. Host, Trace32, QEMU) (to obtain Test Result)

The exact version of the GoogleTest Baremetal is documented in the repository and logged in the test results to fulfill ISO 26262-8:2018 clause 11.4.6.2 a.

For the exact procedure see [Qualification Manual](./qualification_manual.md).


## Evaluation of validation tests results

After the test execution the test results needs to be reviewed and evaluated. 

According to ISO 26262-8:2018 clause 11.4.9.2 b and ISO 26262-8:2018 clause 11.4.6.2 h, if there are any malfunctions or constraints found during analysis of the test results, these will be mentioned in the corresponding Qualification Report and/or the GoogleTest Baremetal Safety Manual. The Qualification Report contains limitations and constrains regarding a specific compiler configuration, while the Safety Manual contains generic/global constrains. 

According to ISO 26262-8:2018 clause 11.4.9.2 c, the reaction of the software tool to anomalous operating conditions is covered by negative test cases and examined during the analysis of the test results and shall be added to the corresponding Qualification Report. Additionally all allowed configurations are mentioned in the Safety Manual.
Furthermore there are no anomalous conditions which are not caught by the compiler or linker before executing the tests.

The known issues of GoogleTest (original version in GitHub) are analyzed in [Issue_List](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal_qualification/browse/qualification_documents/gtest_issues/issue_list.csv).
If there are compiler/configuration specific issues which lead to usage limitations, they will be included into the corresponding Qualification Report.

According to ISO 26262-8:2018 clause 11.4.6.2 g, all the results of the Qualification measure will be stored in the [GoogleTest Baremetal Package](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal_package/browse/qualification_results) repository.
This includes the build log, test result and the Qualification Report. 

The strategy in the Qualification Report is to always compare the test results of a particular configuration against a "Golden Master", which is a reference test results that was validated before.
Because the number of tests and its corresponding requirements exceeds 200, in the Qualification Report only the summarized results and metrics are reported.

<!-- pagebreak for pandoc pdf generation -->

\pagebreak
# Links
Please follow the external links here:
- [ISO 26262, Road vehicles — Functional safety — Part 8: Supporting processes](https://rb-normen.bosch.com/NormMaster/DirectLink.do?ACTION=VIEW_STANDARD&doknr=ISO+26262-8)
- [N102 FS004 Guideline RB-Center of Competence “Functional Safety” (CoC-FS) Classification of Software Tools](https://rb-normen.bosch.com/NormMaster/DirectLink.do?ACTION=VIEW_STANDARD&doknr=N102+FS004)
- [N102 FS005 Guideline RB-Center of Competence “Functional Safety” (CoC-FS) Qualification of Software Tools](https://rb-normen.bosch.com/NormMaster/DirectLink.do?ACTION=VIEW_STANDARD&doknr=N102+FS005)
- [CD02900-001 Annex A: Information Security Management System – Requirements for Information Security and Privacy](https://rb-wam.bosch.com/socos-c/SOCOS/finder.cgi?CD-02900-001_XXX_X_EN)
- [CD02981-001 Retention Periods for Business Records](https://rb-wam.bosch.com/socos-c/SOCOS/finder.cgi?CD-02981-001_XXX_X_EN)
- [CDQ0214 Technical Safety Requirements](https://rb-wam.bosch.com/socos-c/SOCOS/finder.cgi?CD-00214-100_XXX_X_EN)
- [CDQ0302 - Quality Requirements for Development of Software and Software determined Systems](https://rb-wam.bosch.com/socos-c/SOCOS/finder.cgi?CD-00302-100_XXX_X_EN)
- [CC-DD1001-1 Control of Inspection, measuring and testing equipment / internal laboratory](http://abt-prolib.de.bosch.com:8080/pkit/go/process/element.do?elementType=Subprocess&elementName=CC-Procedures-English%7C10+CC-internal+measuring+management%7CCC-DD1001-1+Control+of+Inspection%2C+measuring+and+testing+equipment+%2F+internal+laboratory&projectName=proCCess+library%7CQM-System)
- [CC-DD0301-2 Project Management](http://abt-prolib.de.bosch.com:8080/pkit/go/process/element.do?elementType=Subprocess&elementName=CC-Procedures-English%7C03+QM+during+CC+development%7CCC-DD0301-2+Project+Management&projectName=proCCess+library%7CQM-System)
- Role description in XC-DA process landscape
    - [Tool responsible](http://abt-prolib.de.bosch.com:8080/pkit/go/process/element.do?elementType=Role&elementName=Organizational+Roles%7CTool+Responsible%3A+Tool+Responsible&projectName=proCCess+library%7CDAS)
    - [Tool owner](<URL>)
    - [Sponsor](http://abt-prolib.de.bosch.com:8080/pkit/go/process/element.do?elementType=Role&elementName=Organizational+Roles%7CSponsor%3A+Sponsor&projectName=proCCess+library%7CDAS)
    - [Process responsible](http://abt-prolib.de.bosch.com:8080/pkit/go/process/element.do?elementType=Role&elementName=Organizational+Roles%7CPR%3A+Process+Responsible&projectName=proCCess+library%7CDAS)
    - [Process expert](http://abt-prolib.de.bosch.com:8080/pkit/go/process/element.do?elementType=Role&elementName=Organizational+Roles%7CPE%3A+Process+Expert&projectName=proCCess+library%7CDAS)
    - [Tool CCB](http://abt-prolib.de.bosch.com:8080/pkit/go/process/element.do?elementType=Role&elementName=Organizational+Roles%7CTool+CCB%3A+Tool+Change+Control+Board&projectName=proCCess+library%7CDAS)
- [Process responsible and process expert documentation for XC-DA process landscape](https://inside-ilm.bosch.com/irj/go/nui/sid/download/blatestvalidversion/70c1824f-1ea2-3110-6a80-a53c75c9a665)
- [OSS@CC community and Open Source Partner (OSP)](https://connect.bosch.com/communities/service/html/communitystart?communityUuid=6fc3c391-e98b-4c8e-8966-8be3e862cb25)
- [Data Security Partner in Engineering (DSPiE)](https://connect.bosch.com/wikis/home?lang=de#!/wiki/W055c6f610f62_496a_a443_62fb284bb479/page/Process%20Model)
- [TDP storage location](https://inside-ilm.bosch.com/irj/go/nui/sid/f09a1543-7de3-3310-f68d-9f754fca2548)
- [TDP release workflow](https://inside-ilm.bosch.com/irj/go/nui/sid/00557e8c-7306-3510-d49e-f3b88e26d407)
- [Tool Development Process Community](https://connect.bosch.com/communities/service/html/communitystart?communityUuid=63699805-8865-44b6-8697-5a6a902866a8)
- [Software Consulting Service - Software Request](https://www.intranet.bosch.com/app/swc/webrequest/frm_SoftwareRequest.aspx)

# Release of TDP
A peer-review shall be performed for major changes of the TDP. The initial release and changes in chapters Classification, Product acceptance, release, archiving or
quality assurance are considered as major changes. The sponsor and responsible group manager confirm via ILM workflow that a peer review has been carried out and the
following criteria are fulfilled:
- Tool development is in compliance with tool development process
- The implemented processes are suitable for this tool project
- The use cases are complete and represent the intended use
- The reasoning of the TI and TD classification is valid
- The Quality assurance is suitable to reduce the risk of malfunction of TCL2/3 classified use cases.

Minor changes can be released by the tool responsible.

The TDP comes into effect when published in the [TDP storage location](https://inside-ilm.bosch.com/irj/go/nui/sid/f09a1543-7de3-3310-f68d-9f754fca2548)
and the request for [release workflow](https://inside-ilm.bosch.com/irj/go/nui/sid/00557e8c-7306-3510-d49e-f3b88e26d407) is successful finished.
