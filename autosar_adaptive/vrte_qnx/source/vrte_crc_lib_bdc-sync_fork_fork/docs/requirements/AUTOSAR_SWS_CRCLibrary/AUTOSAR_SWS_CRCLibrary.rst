.. _SWS_CRCLibrary:

#############################
Specification of CRC Routines
#############################

   ========================== =============================
   Document Title             Specification of CRC Routines
   Document Owner             AUTOSAR
   Document Responsibility    AUTOSAR
   Document Identification No 16
   Document Classification
   Document Status            published
   Part of AUTOSAR Standard   Classic Platform
   Part of Standard Release   R21-11
   ========================== =============================

   +---------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | Document Change History                                                                                                                                                   |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | Date       | Release | Changed by                 | Description                                                                                                           |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | 2021-11-25 | R21-11  | AUTOSAR Release Management | - Minor corrections / clarifications / editorial changes                                                              |
   |            |         |                            | - Changed Document Status from Final to published                                                                     |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | 2020-11-30 | R20-11  | AUTOSAR Release Management | - Improved the structure of the 'error sections'                                                                      |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | 2019-11-28 | R19-11  | AUTOSAR Release Management | - No content changes                                                                                                  |
   |            |         |                            | - Changed Document Status from Final to published                                                                     |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | 2018-10-31 | 4.4.0   | AUTOSAR Release Management | - Introduction of a new CRC-16 with the polynomial 0x8005                                                             |
   |            |         |                            | - Editorial changes                                                                                                   |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | 2017-12-08 | 4.3.1   | AUTOSAR Release Management | - Editorial changes                                                                                                   |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | 2016-11-30 | 4.3.0   | AUTOSAR Release Management | - Introduction of a new CRC-64 for E2E Profile 7                                                                      |
   |            |         |                            | - Editorial changes                                                                                                   |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | 2015-07-31 | 4.2.2   | AUTOSAR Release Management | - Corrected the magic check for the CRC32 and CRC32P4                                                                 |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | 2014-10-31 | 4.2.1   | AUTOSAR Release Management | - Introduction of a new CRC-32 with the polynomial 0xF4ACFB13                                                         |
   |            |         |                            | - Editorial changes                                                                                                   |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | 2014-03-31 | 4.1.3   | AUTOSAR Release Management | - CRC32 IEEE 802.3 check values corrected                                                                             |
   |            |         |                            | - Editorial changes                                                                                                   |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | 2013-10-31 | 4.1.2   | AUTOSAR Release Management | - Editorial changes                                                                                                   |
   |            |         |                            | - Removed chapter(s) on change documentation                                                                          |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | 2013-03-15 | 4.1.1   | AUTOSAR Administration     | - New examples on how to use CRC routines and clarifications concerning CCITT standard                                |
   |            |         |                            | - Removal of debugging concept                                                                                        |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | 2011-12-22 | 4.0.3   | AUTOSAR Administration     | - The GetVersionInfo API is always available                                                                          |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | 2010-09-30 | 3.1.5   | AUTOSAR Administration     | - New parameter added to APIs in or-der to chain CRC computations                                                     |
   |            |         |                            | - CRC check values corrected and checked values better explained                                                      |
   |            |         |                            | - CRC magic check added                                                                                               |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | 2010-02-02 | 3.1.4   | AUTOSAR Administration     | - Introduction of a new CRC-8 with the polynomial 2Fh                                                                 |
   |            |         |                            | - CRC-8 is now compliant to SAE J1850                                                                                 |
   |            |         |                            | - Legal disclaimer revised                                                                                            |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | 2008-08-13 | 3.1.1   | AUTOSAR Administration     | - Separated CRC requirements from Memory Services Requirements                                                        |
   |            |         |                            | - CRC8 management added                                                                                               |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | 2008-02-01 | 3.0.2   | AUTOSAR Administration     | - Separated CRC requirements from Memory Services Requirements                                                        |
   |            |         |                            | - CRC8 management added                                                                                               |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | 2007-12-21 | 3.0.1   | AUTOSAR Administration     | - Document meta information extended                                                                                  |
   |            |         |                            | - Small layout adaptations made                                                                                       |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | 2007-01-24 | 2.1.15  | AUTOSAR Administration     | - "Advice for users" revised                                                                                          |
   |            |         |                            | - "Revision Information" added                                                                                        |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | 2006-11-28 | 2.1.1   | AUTOSAR Administration     | - *Crc_CalculateCRC16* and *Crc_CalculateCRC32* APIs, *Crc_DataPtr* parameter : void pointer changed to uint8 pointer |
   |            |         |                            | - Legal disclaimer revised                                                                                            |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | 2006-05-16 | 2.0     | AUTOSAR Administration     | - Document structure adapted to common Release 2.0 SWS Template                                                       |
   |            |         |                            | - UML model introduction                                                                                              |
   |            |         |                            | - Requirements traceability update                                                                                    |
   |            |         |                            | - Reentrancy at calculating CRC with hardware support                                                                 |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | 2005-05-31 | 1.0     | AUTOSAR Administration     | - Initial Release                                                                                                     |
   +------------+---------+----------------------------+-----------------------------------------------------------------------------------------------------------------------+


.. _Disclaimer:

**Disclaimer**

This work (specification and/or software implementation) and the material contained in it, as released by AUTOSAR, is
for the purpose of information only. AUTOSAR and the companies that have contributed to it shall not be liable for any
use of the work.

The material contained in this work is protected by copyright and other types of intellectual property rights. The
commercial exploitation of the material contained in this work requires a license to such intellectual property rights.

This work may be utilized or reproduced without any modification, in any form or by any means, for informational
purposes only. For any other purpose, no part of the work may be utilized or reproduced, in any form or by any means,
without permission in writing from the publisher.

The work has been developed for automotive applications only. It has neither been developed, nor tested for
non-automotive applications.

The word AUTOSAR and the AUTOSAR logo are registered trademarks.


************************************
Introduction and functional overview
************************************

This specification specifies the functionality, API and the configuration of the AUTOSAR Basic Software module CRC.

The CRC library contains the following routines for CRC calculation:

- CRC8: SAEJ1850
- CRC8H2F: CRC8 0x2F polynomial
- CRC16
- CRC32
- CRC32P4: CRC32 0xF4ACFB13 polynomial
- CRC64: CRC-64-ECMA

For all routines (CRC8, CRC8H2F, CRC16, CRC32, CRC32P4 and CRC64), the following calculation methods are possible:

- Table based calculation: Fast execution, but larger code size (ROM table)
- Runtime calculation: Slower execution, but small code size (no ROM table)
- Hardware supported CRC calculation (device specific): Fast execution, less CPU time

All routines are re-entrant and can be used by multiple applications at the same time. Hardware supported CRC
calculation may be supported by some devices in the future.


**************************
Acronyms and Abbreviations
**************************

The glossary below includes acronyms and abbreviations relevant to the CRC module that are not included in the
`DOC_TR_2d_Glossary`_.


.. _SWS_CRCLibrary__Table_4:

   +-------------------------+-------------------------+
   | Abbreviation / Acronym: | Description:            |
   +=========================+=========================+
   | CRC                     | Cyclic Redundancy Check |
   +-------------------------+-------------------------+
   | ALU                     | Arithmetic Logic Unit   |
   +-------------------------+-------------------------+


*********************
Related documentation
*********************


Input documents & related standards and norms
=============================================

_`doc_tr_2d_Glossary`: "Glossary"; Publisher: AUTOSAR

_`doc_sws_2d_bswgeneral`:"General Specification of Basic Software Modules"; Publisher: AUTOSAR

_`doc_srs_2d_srsbswgeneral`:"General Requirements on Basic Software Modules"; Publisher: AUTOSAR

_`doc_srs_2d_srslibraries`:"Requirements on Libraries"; Publisher: AUTOSAR

_`doc_itu_2d_t_2d_x_2d_25`:"ITU-T Recommendation X.25: Interface between Data Terminal Equipment (DTE)
and Data Circuit-terminating Equipment (DCE) for terminals operating in the
packet mode and connected to public data networks by dedicated circuit"; Publisher: ITU

_`doc_koopman_3a_2002`:"32-bit cyclic redundancy codes for Internet applications"

_`doc_wikipedia_2d_crc64`:"Listing of CRCs, including CRC-64-ECMA https://en.wikipedia.org/wiki/Cyclic_redundancy_check"

_`DOC_EXP_2d_LayeredSoftwareArchitecture`:"Layered Software Architecture"; Publisher: AUTOSAR

_`DOC_TPS_2d_ECUConfiguration`:"Specification of ECU Configuration"; Publisher: AUTOSAR

_`DOC_TR_2d_BSWModuleList`:"List of Basic Software Modules";Publisher: AUTOSAR


Related specification
=====================

AUTOSAR provides a General Specification on Basic Software modules `DOC_SWS_2d_BSWGeneral`_, which is also valid for
CRC.

Thus, the specification SWS BSW General shall be considered as additional and required specification for AUTOSAR CRC
Library.


***************************
Constraints and assumptions
***************************


Limitations
===========

No known limitations.


Applicability to car domains
============================

No restrictions.


*****************************
Dependencies to other modules
*****************************

There are no dependencies to other modules.


********************
Requirements Tracing
********************

The following tables reference the requirements specified in `DOC_SRS_2d_SRSBSWGeneral`_ and `DOC_SRS_2d_SRSLibraries`_
and links to the fulfillment of these. Please note that if column ''Satisfied by'' is empty for a specific
requirement this means that this requirement is not fulfilled by this document.


   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Requirement**     | **Description**                                                                                                          | **Satisfied by**                                                                                                        |
   +=====================+==========================================================================================================================+=========================================================================================================================+
   | [_`SRS_BSW_00005`]  | Modules of the \ :math:`\mu`\ C Abstraction Layer (MCAL) may not have hard coded horizontal interfaces                   | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00006`]  | The source code of software modules above the \ :math:`\mu`\ C Abstraction Layer (MCAL) shall not be processor and       | [:need:`SWS_CRC_00051`]                                                                                                 |
   |                     | compiler dependent.                                                                                                      |                                                                                                                         |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00007`]  | All Basic SW Modules written in C language shall conform to the MISRA C 2012 Standard.                                   | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00009`]  | All Basic SW Modules shall be documented according to a common standard.                                                 | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00010`]  | The memory consumption of all Basic SW Modules shall be documented for a defined configuration for all supported         | [:need:`SWS_CRC_00051`]                                                                                                 |
   |                     | platforms.                                                                                                               |                                                                                                                         |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00101`]  | The Basic Software Module shall be able to initialize variables and hardware in a separate initialization function       | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00160`]  | Configuration files of AUTOSAR Basic SW module shall be readable for human beings                                        | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00161`]  | The AUTOSAR Basic Software shall provide a microcontroller abstraction layer which provides a standardized interface to  | [:need:`SWS_CRC_00051`]                                                                                                 |
   |                     | higher software layers                                                                                                   |                                                                                                                         |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00162`]  | The AUTOSAR Basic Software shall provide a hardware abstraction layer                                                    | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00164`]  | The Implementation of interrupt service routines shall be done by the Operating System, complex drivers or modules       | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00168`]  | SW components shall be tested by a function defined in a common API in the Basis-SW                                      | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00170`]  | The AUTOSAR SW Components shall provide information about their dependency from faults, signal qualities, driver demands | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00172`]  | The scheduling strategy that is built inside the Basic Software Modules shall be compatible with the strategy used in    | [:need:`SWS_CRC_00051`]                                                                                                 |
   |                     | the system                                                                                                               |                                                                                                                         |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00302`]  | All AUTOSAR Basic Software Modules shall only export information needed by other modules                                 | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00304`]  | All AUTOSAR Basic Software Modules shall use only AUTOSAR data types instead of native C data types                      | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00305`]  | Data types naming convention                                                                                             | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00306`]  | AUTOSAR Basic Software Modules shall be compiler and platform independent                                                | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00307`]  | Global variables naming convention                                                                                       | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00308`]  | AUTOSAR Basic Software Modules shall not define global data in their header files, but in the C file                     | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00309`]  | All AUTOSAR Basic Software Modules shall indicate all global data with read-only purposes by explicitly assigning the    | [:need:`SWS_CRC_00051`]                                                                                                 |
   |                     | const keyword                                                                                                            |                                                                                                                         |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00312`]  | Shared code shall be reentrant                                                                                           | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00314`]  | All internal driver modules shall separate the interrupt frame definition from the service routine                       | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00321`]  | The version numbers of AUTOSAR Basic Software Modules shall be enumerated according specific rules                       | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00323`]  | All AUTOSAR Basic Software Modules shall check passed API parameters for validity                                        | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00325`]  | The runtime of interrupt service routines and functions that are running in interrupt context shall be kept short        | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00327`]  | Error values naming convention                                                                                           | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00328`]  | All AUTOSAR Basic Software Modules shall avoid the duplication of code                                                   | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00330`]  | It shall be allowed to use macros instead of functions where source code is used and runtime is critical                 | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00331`]  | All Basic Software Modules shall strictly separate error and status information                                          | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00333`]  | For each callback function it shall be specified if it is called from interrupt context or not                           | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00334`]  | All Basic Software Modules shall provide an XML file that contains the meta data                                         | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00335`]  | Status values naming convention                                                                                          | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00336`]  | Basic SW module shall be able to shutdown                                                                                | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00337`]  | Classification of development errors                                                                                     | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00339`]  | Reporting of production relevant error status                                                                            | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00341`]  | Module documentation shall contains all needed informations                                                              | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00342`]  | It shall be possible to create an AUTOSAR ECU out of modules provided as source code and modules provided as object      | [:need:`SWS_CRC_00051`]                                                                                                 |
   |                     | code, even mixed                                                                                                         |                                                                                                                         |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00343`]  | The unit of time for specification and configuration of Basic SW modules shall be preferably in physical time unit       | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00344`]  | BSW Modules shall support link-time configuration                                                                        | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00347`]  | A Naming seperation of different instances of BSW drivers shall be in place                                              | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00348`]  | All AUTOSAR standard types and constants shall be placed and organized in a standard type header file                    | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00350`]  | All AUTOSAR Basic Software Modules shall allow the enabling/disabling of detection and reporting of development errors.  | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00353`]  | All integer type definitions of target and compiler specific scope shall be placed and organized in a single type header | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00358`]  | The return type of init() functions implemented by AUTOSAR Basic Software Modules shall be void                          | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00359`]  | All AUTOSAR Basic Software Modules callback functions shall avoid return types other than void if possible               | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00360`]  | AUTOSAR Basic Software Modules callback functions are allowed to have parameters                                         | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00361`]  | All mappings of not standardized keywords of compiler specific scope shall be placed and organized in a compiler         | [:need:`SWS_CRC_00051`]                                                                                                 |
   |                     | specific type and keyword header                                                                                         |                                                                                                                         |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00369`]  | All AUTOSAR Basic Software Modules shall not return specific development error codes via the API                         | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00373`]  | The main processing function of each AUTOSAR Basic Software Module shall be named according the defined convention       | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00375`]  | Basic Software Modules shall report wake-up reasons                                                                      | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00378`]  | AUTOSAR shall provide a boolean type                                                                                     | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00383`]  | The Basic Software Module specifications shall specify which other configuration files from other modules they use at    | [:need:`SWS_CRC_00051`]                                                                                                 |
   |                     | least in the description                                                                                                 |                                                                                                                         |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00384`]  | The Basic Software Module specifications shall specify at least in the description which other modules they require      | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00385`]  | List possible error notifications                                                                                        | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00386`]  | The BSW shall specify the configuration for detecting an error                                                           | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00388`]  | Containers shall be used to group configuration parameters that are defined for the same object                          | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00389`]  | Containers shall have names                                                                                              | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00395`]  | The Basic Software Module specifications shall list all configuration parameter dependencies                             | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00398`]  | The link-time configuration is achieved on object code basis in the stage after compiling and before linking             | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00399`]  | Parameter-sets shall be located in a separate segment and shall be loaded after the code                                 | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00400`]  | Parameter shall be selected from multiple sets of parameters after code has been loaded and started                      | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00401`]  | Documentation of multiple instances of configuration parameters shall be available                                       | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00402`]  | Each module shall provide version information                                                                            | [:need:`SWS_CRC_00050`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00404`]  | BSW Modules shall support post-build configuration                                                                       | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00405`]  | BSW Modules shall support multiple configuration sets                                                                    | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00406`]  | A static status variable denoting if a BSW module is initialized shall be initialized with value 0 before any APIs of    | [:need:`SWS_CRC_00051`]                                                                                                 |
   |                     | the BSW module is called                                                                                                 |                                                                                                                         |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00407`]  | Each BSW module shall provide a function to read out the version information of a dedicated module implementation        | [:need:`SWS_CRC_00011`] [:need:`SWS_CRC_00017`]                                                                         |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00409`]  | All production code error ID symbols are defined by the Dem module and shall be retrieved by the other BSW modules from  | [:need:`SWS_CRC_00051`]                                                                                                 |
   |                     | Dem configuration                                                                                                        |                                                                                                                         |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00410`]  | Compiler switches shall have defined values                                                                              | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00411`]  | All AUTOSAR Basic Software Modules shall apply a naming rule for enabling/disabling the existence of the API             | [:need:`SWS_CRC_00011`] [:need:`SWS_CRC_00017`]                                                                         |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00414`]  | Init functions shall have a pointer to a configuration structure as single parameter                                     | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00415`]  | Interfaces which are provided exclusively for one module shall be separated into a dedicated header file                 | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00416`]  | The sequence of modules to be initialized shall be configurable                                                          | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00417`]  | Software which is not part of the SW-C shall report error events only after the DEM is fully operational.                | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00422`]  | Pre-de-bouncing of error status information is done within the DEM                                                       | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00423`]  | BSW modules with AUTOSAR interfaces shall be describable with the means of the SW-C Template                             | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00424`]  | BSW module main processing functions shall not be allowed to enter a wait state                                          | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00425`]  | The BSW module description template shall provide means to model the defined trigger conditions of schedulable objects   | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00427`]  | ISR functions shall be defined and documented in the BSW module description template                                     | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00428`]  | A BSW module shall state if its main processing function(s) has to be executed in a specific order or sequence           | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00429`]  | Access to OS is restricted                                                                                               | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00432`]  | Modules should have separate main processing functions for read/receive and write/transmit data path                     | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_BSW_00433`]  | Main processing functions are only allowed to be called from task bodies provided by the BSW Scheduler                   | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_LIBS_00001`] | The functional behavior of each library functions shall not be configurable                                              | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_LIBS_00002`] | A library shall be operational before all BSW modules and application SW-Cs                                              | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_LIBS_00003`] | A library shall be operational until the shutdown                                                                        | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_LIBS_00004`] | Using libraries shall not pass through a port interface                                                                  | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_LIBS_00005`] | Each library shall provide one header file with its public interface                                                     | [:need:`SWS_CRC_00019`] [:need:`SWS_CRC_00020`] [:need:`SWS_CRC_00021`] [:need:`SWS_CRC_00031`] [:need:`SWS_CRC_00043`] |
   |                     |                                                                                                                          | [:need:`SWS_CRC_00058`] [:need:`SWS_CRC_00061`] [:need:`SWS_CRC_00071`]                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_LIBS_00007`] | Using a library should be documented                                                                                     | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_LIBS_00008`] | For a given function prototype name, the behavior and the parameters shall not evolve once it is a part of an AUTOSAR    | [:need:`SWS_CRC_00051`]                                                                                                 |
   |                     | final release                                                                                                            |                                                                                                                         |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_LIBS_00009`] | All library functions shall be re-entrant                                                                                | [:need:`SWS_CRC_00019`] [:need:`SWS_CRC_00020`] [:need:`SWS_CRC_00021`] [:need:`SWS_CRC_00031`] [:need:`SWS_CRC_00043`] |
   |                     |                                                                                                                          | [:need:`SWS_CRC_00058`] [:need:`SWS_CRC_00061`] [:need:`SWS_CRC_00071`]                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_LIBS_00010`] | A library shall define its own specific types in the library header file if and only if they are not yet defined by      | [:need:`SWS_CRC_00051`]                                                                                                 |
   |                     | AUTOSAR                                                                                                                  |                                                                                                                         |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_LIBS_00011`] | All function names and type names shall start with "Library short name\_"                                                | [:need:`SWS_CRC_00019`] [:need:`SWS_CRC_00020`] [:need:`SWS_CRC_00021`] [:need:`SWS_CRC_00031`] [:need:`SWS_CRC_00043`] |
   |                     |                                                                                                                          | [:need:`SWS_CRC_00058`] [:need:`SWS_CRC_00061`] [:need:`SWS_CRC_00071`]                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_LIBS_00012`] | Passing parameters with structure shall be allowed                                                                       | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_LIBS_00013`] | The error cases, resulting in the check at runtime of the value of input parameters, shall be listed in SWS              | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_LIBS_00015`] | It shall be possible to configure the microcontroller so that the library code is shared between all callers             | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_LIBS_00016`] | A SW-C may use a non-AUTOSAR library available on the market                                                             | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_LIBS_00017`] | Usage of macros should be avoided                                                                                        | [:need:`SWS_CRC_00051`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_LIBS_00018`] | A library function may only call library functions                                                                       | [:need:`SWS_CRC_00072`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_LIBS_08518`] | The CRC Library shall provide different calculation methods, optimizing either performance or memory usage               | [:need:`SWS_CRC_00009`] [:need:`SWS_CRC_00010`] [:need:`SWS_CRC_00033`] [:need:`SWS_CRC_00045`] [:need:`SWS_CRC_00060`] |
   |                     |                                                                                                                          | [:need:`SWS_CRC_00065`] [:need:`SWS_CRC_00070`]                                                                         |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_LIBS_08521`] | All CRC routines shall allow step-by-step-wise calculation of a large data block                                         | [:need:`SWS_CRC_00019`] [:need:`SWS_CRC_00020`] [:need:`SWS_CRC_00031`] [:need:`SWS_CRC_00043`] [:need:`SWS_CRC_00058`] |
   |                     |                                                                                                                          | [:need:`SWS_CRC_00061`] [:need:`SWS_CRC_00071`]                                                                         |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_LIBS_08525`] | The CRC library shall support the standard generator polynomials                                                         | [:need:`SWS_CRC_00002`] [:need:`SWS_CRC_00003`] [:need:`SWS_CRC_00015`] [:need:`SWS_CRC_00016`] [:need:`SWS_CRC_00030`] |
   |                     |                                                                                                                          | [:need:`SWS_CRC_00032`] [:need:`SWS_CRC_00042`] [:need:`SWS_CRC_00044`] [:need:`SWS_CRC_00052`] [:need:`SWS_CRC_00053`] |
   |                     |                                                                                                                          | [:need:`SWS_CRC_00054`] [:need:`SWS_CRC_00055`] [:need:`SWS_CRC_00056`] [:need:`SWS_CRC_00057`] [:need:`SWS_CRC_00059`] |
   |                     |                                                                                                                          | [:need:`SWS_CRC_00062`] [:need:`SWS_CRC_00063`] [:need:`SWS_CRC_00064`] [:need:`SWS_CRC_00067`] [:need:`SWS_CRC_00068`] |
   |                     |                                                                                                                          | [:need:`SWS_CRC_00069`]                                                                                                 |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | [_`SRS_LIBS_08526`] | The CRC Library shall support current standards of CRC calculation                                                       | [:need:`SWS_CRC_00009`] [:need:`SWS_CRC_00010`] [:need:`SWS_CRC_00033`] [:need:`SWS_CRC_00045`] [:need:`SWS_CRC_00060`] |
   |                     |                                                                                                                          | [:need:`SWS_CRC_00065`] [:need:`SWS_CRC_00070`]                                                                         |
   +---------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+


************************
Functional specification
************************


Basic Concepts of CRC Codes
===========================


Mathematical Description
------------------------

Let \ :math:`D` be a bitwise representation of data with a total number of n bit, i.e.

.. math::
   D = (d_{n-1}, d_{n-2}, d_{n-3}, \ldots{} , d_1, d_0)

with \ :math:`d_0,d_1,\ldots{} = 0b,1b`. The corresponding Redundant Code \ :math:`C` is represented by \ :math:`n+k`
bit as

.. math::
   C =(D, R)= (d_{n-1}, d_{n-2}, d_{n-3}, \ldots{} , d_2, d_1, d_0, r_{k-1}, \ldots{} , r_2, r_1, r_0 )

with \ :math:`r_0, r_1,\ldots{} = 0b,1b` and \ :math:`R = (r_{k-1}, \ldots{} , r_2, r_1, r_0)`. The code is simply a
concatenation of the data and the redundant part. (For our application, we will chose k = 16, 32 and n as a multiple of
16 respectively 32).

CRC-Algorithms are related to *polynomials* with coefficients in the finite *field of two element*, using arithmetic
operations \ :math:`\oplus` and \ :math:`\ast` according to the following tables.

The \ :math:`\oplus` operation is identified as the binary operation *exclusive-or*, that is usually available in the
ALU of any CPU.


.. _SWS_CRCLibrary__Table_6:

   +------------------+--------------+--------------+--+----------------+--------------+--------------+
   | \ :math:`\oplus` | \ :math:`0b` | \ :math:`1b` |  | \ :math:`\ast` | \ :math:`0b` | \ :math:`1b` |
   +------------------+--------------+--------------+--+----------------+--------------+--------------+
   | \ :math:`0b`     | \ :math:`0b` | \ :math:`1b` |  | \ :math:`0b`   | \ :math:`0b` | \ :math:`0b` |
   +------------------+--------------+--------------+--+----------------+--------------+--------------+
   | \ :math:`1b`     | \ :math:`1b` | \ :math:`0b` |  | \ :math:`1b`   | \ :math:`0b` | \ :math:`1b` |
   +------------------+--------------+--------------+--+----------------+--------------+--------------+

For simplicity, we will write ab instead of \ :math:`a\ast b`

We introduce some examples for *polynomials* with coefficients in the *field of two elements* and give the simplified
notation of it.

*(ex. 1)*

\ :math:`p_1(X) = 1b X^3 + 0b X^2 + 1b X^1 + 0b X^0 = X^3 + X`

*(ex. 2)*

\ :math:`p_2(X) = 1b X^2 + 1b X^1 + 1b X^0 = X^2 + X^1 + 1b`

Any code word, represented by \ :math:`n+k` bit can be mapped to a polynomial of order

\ :math:`n+k-1` with coefficients in the field of two elements. We use the intuitive mapping of the bits i.e.

\ :math:`C(X) = d_{n-1}X^{k+n-1} + d_{n-2} X^{k+n-2} + \ldots{} + d_2 X^{k+2} + d_1 X^{k+1} + d_0 X^k + r_{k-1} X^{k-1}
+ r_{k-2} X^{k-2} + \ldots{} r_1 X + r_0`

\ :math:`C(X) = X^k(d_{n-1} X^{n-1} + d_{n-2} X^{n-2} + \ldots{} + d_2 X^2 + d_1 X^1 + d_0) + r_{k-1} X^{k-1} + r_{k-2}
X^{k-2} + \ldots{} + r_1 X + r_0`

\ :math:`C(X) = X^k D(X) \oplus R(X)`

This mapping is one-to-one.

A certain space \ :math:`CRC_G` of *Cyclic Redundant Code Polynomials* is defined to be a multiple of a given
*Generator Polynomial* \ :math:`G(X) = X^k + g_{k-1} X^{k-1} + g_{k-2} X^{k-2} + \ldots{} + g_2 X^2 + g_1 X + g_0`. By
definition, for any code polynomial \ :math:`C(X)` in \ :math:`CRC_G` there is a polynomial \ :math:`M(X)` with

.. math::
   C(X) = G(X) M(X)

For a fixed irreducible (i.e. prime-) polynomial \ :math:`G(X)`, the mapping \ :math:`M(X) \to C(X)` is one-to-one.
Now, how are data of a given codeword verified? This is basically a division of polynomials, using the *Euclidian
Algorithm*. In practice, we are not interested in \ :math:`M(X)`, but in the *remainder* of the division, \ :math:`C(X)
\;\mathrm{mod}\; G(X)`. For a correct code word *C*, this remainder has to be *zero*, \ :math:`C(X) \;\mathrm{mod}\;
G(X) = 0`. If this is not the case - there is an error in the codeword. Given \ :math:`G(X)` has some additional
algebraic properties, one can determine the error-location and correct the codeword.

Calculating the code word from the data can also be done with the *Euclidian Algorithm*. For a given data polynomial \
:math:`D(x) = d_{n-1} X^{n-1} + d_{n-2} X^{n-2} + \ldots{} + d_1X^1 + d_0` and the corresponding code polynomial \
:math:`C(X)` we have

.. math::
   C(X) = X^k D(X) \oplus R(X) = M(X) G(X)

Performing the operation \ :math:`\mathrm{mod} G(X)` on both sides, one obtains

.. math::
   :label: equ1

   0 = C(X) \;\mathrm{mod}\; G(X) = [X^k D(X)] \;\mathrm{mod}\; G(X) \oplus R(X) \;\mathrm{mod}\; G(X)

We denote that the order of the Polynomial R(X) is less than the order of G(X), so the modulo division gives zero with
remainder \ :math:`R(X)`:

.. math::
   R(X) \;\mathrm{mod}\; G(X) = R(X)

For polynomial \ :math:`R(X)` with coefficients in the finite field with two elements we have the remarkable property \
:math:`R(X) + R(X) = 0`. If we add \ :math:`R(X)` on both sides of equation :eq:`equ1` we obtain

.. math::
   R(X) = X^k D(X) \;\mathrm{mod}\; G(X)

The important implication is that the redundant part of the requested code can be determined by using the Euclidian
Algorithm for polynomials. At present, any CRC calculation method is a more or less sophisticated variation of this
basic algorithm.

Up to this point, the propositions on CRC Codes are summarized as follows:

#. The construction principle of CRC Codes is based on polynomials with coefficients in the finite field of two elements.
   The \ :math:`\oplus` operation of this field is identical to the binary operation "XOR" (exclusive or)
#. There is a natural mapping of bit-sequences into this space of polynomials.
#. Both calculation and verification of the CRC code polynomial is based on division modulo a given generator polynomial.
#. This generator polynomial has to have certain algebraic properties in order to achieve error-detection and eventually
   error-correction.


Euclidian Algorithm for Binary Polynomials and Bit-Sequences
------------------------------------------------------------

Given a Polynomial \ :math:`P_n(X) = p_nX^n +p_{n-1}X^{n-1}+ \ldots{} + p_2X^2 + p_1X + p_0` with coefficients in the
finite field of two elements. Let \ :math:`Q(X) = X^k + q_{k-1} X^{k-1} + q_{k-2} X^{k-2} + \ldots{} + q_2 X^2 + q_1 X
+ q_0 ` be another polynomial of exact order \ :math:`k>0`. Let \ :math:`R_n(X)` be the remainder of the polynomial
division of maximum order \ :math:`k-1` and \ :math:`M_n(X)` corresponding so that

.. math::
   R_n(X) \oplus M_n(X) Q(X) = P_n(X)

**Euclidian Algorithm - Recursive**

(Termination of recursion)

If \ :math:`n < k`, then choose \ :math:`R_n(X) = P_n(X)` and \ :math:`M_n = 0`.

(Recursion \ :math:`n+1 \to n`)

Let \ :math:`P_{n+1}(X)` be of maximum order \ :math:`n+1`.

If \ :math:`n+1>= k` calculate \ :math:`P_n(X) = P_{n+1}(X) - p_{n+1} Q(X) X^{n-k+1}`. This polynomial is of maximum
order n. Then

.. math::
   P_{n+1}(X) \;\mathrm{mod}\; Q(X) = P_n(X) \;\mathrm{mod}\; Q(X)

**Proof of recursion**

Choose \ :math:`R_{n+1}(X) = P_{n+1}(X) \;\mathrm{mod}\; Q(X)` and \ :math:`M_{n+1}(X)` so that

.. math::
   R_{n+1}(X) \oplus M_{n+1}(X) Q(X) = P_{n+1}(X)

Then \ :math:`R_{n+1}(X) - R_n(X) = P_{n+1}(X) - M_{n+1}(X) Q(X) - P_n(X) \oplus M_n(X) Q(X)`.

With \ :math:`P_{n+1}(X) - P_n(X) = p_{n+1} Q(X) X^{n-k+1}` we obtain:

.. math::
   R_{n+1}(X) - R_n(X) = p_{n+1} Q(X) X^{n-k+1} + M_n(X) Q(X) - M_{n+1}(X) Q(X)

.. math::
   R_{n+1}(X) - R_n(X) = Q(X) [p_{n+1} X^{n-k+1} + M_n(X) - M_{n+1}(X)]

On the left side, there is a polynomial of maximum order \ :math:`k-1`. On the right side \ :math:`Q(X)` is of exact
order \ :math:`k`. This implies that both sides are trivial and equal to zero. One obtains

.. math::
   \begin{equation}
   R_{n+1}(X) = R_n(X)
   \end{equation}

.. math::
   \begin{equation}
   M_{n+1}(X) = M_n(X) + p_{n+1} X^{n-k+1}
   \end{equation}

(end of proof)

.. note::

   _`example_3a_polynomial`

   \ :math:`P(X) = P^4(X) = X^4 + X^2 + X + 1b; Q(X) = X^2 + X + 1b; n = 4; k = 2`

   \ :math:`P_3(X) = X^4 + X^2 + X + 1b - 1b(X^2 + X + 1b) X^2 = X^3 + X + 1b`

   \ :math:`P_2(X) = X^3 + X + 1b - 1b X (X^2 + X + 1b) = X^2 + 1b`

   \ :math:`P_1(X) = X^2 + 1 - 1b (X^2 + X + 1) = X`

   \ :math:`R(X) = P(X) \;\mathrm{mod}\; Q(X) = R_1(X) = P_1(X) = X`


CRC calculation, Variations and Parameter
-----------------------------------------

Based on the Euclidian Algorithm, some variations have been developed in order to improve the calculation performance.
All these variations do not improve the capability to detect or correct errors - the so-called Hamming Distance of the
resulting code is determined only by the generator polynomial. Variations simply optimize for different implementing
ALUs.

CRC-Calculation methods are characterized as follows:

#. Rule for Mapping of Data to a bit sequence (\ :math:`d_{n-1}, d_{n-2}, d_{n-3}, \ldots{} , d_1, d_0`) and the
   corresponding data polynomial \ :math:`D(X)` (standard or reflected data).
#. Generator polynomial \ :math:`G(X)`
#. Start value and corresponding Polynomial \ :math:`S(X)`
#. Appendix \ :math:`A(X)`, also called XOR-value for modifying the final result.
#. Rule for mapping the resulting CRC-remainder \ :math:`R(X)` to codeword. (Standard or reflected data)

The calculation itself is organized in the following steps

- Map Data to \ :math:`D(X)`
- Perform Euclidian Algorithm on \ :math:`X^k` \ :math:`D(X) + X^{n-k-1} S(X) + A(X)` and determine \ :math:`R(X) = [ X^k
  D(X) + X^{n-k-1} S(X) + A(X)] \;\mathrm{mod}\; G(X)`
- Map \ :math:`D(X)`, \ :math:`R(X)` to codeword


Standard parameters
===================

This section gives a rough overview on the standard parameters that are commonly used for 8-bit, 16-bit and 32-bit CRC
calculation.

- CRC result width: Defines the result data width of the CRC calculation.

- Polynomial: Defines the generator polynomial which is used for the CRC algorithm.

- Initial value: Defines the start condition for the CRC algorithm.
- Input data reflected: Defines whether the bits of each input byte are reflected before being processed (see definition
  below).

- Result data reflected: Similar to "Input data reflected" this parameter defines whether the bits of the CRC result are
  reflected (see definition below). The result is reflected over 8-bit for a CRC8, over 16-bit for a CRC16 and over
  32-bit for a CRC32.
- XOR value: This Value is XORed to the final register value before the value is returned as the official checksum.

- Check: This field is a check value that can be used as a weak validator of implementations of the algorithm. The field
  contains the checksum obtained when the ASCII values '1' '2' '3' '4' '5' '6' '7' '8' '9' corresponding to values 31h
  32h 33h 34h 35h 36h 37h 38h 39h is fed through the specified algorithm.
- Magic check: The CRC checking process calculates the CRC over the entire data block, including the CRC result. An
  error-free data block will always result in the unique constant polynomial (magic check) - representing the CRC-result
  XORed with 'XOR value'- regardless of the data block content.

.. note::

   _`magic_20_check_20_SAE_2d_J1850_20_CRC8`

   Magic check calculation of SAE-J1850 CRC8 (see detailed parameters in [:need:`SWS_CRC_00030`]) over data bytes 00h 00h
   00h 00h:

   *Data reflection*: It is a reflection on a bit basis where data bits are written in the reverse order. The formula is:

   where \ :math:`x` is the data and \ :math:`n` the number of data bits.

   E.g. The reflection\ :sub:`16` of 2D\ :sub:`16` (n = 8) (00101101\ :sub:`2`\ ) is B4\ :sub:`16` (10110100\ :sub:`2`\ )

   The reflection\ :sub:`16` of 12345678\ :sub:`16` (n = 16) (0001 0010 0011 0100 0101 0110 0111 1000\ :sub:`2`\ ) is
   1E6A2C48\ :sub:`16` (0001 1110 0110 1010 0010 1100 0100 1000\ :sub:`2`\ ).

   The reflection\ :sub:`32` of 123456789ABCDEF0 (n = 32) (0001 0010 0011 0100 0101 0110 0111 1000 1001 1010 1011 1100
   1101 1110 1111 0000\ :sub:`2`\ ) is 0F7B3D591E6A2C48\ :sub:`16` (0000 1111 0111 1011 0011 1101 0101 1001 0001 1110 0110
   1010 0010 1100 0100 1000\ :sub:`2`\ ).

   The reflection\ :sub:`8` of 123456789ABCDEF0 (n = 8) (0001 0010 0011 0100 0101 0110 0111 1000 1001 1010 1011 1100 1101
   1110 1111 0000\ :sub:`2`\ ) is 84C2A6E195D3B7F0\ :sub:`16` (1000 0100 1100 0010 1010 0110 1110 0001 1001 0101 1101 0011
   1011 0111 1111 0000\ :sub:`2`\ ).


8-bit CRC calculation
---------------------


.. _chap_3a_8_2d_bit_SAE_J1850_CRC_Calion__fd8a8906:

8-bit SAE J1850 CRC Calculation
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_Crc_00030
   :id: SWS_CRC_00030
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_VRTE_CRC_LIB, PUB_VRTE_CRC_LIB

   The ``Crc_CalculateCRC8`` function of the CRC module shall implement the CRC8 routine based on the SAE-J1850 CRC8
   Standard:

   +------------------------+--------+
   | CRC result width:      | 8 bits |
   +========================+========+
   | Polynomial:            | 1Dh    |
   +------------------------+--------+
   | Initial value:         | FFh    |
   +------------------------+--------+
   | Input data reflected:  | No     |
   +------------------------+--------+
   | Result data reflected: | No     |
   +------------------------+--------+
   | XOR value:             | FFh    |
   +------------------------+--------+
   | Check:                 | 4Bh    |
   +------------------------+--------+
   | Magic check:           | C4h    |
   +------------------------+--------+

   (`SRS_LIBS_08525`_)

   .. verify:: Call Function
      :id: VC_SWS_CRC_00030

      Call ``Crc_CalculateCRC8`` and check that the returned CRC value is as expected.

.. sw_req:: SWS_Crc_00052
   :id: SWS_CRC_00052
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_VRTE_CRC_LIB, PUB_VRTE_CRC_LIB

   The ``Crc_CalculateCRC8`` function of the CRC module shall provide the following CRC results:

   +----------------------------+-----+
   | Data bytes (hexadecimal)   | CRC |
   +============================+=====+
   | 00 00 00 00                | 59  |
   +----------------------------+-----+
   | F2 01 83                   | 37  |
   +----------------------------+-----+
   | 0F AA 00 55 79             | 79  |
   +----------------------------+-----+
   | 00 FF 55 11 B8             | B8  |
   +----------------------------+-----+
   | 33 22 55 AA BB CC DD EE FF | CB  |
   +----------------------------+-----+
   | 92 6B 55                   | 8C  |
   +----------------------------+-----+
   | FF FF FF FF                | 74  |
   +----------------------------+-----+

   (`SRS_LIBS_08525`_)

   .. verify:: Call Function
      :id: VC_SWS_CRC_00052

      Call ``Crc_CalculateCRC8`` and check that the returned CRC value is as expected.


.. _chap_3a_8_2d_bit_0x2F_polial_CRC_Calion__fa892b03:

8-bit 0x2F polynomial CRC Calculation
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_Crc_00042
   :id: SWS_CRC_00042
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_VRTE_CRC_LIB, PUB_VRTE_CRC_LIB

   The ``Crc_CalculateCRC8H2F`` function of the CRC module shall implement the CRC8 routine based on the generator
   polynomial 0x2F:

   +------------------------+--------+
   | CRC result width:      | 8 bits |
   +========================+========+
   | Polynomial:            | 2Fh    |
   +------------------------+--------+
   | Initial value:         | FFh    |
   +------------------------+--------+
   | Input data reflected:  | No     |
   +------------------------+--------+
   | Result data reflected: | No     |
   +------------------------+--------+
   | XOR value:             | FFh    |
   +------------------------+--------+
   | Check:                 | DFh    |
   +------------------------+--------+
   | Magic check:           | 42h    |
   +------------------------+--------+

   (`SRS_LIBS_08525`_)

   .. verify:: Call Function
      :id: VC_SWS_CRC_00042

       Call ``Crc_CalculateCRC8H2F`` and check that the returned CRC value is as expected.

.. sw_req:: SWS_Crc_00053
   :id: SWS_CRC_00053
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_VRTE_CRC_LIB, PUB_VRTE_CRC_LIB

   The ``Crc_CalculateCRC8H2F`` function of the CRC module shall provide the following CRC results:

   +----------------------------+-----+
   | Data bytes (hexadecimal)   | CRC |
   +============================+=====+
   | 00 00 00 00                | 12  |
   +----------------------------+-----+
   | F2 01 83                   | C2  |
   +----------------------------+-----+
   | 0F AA 00 55                | C6  |
   +----------------------------+-----+
   | 00 FF 55 11                | 77  |
   +----------------------------+-----+
   | 33 22 55 AA BB CC DD EE FF | 11  |
   +----------------------------+-----+
   | 92 6B 55                   | 33  |
   +----------------------------+-----+
   | FF FF FF FF                | 6C  |
   +----------------------------+-----+

   (`SRS_LIBS_08525`_)

   .. verify:: Call Function
      :id: VC_SWS_CRC_00053

      Call ``Crc_CalculateCRC8H2F`` and check that the returned CRC value is as expected.


16-bit CRC calculation
----------------------


.. _chap_3a_16_2d_bit_CCILSE_CRC16__017b1736:

16-bit CCITT-FALSE CRC16
^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_Crc_00002
   :id: SWS_CRC_00002
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_VRTE_CRC_LIB, PUB_VRTE_CRC_LIB

   The CRC module shall implement the CRC16 routine based on the CCITT-FALSE CRC16 Standard: Note concerning the standard
   document `DOC_ITU_2d_T_2d_X_2d_25`_: The computed FCS is equal to CRC16 XOR FFFFh when the frame is built (first
   complement of the CCITT-FALSE CRC16). For the verification, the CRC16 (CCITT-FALSE) is computed on the same data + FCS,
   and the resulting value is always 1D0Fh. Note that, if during the verification, the check would have been done on data
   + CRC16 (i.e. FCS XOR FFFFh) the resulting value would have been 0000h that is the CCITT-FALSE magic check.

   +------------------------+---------+
   | CRC result width:      | 16 bits |
   +========================+=========+
   | Polynomial:            | 1021h   |
   +------------------------+---------+
   | Initial value:         | FFFFh   |
   +------------------------+---------+
   | Input data reflected:  | No      |
   +------------------------+---------+
   | Result data reflected: | No      |
   +------------------------+---------+
   | XOR value:             | 0000h   |
   +------------------------+---------+
   | Check:                 | 29B1h   |
   +------------------------+---------+
   | Magic check:           | 0000h   |
   +------------------------+---------+

   (`SRS_LIBS_08525`_)

   .. verify:: Call Function
      :id: VC_SWS_CRC_00002

      Call ``Crc_CalculateCRC16`` and check that the returned CRC value is as expected.

.. sw_req:: SWS_Crc_00054
   :id: SWS_CRC_00054
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_VRTE_CRC_LIB, PUB_VRTE_CRC_LIB

   The ``Crc_CalculateCRC16`` function of the CRC module shall provide the following CRC results:

   +----------------------------+------+
   | Data bytes (hexadecimal)   | CRC  |
   +============================+======+
   | 00 00 00 00                | 84C0 |
   +----------------------------+------+
   | F2 01 83                   | D374 |
   +----------------------------+------+
   | 0F AA 00 55                | 2023 |
   +----------------------------+------+
   | 00 FF 55 11                | B8F9 |
   +----------------------------+------+
   | 33 22 55 AA BB CC DD EE FF | F53F |
   +----------------------------+------+
   | 92 6B 55                   | 0745 |
   +----------------------------+------+
   | FF FF FF FF                | 1D0F |
   +----------------------------+------+

   (`SRS_LIBS_08525`_)

   .. verify:: Call Function
      :id: VC_SWS_CRC_00054

      Call ``Crc_CalculateCRC16`` and check that the returned CRC value is as expected.


.. _chap_3a_16_2d_bit_0x8005_polial_CRC_calion__1a6ea180:

16-bit 0x8005 polynomial CRC calculation
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_Crc_00067
   :id: SWS_CRC_00067
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_VRTE_CRC_LIB, PUB_VRTE_CRC_LIB

   The CRC module shall implement the CRC16 based on the CRC-16/ARC Standard:

   +------------------------+---------+
   | CRC result width:      | 16 bits |
   +========================+=========+
   | Polynomial:            | 8005h   |
   +------------------------+---------+
   | Initial value:         | 0000h   |
   +------------------------+---------+
   | Input data reflected:  | Yes     |
   +------------------------+---------+
   | Result data reflected: | Yes     |
   +------------------------+---------+
   | XOR value:             | 0000h   |
   +------------------------+---------+
   | Check:                 | BB3Dh   |
   +------------------------+---------+
   | Magic check:           | 0000h   |
   +------------------------+---------+

   (`SRS_LIBS_08525`_)

   .. verify:: Call Function
      :id: VC_SWS_CRC_00067

      Call ``Crc_CalculateCRC16ARC`` and check that the returned CRC value is as expected.

.. sw_req:: SWS_Crc_00068
   :id: SWS_CRC_00068
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_VRTE_CRC_LIB, PUB_VRTE_CRC_LIB

   The ``Crc_CalculateCRC16ARC`` function of the CRC module shall provide the following CRC results:

   +----------------------------+------+
   | Data bytes (hexadecimal)   | CRC  |
   +============================+======+
   | 00 00 00 00                | 0000 |
   +----------------------------+------+
   | F2 01 83                   | C2E1 |
   +----------------------------+------+
   | 0F AA 00 55                | 0BE3 |
   +----------------------------+------+
   | 00 FF 55 11                | 6CCF |
   +----------------------------+------+
   | 33 22 55 AA BB CC DD EE FF | AE98 |
   +----------------------------+------+
   | 92 6B 55                   | E24E |
   +----------------------------+------+
   | FF FF FF FF                | 9401 |
   +----------------------------+------+

   (`SRS_LIBS_08525`_)

   .. verify:: Call Function
      :id: VC_SWS_CRC_00068

      Call ``Crc_CalculateCRC16ARC`` and check that the returned CRC value is as expected.


32-bit CRC calculation
----------------------


.. _chap_3a_32_2d_bit_Ethnet_CRC_Calion__08e16e82:

32-bit Ethernet CRC Calculation
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_Crc_00003
   :id: SWS_CRC_00003
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_VRTE_CRC_LIB, PUB_VRTE_CRC_LIB

   The CRC module shall implement the CRC32 routine based on the IEEE-802.3 CRC32 Ethernet Standard:

   +------------------------+-------------+
   | CRC result width:      | 32 bits     |
   +========================+=============+
   | Polynomial:            | 04C11DB7h   |
   +------------------------+-------------+
   | Initial value:         | FFFFFFFFh   |
   +------------------------+-------------+
   | Input data reflected:  | Yes         |
   +------------------------+-------------+
   | Result data reflected: | Yes         |
   +------------------------+-------------+
   | XOR value:             | FFFFFFFFh   |
   +------------------------+-------------+
   | Check:                 | CBF43926h   |
   +------------------------+-------------+
   | Magic check:           | DEBB20E3h   |
   +------------------------+-------------+

   (`SRS_LIBS_08525`_)

   .. verify:: Call Function
      :id: VC_SWS_CRC_00003

      Call ``Crc_CalculateCRC32`` and check that the returned CRC value is as expected.

***Important note:** To match the magic check value, the CRC must be appended in little endian format, i.e. low
significant byte first. This is due to the reflections of the input and the result.

.. sw_req:: SWS_Crc_00055
   :id: SWS_CRC_00055
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_VRTE_CRC_LIB, PUB_VRTE_CRC_LIB

   The ``Crc_CalculateCRC32`` function of the CRC module shall provide the following CRC results:

   +----------------------------+----------+
   | Data bytes (hexadecimal)   | CRC      |
   +============================+==========+
   | 00 00 00 00                | 2144DF1C |
   +----------------------------+----------+
   | F2 01 83                   | 24AB9D77 |
   +----------------------------+----------+
   | 0F AA 00 55                | B6C9B287 |
   +----------------------------+----------+
   | 00 FF 55 11                | 32A06212 |
   +----------------------------+----------+
   | 33 22 55 AA BB CC DD EE FF | B0AE863D |
   +----------------------------+----------+
   | 92 6B 55                   | 9CDEA29B |
   +----------------------------+----------+
   | FF FF FF FF                | FFFFFFFF |
   +----------------------------+----------+

   (`SRS_LIBS_08525`_)

   .. verify:: Call Function
      :id: VC_SWS_CRC_00055

      Call ``Crc_CalculateCRC32`` and check that the returned CRC value is as expected.


.. _chap_3a_32_2d_bit_0xFB13_polial_CRC_calion__801e2c50:

32-bit 0xF4ACFB13 polynomial CRC calculation
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

This 32-bit CRC function is described in `DOC_Koopman_3a_2002`_. It has an advantage with respect to the Ethernet CRC -
it has a Hamming Distance of 6 up to 4kB.

.. sw_req:: SWS_Crc_00056
   :id: SWS_CRC_00056
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_VRTE_CRC_LIB, PUB_VRTE_CRC_LIB

   The CRC module shall implement the CRC32 routine using the 0xF4'AC'FB'13 polynomial:

   +------------------------+-------------------------------------+
   | CRC result width:      | 32 bits                             |
   +========================+=====================================+
   | Polynomial:            | F4'AC'FB'13h                        |
   +------------------------+-------------------------------------+
   | Initial value:         | FFFFFFFFh                           |
   +------------------------+-------------------------------------+
   | Input data reflected:  | Yes                                 |
   +------------------------+-------------------------------------+
   | Result data reflected: | Yes                                 |
   +------------------------+-------------------------------------+
   | XOR value:             | FFFFFFFFh                           |
   +------------------------+-------------------------------------+
   | Check:                 | 16'97'D0'6Ah                        |
   +------------------------+-------------------------------------+
   | Magic check*:          | 90'4C'DD'BFh                        |
   +------------------------+-------------------------------------+
   | Hamming distance:      | 6, up to 4096 bytes (including CRC) |
   +------------------------+-------------------------------------+

   (`SRS_LIBS_08525`_)

   .. verify:: Call Function
      :id: VC_SWS_CRC_00056

      Call ``Crc_CalculateCRC32P4`` and check that the returned CRC value is as expected.

***Important note:** To match the magic check value, the CRC must be appended in little endian format, i.e. low
significant byte first. This is due to the reflections of the input and the result.

There are three notations for encoding the polynomial, so to clarify, all three notations are shown:


.. _SWS_CRCLibrary__Table_18:

   +---+--------------------------------------------------------------+------------------------------------------------------+
   | 1 | Polynomial as binary                                         | 0001\`1111\`0100\`1010\`1100\`1111\`1011\`0001\`0011 |
   +---+--------------------------------------------------------------+------------------------------------------------------+
   | 2 | Normal representation with high bit                          | 01'F4'AC'FB'13h                                      |
   +---+--------------------------------------------------------------+------------------------------------------------------+
   | 3 | Normal representation                                        | F4'AC'FB'13h                                         |
   +---+--------------------------------------------------------------+------------------------------------------------------+
   | 4 | Reversed reciprocal representation (=Koopman representation) | FA'56'7D'89h                                         |
   +---+--------------------------------------------------------------+------------------------------------------------------+

Notes:

#. Normal representation with high bit = hex representation of polynomial as binary
#. Normal representation with high bit = Koopman representation \* 2 + 1

.. sw_req:: SWS_Crc_00057
   :id: SWS_CRC_00057
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_VRTE_CRC_LIB, PUB_VRTE_CRC_LIB

   The ``Crc_CalculateCRC32P4`` function of the CRC module shall provide the following CRC results:

   +----------------------------+-----------+
   | Data bytes (hexadecimal)   | CRC       |
   +============================+===========+
   | 00 00 00 00                | 6FB32240h |
   +----------------------------+-----------+
   | F2 01 83                   | 4F721A25h |
   +----------------------------+-----------+
   | 0F AA 00 55                | 20662DF8h |
   +----------------------------+-----------+
   | 00 FF 55 11                | 9BD7996Eh |
   +----------------------------+-----------+
   | 33 22 55 AA BB CC DD EE FF | A65A343Dh |
   +----------------------------+-----------+
   | 92 6B 55                   | EE688A78h |
   +----------------------------+-----------+
   | FF FF FF FF                | FFFFFFFFn |
   +----------------------------+-----------+

   (`SRS_LIBS_08525`_)

   .. verify:: Call Function
      :id: VC_SWS_CRC_00057

      Call ``Crc_CalculateCRC32P4`` and check that the returned CRC value is as expected.


64-bit CRC calculation
----------------------


64-bit ECMA polynomial CRC calculation
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

This 64-bit CRC function is described in `DOC_Wikipedia_2d_CRC64`_. It has a good hamming distance of 4, for long data
(see below).

.. sw_req:: SWS_Crc_00062
   :id: SWS_CRC_00062
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_VRTE_CRC_LIB, PUB_VRTE_CRC_LIB

   The CRC module shall implement the CRC64 routine using the 0x42'F0'E1'EB'A9'EA'36'93 polynomial:

   +------------------------+--------------------------+
   | CRC result width:      | 64 bits                  |
   +========================+==========================+
   | Polynomial:            | 42'F0'E1'EB'A9'EA'36'93h |
   +------------------------+--------------------------+
   | Initial value:         | FFFFFFFFFFFFFFFFh        |
   +------------------------+--------------------------+
   | Input data reflected:  | Yes                      |
   +------------------------+--------------------------+
   | Result data reflected: | Yes                      |
   +------------------------+--------------------------+
   | XOR value:             | FFFFFFFFFFFFFFFFh        |
   +------------------------+--------------------------+
   | Check:                 | 99'5D'C9'BB'DF'19'39'FAh |
   +------------------------+--------------------------+
   | Magic check*:          | 49'95'8C'9A'BD'7D'35'3Fh |
   +------------------------+--------------------------+
   | Hamming distance:      | 4, up to almost 8 GB     |
   +------------------------+--------------------------+

   (`SRS_LIBS_08525`_)

   .. verify:: Call Function
      :id: VC_SWS_CRC_00062

      Call ``Crc_CalculateCRC64`` and check that the returned CRC value is as expected.

***Important note:** To match the magic check value, the CRC must be appended in little endian format, i.e. low
significant byte first. This is due to the reflections of the input and the result.

There are three notations for encoding the polynomial, so to clarify, all three notations are shown:


.. _SWS_CRCLibrary__Table_21:

   +---+--------------------------------------------------------------+---------------------------------------------------------+
   | 1 | Polynomial as binary                                         | 0001'0100'0010'1111'0000'1110'0001'1110'1011'1010'1001' |
   |   |                                                              |                                                         |
   |   |                                                              | 1110'1010'0011'0110'1001'0011                           |
   +---+--------------------------------------------------------------+---------------------------------------------------------+
   | 2 | Normal representation with high bit                          | 01'42'F0'E1'EB'A9'EA'36'93h                             |
   +---+--------------------------------------------------------------+---------------------------------------------------------+
   | 3 | Normal representation                                        | 42'F0'E1'EB'A9'EA'36'93h                                |
   +---+--------------------------------------------------------------+---------------------------------------------------------+
   | 4 | Reversed reciprocal representation (=Koopman representation) | A1'78'70'F5'D4'F5'1B'49h                                |
   +---+--------------------------------------------------------------+---------------------------------------------------------+

Notes:

#. Normal representation with high bit = hex representation of polynomial as binary
#. Normal representation with high bit = Koopman representation \* 2 + 1

.. sw_req:: SWS_Crc_00063
   :id: SWS_CRC_00063
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_VRTE_CRC_LIB, PUB_VRTE_CRC_LIB

   The ``Crc_CalculateCRC64`` function of the CRC module shall provide the following CRC results:

   +----------------------------+-------------------+
   | Data bytes (hexadecimal)   | CRC               |
   +============================+===================+
   | 00 00 00 00                | F4A586351E1B9F4Bh |
   +----------------------------+-------------------+
   | F2 01 83                   | 319C27668164F1C6h |
   +----------------------------+-------------------+
   | 0F AA 00 55                | 54C5D0F7667C1575h |
   +----------------------------+-------------------+
   | 00 FF 55 11                | A63822BE7E0704E6h |
   +----------------------------+-------------------+
   | 33 22 55 AA BB CC DD EE FF | 701ECEB219A8E5D5h |
   +----------------------------+-------------------+
   | 92 6B 55                   | 5FAA96A9B59F3E4Eh |
   +----------------------------+-------------------+
   | FF FF FF FF                | FFFFFFFF00000000h |
   +----------------------------+-------------------+

   (`SRS_LIBS_08525`_)

   .. verify:: Call Function
      :id: VC_SWS_CRC_00063

      Call ``Crc_CalculateCRC64`` and check that the returned CRC value is as expected.


General behavior
================

Data blocks are passed to the CRC routines using the parameters "start address", "size" and "start value". The return
value is the CRC result.


Version check
=============

For details, refer to the chapter 5.1.8 "Version Check" in SWS_BSWGeneral.


Debugging concept
=================

None


Error Classification
====================

Section 7.2 "Error Handling" of the document "General Specification of Basic Software Modules" describes the error
handling of the Basic Software in detail. Above all, it constitutes a classification scheme consisting of five error
types which may occur in BSW modules.

Based on this foundation, the following section specifies particular errors arranged in the respective subsections
below.


Development Errors
------------------

There are no development errors.


Runtime Errors
--------------

There are no runtime errors.


Transient Faults
----------------

There are no transient faults.


Production Errors
-----------------

There are no production errors.


Extended Production Errors
--------------------------

There are no extended production errors.


*****************
API specification
*****************


Imported types
==============

In this chapter, all types included from the following modules are listed:

.. sw_req:: SWS_Crc_00018
   :id: SWS_CRC_00018
   :status: rejected
   :reject_reason: ARA use C++ standard types
   :safety_level: QM
   :securityrelevant: False

   +------------+-----------------+-------------------------+
   | **Module** | **Header File** | **Imported Type**       |
   +============+=================+=========================+
   | Std        | Std_Types.h     | ``Std_VersionInfoType`` |
   +------------+-----------------+-------------------------+


Type definitions
================

None.


Function definitions
====================

.. sw_req:: SWS_Crc_00013
   :id: SWS_CRC_00013
   :status: rejected
   :reject_reason: Not relevant to ARA use case.
   :safety_level: QM
   :securityrelevant: False

   If CRC routines are to be used as a library, the CRC modules' implementer shall develop the CRC module in a way that
   only those parts of the CRC code that are used by other modules are linked into the final binary.


.. sw_req:: SWS_Crc_00072
   :id: SWS_CRC_00072
   :status: rejected
   :reject_reason: BSW does not exist in ARA.
   :safety_level: QM
   :securityrelevant: False

   The CRC library functions shall not call any BSW modules functions (e.g. the DET).

   (`SRS_LIBS_00018`_)


.. sw_req:: SWS_Crc_00014
   :id: SWS_CRC_00014
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_VRTE_CRC_LIB, PUB_VRTE_CRC_LIB

   The CRC function (with parameter *Crc_IsFirstCall* = TRUE) shall do the following operations:

   #. As 'Initial value' of the CRC computation, uses the attribute 'Initial value' of the polynomial:

      \ :math:`Crc = PolynomialInitVal`

   #. If the attribute 'Input data reflected' of the polynomial is TRUE, then reflects input data (byte per byte) obtained
      via parameters *Crc_DataPtr* and *Crc_Length*:

      \ :math:`Data = \mathrm{reflect}_8 (Data) \textrm{ (in the case 'Input data reflected' is TRUE)}`

   #. Compute the CRC over the data, the last CRC and the CRC polynomial:

      \ :math:`Crc = f(Data, Crc, Polynomial)`

   #. Execute the XOR operation between crc and 'XOR value' of the polynomial:

      \ :math:`Crc = Crc \oplus PolynomialXORVal`

   #. If the attribute 'Result data reflected' of the polynomial is TRUE, then reflect the CRC (over 8, 16 or 32 bits,
      depending on the CRC size):

      \ :math:`Crc = reflect_{Crc size} (Crc) \textrm{ (in the case 'Result data reflected' is TRUE)}`

   #. The CRC is returned:

      \ :math:`return\;Crc`


   Steps 2 and 3 are performed as long as data are available

   .. verify:: Call each CRC function with parameter *Crc_IsFirstCall* = TRUE.
      :id: VC_SWS_CRC_00014

      Call each CRC function with parameter *Crc_IsFirstCall* = TRUE and check that the returned CRC value is as expected.

.. sw_req:: SWS_Crc_00041
   :id: SWS_CRC_00041
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_VRTE_CRC_LIB, PUB_VRTE_CRC_LIB

   The CRC function (with parameter *Crc_IsFirstCall* = FALSE) shall do the following operations:

   #. As 'Initial value' of the CRC computation, uses the parameter Crc_StartValueX (where X is 8, 8H2F, 16, 32, P4 or 64)
      that should be the CRC result of the last call. The result is then XORed with 'XOR value' and reflected if 'Result data
      reflected' of the polynomial is TRUE:

      \ :math:`Crc = Crc\_StartValueX \oplus PolynomialXORVal`

      \ :math:`Crc = \mathrm{reflect}_{Crc size} (Crc) \textrm{ (in the case 'Result data reflected' is TRUE)}`


   Steps 2 to 6 are identical to [:need:`SWS_CRC_00014`].

   .. verify:: Call each CRC function with parameter *Crc_IsFirstCall* = FALSE.
      :id: VC_SWS_CRC_00041

      Call each CRC function with parameter *Crc_IsFirstCall* = FALSE and check that the returned CRC value is as expected.

Usage of CRC functions:

For the first or the unique call the user of a CRC function shall:

#. give a pointer to the data (\ *Crc_DataPtr*\ )
#. give the number of bytes of data (\ *Crc_Length*\ )
#. give the *Crc_StartValueX* parameter a don't care value (the initialization value is known by the chosen algorithm)
#. give the *Crc_IsFirstCall* parameter the value TRUE to inform the library that it is the first or unique call
#. call the CRC function
#. get the CRC

For the subsequent calls the user has to:

#. give a pointer to the data (\ *Crc_DataPtr*\ )
#. give the number of bytes of data (\ *Crc_Length*\ )
#. give the *Crc_StartValueX* parameter (X is 8, 8H2F, 16, 32, P4 or 64) the *CRC result of the previous call*
#. give the *Crc_IsFirstCall* parameter the value *FALSE* to inform the library that it is not the first call
#. call the CRC function
#. get the CRC

.. note::

   _`CRC8_20_SAEJ1850`

   Calculation of CRC8: calculation of CRC8 SAEJ1850, over one of test patterns defined by SAE J1850 specification (00h,
   FFh, 55h, 11h results with CRC B8h)

   resultSAE shall be equal to B8h

   resultSAE shall be also equal to B8h

.. note::

   _`CRC8_20_SAE_20_J1850`

   Calculation of CRC8: calculation of that is not compatible with SAE J1850, but it is compatible with AUTOSAR releases
   before R4.0:

   resultRel3 contains the same value as computed by AUTOSAR R3.2 CRC8.

   resultRel3 contains also the same value as computed by AUTOSAR R3.2 CRC8.

.. note::

   _`CRC32_20_Ethernet_20_Standard`

   Calculation of CRC32 Ethernet Standard (see detailed parameters in [:need:`SWS_CRC_00003`]) over data bytes 01h 02h 03h
   04h 05h 06h 07h 08h:

   The following C-code example shows that the caller modifies the start value by using the previous result (without any
   rework) and indicates that it is no more the first call:


8-bit CRC Calculation
---------------------


.. _chap_3a_8_2d_bit_SAE_J1850_CRC_Calion__9702112f:

8-bit SAE J1850 CRC Calculation
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_Crc_00031
   :id: SWS_CRC_00031
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_VRTE_CRC_LIB, PUB_VRTE_CRC_LIB

   +------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Service Name**       | Crc_CalculateCRC8\ _`Crc_CalculateCRC8`                                                                                                                                          |
   +------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax**             |                                                                                                                                                                                  |
   |                        | .. code-block::                                                                                                                                                                  |
   |                        |                                                                                                                                                                                  |
   |                        |    uint8 Crc_CalculateCRC8 (                                                                                                                                                     |
   |                        |      const uint8* Crc_DataPtr,                                                                                                                                                   |
   |                        |      uint32 Crc_Length,                                                                                                                                                          |
   |                        |      uint8 Crc_StartValue8,                                                                                                                                                      |
   |                        |      boolean Crc_IsFirstCall                                                                                                                                                     |
   |                        |    )                                                                                                                                                                             |
   |                        |                                                                                                                                                                                  |
   +------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Service ID [hex]**   | 0x01                                                                                                                                                                             |
   +------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Sync/Async**         | Synchronous                                                                                                                                                                      |
   +------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Reentrancy**         | Reentrant                                                                                                                                                                        |
   +------------------------+-------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in)**    | Crc_DataPtr\ _`Crc_CalculateCRC8.Crc_DataPtr`         | Pointer to start address of data block to be calculated.                                                                 |
   +                        +-------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   |                        | Crc_Length\ _`Crc_CalculateCRC8.Crc_Length`           | Length of data block to be calculated in bytes.                                                                          |
   +                        +-------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   |                        | Crc_StartValue8\ _`Crc_CalculateCRC8.Crc_StartValue8` | Start value when the algorithm starts.                                                                                   |
   +                        +-------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   |                        | Crc_IsFirstCall\ _`Crc_CalculateCRC8.Crc_IsFirstCall` | TRUE: First call in a sequence or individual CRC calculation; start from initial value, ignore Crc_StartValue8. FALSE:   |
   |                        |                                                       | Subsequent call in a call sequence; Crc_StartValue8 is interpreted to be the return value of the previous function call. |
   +------------------------+-------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (inout)** | None                                                                                                                                                                             |
   +------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (out)**   | None                                                                                                                                                                             |
   +------------------------+-------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Return value**       | ``uint8``                                             | 8 bit result of CRC calculation.                                                                                         |
   +------------------------+-------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Description**        | This service makes a CRC8 calculation on Crc_Length data bytes, with SAE J1850 parameters                                                                                        |
   +------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Available via**      | Crc.h                                                                                                                                                                            |
   +------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`SRS_LIBS_00005`_, `SRS_LIBS_00009`_, `SRS_LIBS_00011`_, `SRS_LIBS_08521`_)

   .. verify:: Call Function
      :id: VC_SWS_CRC_00031

      Call ``Crc_CalculateCRC8`` and check that the returned CRC value is as expected.

.. sw_req:: SWS_Crc_00032
   :id: SWS_CRC_00032
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_VRTE_CRC_LIB, PUB_VRTE_CRC_LIB

   The function ``Crc_CalculateCRC8`` shall perform a CRC8 calculation using polynomial 0x1D on
   `Crc_CalculateCRC8.Crc_Length`_ data bytes, pointed to by `Crc_CalculateCRC8.Crc_DataPtr`_, with the starting value of
   `Crc_CalculateCRC8.Crc_StartValue8`_.

   (`SRS_LIBS_08525`_)

   .. verify:: Call Function
      :id: VC_SWS_CRC_00032

      Call ``Crc_CalculateCRC8`` and check that the returned CRC value is as expected.

.. sw_req:: SWS_Crc_00033
   :id: SWS_CRC_00033
   :status: rejected
   :reject_reason: VRTE_CRC_LIB is a software-only implementation
   :safety_level: QM
   :securityrelevant: False

   If the CRC calculation within the function ``Crc_CalculateCRC8`` is performed by hardware, then the CRC module's
   implementer shall ensure reentrancy of this function by implementing a (software based) locking mechanism.

   (`SRS_LIBS_08518`_, `SRS_LIBS_08526`_)


Note: If large data blocks have to be calculated (>32 bytes, depending on performance of processor platform), the table
based calculation method should be configured for the function ``Crc_CalculateCRC8`` in order to decrease the
calculation time.

The function ``Crc_CalculateCRC8`` requires specification of configuration parameters defined in `CrcGeneral.Crc8Mode`_.


.. _chap_3a_8_2d_bit_0x2F_polial_CRC_Calion__05726cc5:

8-bit 0x2F polynomial CRC Calculation
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_Crc_00043
   :id: SWS_CRC_00043
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_VRTE_CRC_LIB, PUB_VRTE_CRC_LIB

   +------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Service Name**       | Crc_CalculateCRC8H2F\ _`Crc_CalculateCRC8H2F`                                                                                                                                        |
   +------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax**             |                                                                                                                                                                                      |
   |                        | .. code-block::                                                                                                                                                                      |
   |                        |                                                                                                                                                                                      |
   |                        |    uint8 Crc_CalculateCRC8H2F (                                                                                                                                                      |
   |                        |      const uint8* Crc_DataPtr,                                                                                                                                                       |
   |                        |      uint32 Crc_Length,                                                                                                                                                              |
   |                        |      uint8 Crc_StartValue8H2F,                                                                                                                                                       |
   |                        |      boolean Crc_IsFirstCall                                                                                                                                                         |
   |                        |    )                                                                                                                                                                                 |
   |                        |                                                                                                                                                                                      |
   +------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Service ID [hex]**   | 0x05                                                                                                                                                                                 |
   +------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Sync/Async**         | Synchronous                                                                                                                                                                          |
   +------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Reentrancy**         | Reentrant                                                                                                                                                                            |
   +------------------------+----------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in)**    | Crc_DataPtr\ _`Crc_CalculateCRC8H2F.Crc_DataPtr`               | Pointer to start address of data block to be calculated.                                                            |
   +                        +----------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------+
   |                        | Crc_Length\ _`Crc_CalculateCRC8H2F.Crc_Length`                 | Length of data block to be calculated in bytes.                                                                     |
   +                        +----------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------+
   |                        | Crc_StartValue8H2F\ _`Crc_CalculateCRC8H2F.Crc_StartValue8H2F` | Start value when the algorithm starts.                                                                              |
   +                        +----------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------+
   |                        | Crc_IsFirstCall\ _`Crc_CalculateCRC8H2F.Crc_IsFirstCall`       | TRUE: First call in a sequence or individual CRC calculation; start from initial value, ignore Crc_StartValue8H2F.  |
   |                        |                                                                | FALSE: Subsequent call in a call sequence; Crc_StartValue8H2F is interpreted to be the return value of the previous |
   |                        |                                                                | function call.                                                                                                      |
   +------------------------+----------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------+
   | **Parameters (inout)** | None                                                                                                                                                                                 |
   +------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (out)**   | None                                                                                                                                                                                 |
   +------------------------+----------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------+
   | **Return value**       | ``uint8``                                                      | 8 bit result of CRC calculation.                                                                                    |
   +------------------------+----------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------+
   | **Description**        | This service makes a CRC8 calculation with the Polynomial 0x2F on Crc_Length                                                                                                         |
   +------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Available via**      | Crc.h                                                                                                                                                                                |
   +------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`SRS_LIBS_00005`_, `SRS_LIBS_00009`_, `SRS_LIBS_00011`_, `SRS_LIBS_08521`_)

   .. verify:: Call Function
      :id: VC_SWS_CRC_00043

      Call ``Crc_CalculateCRC8H2F`` and check that the returned CRC value is as expected.

.. sw_req:: SWS_Crc_00044
   :id: SWS_CRC_00044
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_VRTE_CRC_LIB, PUB_VRTE_CRC_LIB

   The function ``Crc_CalculateCRC8H2F`` shall perform a CRC8 calculation with the polynomial 0x2F on
   `Crc_CalculateCRC8H2F.Crc_Length`_ data bytes, pointed to by `Crc_CalculateCRC8H2F.Crc_DataPtr`_, with the starting
   value of `Crc_CalculateCRC8H2F.Crc_StartValue8H2F`_.

   (`SRS_LIBS_08525`_)

   .. verify:: Call Function
      :id: VC_SWS_CRC_00044

      Call ``Crc_CalculateCRC8H2F`` and check that the returned CRC value is as expected.

.. sw_req:: SWS_Crc_00045
   :id: SWS_CRC_00045
   :status: rejected
   :reject_reason: VRTE_CRC_LIB is a software-only implementation
   :safety_level: QM
   :securityrelevant: False

   If the CRC calculation within the function ``Crc_CalculateCRC8H2F`` is performed by hardware, then the CRC module's
   implementer shall ensure reentrancy of this function by implementing a (software based) locking mechanism.

   (`SRS_LIBS_08518`_, `SRS_LIBS_08526`_)


Note: If large data blocks have to be calculated (>32 bytes, depending on performance of processor platform), the table
based calculation method should be configured for the function ``Crc_CalculateCRC8H2F`` in order to decrease the
calculation time.

The function ``Crc_CalculateCRC8H2F`` requires specification of configuration parameters defined
`CrcGeneral.Crc8H2FMode`_.


16-bit CRC Calculation
----------------------


.. _chap_3a_16_2d_bit_CCILSE_CRC16__082de26e:

16-bit CCITT-FALSE CRC16
^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_Crc_00019
   :id: SWS_CRC_00019
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_VRTE_CRC_LIB, PUB_VRTE_CRC_LIB

   +------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Service Name**       | Crc_CalculateCRC16\ _`Crc_CalculateCRC16`                                                                                                                                          |
   +------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax**             |                                                                                                                                                                                    |
   |                        | .. code-block::                                                                                                                                                                    |
   |                        |                                                                                                                                                                                    |
   |                        |    uint16 Crc_CalculateCRC16 (                                                                                                                                                     |
   |                        |      const uint8* Crc_DataPtr,                                                                                                                                                     |
   |                        |      uint32 Crc_Length,                                                                                                                                                            |
   |                        |      uint16 Crc_StartValue16,                                                                                                                                                      |
   |                        |      boolean Crc_IsFirstCall                                                                                                                                                       |
   |                        |    )                                                                                                                                                                               |
   |                        |                                                                                                                                                                                    |
   +------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Service ID [hex]**   | 0x02                                                                                                                                                                               |
   +------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Sync/Async**         | Synchronous                                                                                                                                                                        |
   +------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Reentrancy**         | Reentrant                                                                                                                                                                          |
   +------------------------+----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in)**    | Crc_DataPtr\ _`Crc_CalculateCRC16.Crc_DataPtr`           | Pointer to start address of data block to be calculated.                                                                |
   +                        +----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   |                        | Crc_Length\ _`Crc_CalculateCRC16.Crc_Length`             | Length of data block to be calculated in bytes.                                                                         |
   +                        +----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   |                        | Crc_StartValue16\ _`Crc_CalculateCRC16.Crc_StartValue16` | Start value when the algorithm starts.                                                                                  |
   +                        +----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   |                        | Crc_IsFirstCall\ _`Crc_CalculateCRC16.Crc_IsFirstCall`   | TRUE: First call in a sequence or individual CRC calculation; start from initial value, ignore Crc_StartValue16. FALSE: |
   |                        |                                                          | Subsequent call in a call sequence; Crc_StartValue16 is interpreted to be the return value of the previous function     |
   |                        |                                                          | call.                                                                                                                   |
   +------------------------+----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (inout)** | None                                                                                                                                                                               |
   +------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (out)**   | None                                                                                                                                                                               |
   +------------------------+----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Return value**       | ``uint16``                                               | 16 bit result of CRC calculation.                                                                                       |
   +------------------------+----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Description**        | This service makes a CRC16 calculation on Crc_Length data bytes.                                                                                                                   |
   +------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Available via**      | Crc.h                                                                                                                                                                              |
   +------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`SRS_LIBS_00005`_, `SRS_LIBS_00009`_, `SRS_LIBS_00011`_, `SRS_LIBS_08521`_)

   .. verify:: Call Function
      :id: VC_SWS_CRC_00019

      Call ``Crc_CalculateCRC16`` and check that the returned CRC value is as expected.

.. sw_req:: SWS_Crc_00015
   :id: SWS_CRC_00015
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_VRTE_CRC_LIB, PUB_VRTE_CRC_LIB

   The function ``Crc_CalculateCRC16`` shall perform a CRC16 calculation using polynomial 0x1021 on
   `Crc_CalculateCRC16.Crc_Length`_ data bytes, pointed to by `Crc_CalculateCRC16.Crc_DataPtr`_, with the starting value
   of `Crc_CalculateCRC16.Crc_StartValue16`_.

   (`SRS_LIBS_08525`_)

   .. verify:: Call Function
      :id: VC_SWS_CRC_00015

      Call ``Crc_CalculateCRC16`` and check that the returned CRC value is as expected.

.. sw_req:: SWS_Crc_00009
   :id: SWS_CRC_00009
   :status: rejected
   :reject_reason: VRTE_CRC_LIB is a software-only implementation
   :safety_level: QM
   :securityrelevant: False

   If the CRC calculation within the function ``Crc_CalculateCRC16`` is performed by hardware, then the CRC module's
   implementer shall ensure reentrancy of this function by implementing a (software based) locking mechanism.

   (`SRS_LIBS_08518`_, `SRS_LIBS_08526`_)


Note: If large data blocks have to be calculated (>32 bytes, depending on performance of processor platform), the table
based calculation method should be configured for the function ``Crc_CalculateCRC16`` in order to decrease the
calculation time.

The function ``Crc_CalculateCRC16`` requires specification of configuration parameters defined in
`CrcGeneral.Crc16Mode`_.


.. _chap_3a_16_2d_bit_0x8005_polial_CRC_calion__9701e65a:

16-bit 0x8005 polynomial CRC calculation
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_Crc_00071
   :id: SWS_CRC_00071
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_VRTE_CRC_LIB, PUB_VRTE_CRC_LIB

   +------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Service Name**       | Crc_CalculateCRC16ARC\ _`Crc_CalculateCRC16ARC`                                                                                                                                       |
   +------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax**             |                                                                                                                                                                                       |
   |                        | .. code-block::                                                                                                                                                                       |
   |                        |                                                                                                                                                                                       |
   |                        |    uint16 Crc_CalculateCRC16ARC (                                                                                                                                                     |
   |                        |      const uint8* Crc_DataPtr,                                                                                                                                                        |
   |                        |      uint32 Crc_Length,                                                                                                                                                               |
   |                        |      uint16 Crc_StartValue16,                                                                                                                                                         |
   |                        |      boolean Crc_IsFirstCall                                                                                                                                                          |
   |                        |    )                                                                                                                                                                                  |
   |                        |                                                                                                                                                                                       |
   +------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Service ID [hex]**   | 0x08                                                                                                                                                                                  |
   +------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Sync/Async**         | Synchronous                                                                                                                                                                           |
   +------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Reentrancy**         | Reentrant                                                                                                                                                                             |
   +------------------------+-------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in)**    | Crc_DataPtr\ _`Crc_CalculateCRC16ARC.Crc_DataPtr`           | Pointer to start address of data block to be calculated.                                                                |
   +                        +-------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   |                        | Crc_Length\ _`Crc_CalculateCRC16ARC.Crc_Length`             | Length of data block to be calculated in bytes.                                                                         |
   +                        +-------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   |                        | Crc_StartValue16\ _`Crc_CalculateCRC16ARC.Crc_StartValue16` | Start value when the algorithm starts.                                                                                  |
   +                        +-------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   |                        | Crc_IsFirstCall\ _`Crc_CalculateCRC16ARC.Crc_IsFirstCall`   | TRUE: First call in a sequence or individual CRC calculation; start from initial value, ignore Crc_StartValue16. FALSE: |
   |                        |                                                             | Subsequent call in a call sequence; Crc_StartValue16 is interpreted to be the return value of the previous function     |
   |                        |                                                             | call.                                                                                                                   |
   +------------------------+-------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (inout)** | None                                                                                                                                                                                  |
   +------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (out)**   | None                                                                                                                                                                                  |
   +------------------------+-------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Return value**       | ``uint16``                                                  | 16 bit result of CRC calculation.                                                                                       |
   +------------------------+-------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Description**        | This service makes a CRC16 calculation on Crc_Length data bytes, using the polynomial 0x8005.                                                                                         |
   +------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Available via**      | Crc.h                                                                                                                                                                                 |
   +------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`SRS_LIBS_00005`_, `SRS_LIBS_00009`_, `SRS_LIBS_00011`_, `SRS_LIBS_08521`_)

   .. verify:: Call Function
      :id: VC_SWS_CRC_00071

      Call ``Crc_CalculateCRC16ARC`` and check that the returned CRC value is as expected.

.. sw_req:: SWS_Crc_00069
   :id: SWS_CRC_00069
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_VRTE_CRC_LIB, PUB_VRTE_CRC_LIB

   The function ``Crc_CalculateCRC16ARC`` shall perform a CRC16 calculation using polynomial 0x8005 on
   `Crc_CalculateCRC16ARC.Crc_Length`_ data bytes, pointed to by `Crc_CalculateCRC16ARC.Crc_DataPtr`_, with the starting
   value of `Crc_CalculateCRC16ARC.Crc_StartValue16`_.

   (`SRS_LIBS_08525`_)

   .. verify:: Call Function
      :id: VC_SWS_CRC_00069

      Call ``Crc_CalculateCRC16ARC`` and check that the returned CRC value is as expected.

.. sw_req:: SWS_Crc_00070
   :id: SWS_CRC_00070
   :status: rejected
   :reject_reason: VRTE_CRC_LIB is a software-only implementation
   :safety_level: QM
   :securityrelevant: False

   If the CRC calculation within the function ``Crc_CalculateCRC16ARC`` is performed by hardware, then the CRC module's
   implementer shall ensure reentrancy of this function by implementing a (software based) locking mechanism.

   (`SRS_LIBS_08518`_, `SRS_LIBS_08526`_)


Note: If large data blocks have to be calculated (>32 bytes, depending on performance of processor platform), the table
based calculation method should be configured for the function ``Crc_CalculateCRC16ARC`` in order to decrease the
calculation time.

The function ``Crc_CalculateCRC16ARC`` requires specification of configuration parameters defined in
`CrcGeneral.Crc16ARCMode`_.


32-bit CRC Calculation
----------------------


.. _chap_3a_32_2d_bit_Ethnet_CRC_Calion__f4e267be:

32-bit Ethernet CRC Calculation
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_Crc_00020
   :id: SWS_CRC_00020
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_VRTE_CRC_LIB, PUB_VRTE_CRC_LIB

   +------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Service Name**       | Crc_CalculateCRC32\ _`Crc_CalculateCRC32`                                                                                                                                          |
   +------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax**             |                                                                                                                                                                                    |
   |                        | .. code-block::                                                                                                                                                                    |
   |                        |                                                                                                                                                                                    |
   |                        |    uint32 Crc_CalculateCRC32 (                                                                                                                                                     |
   |                        |      const uint8* Crc_DataPtr,                                                                                                                                                     |
   |                        |      uint32 Crc_Length,                                                                                                                                                            |
   |                        |      uint32 Crc_StartValue32,                                                                                                                                                      |
   |                        |      boolean Crc_IsFirstCall                                                                                                                                                       |
   |                        |    )                                                                                                                                                                               |
   |                        |                                                                                                                                                                                    |
   +------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Service ID [hex]**   | 0x03                                                                                                                                                                               |
   +------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Sync/Async**         | Synchronous                                                                                                                                                                        |
   +------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Reentrancy**         | Reentrant                                                                                                                                                                          |
   +------------------------+----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in)**    | Crc_DataPtr\ _`Crc_CalculateCRC32.Crc_DataPtr`           | Pointer to start address of data block to be calculated.                                                                |
   +                        +----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   |                        | Crc_Length\ _`Crc_CalculateCRC32.Crc_Length`             | Length of data block to be calculated in bytes.                                                                         |
   +                        +----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   |                        | Crc_StartValue32\ _`Crc_CalculateCRC32.Crc_StartValue32` | Start value when the algorithm starts.                                                                                  |
   +                        +----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   |                        | Crc_IsFirstCall\ _`Crc_CalculateCRC32.Crc_IsFirstCall`   | TRUE: First call in a sequence or individual CRC calculation; start from initial value, ignore Crc_StartValue32. FALSE: |
   |                        |                                                          | Subsequent call in a call sequence; Crc_StartValue32 is interpreted to be the return value of the previous function     |
   |                        |                                                          | call.                                                                                                                   |
   +------------------------+----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (inout)** | None                                                                                                                                                                               |
   +------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (out)**   | None                                                                                                                                                                               |
   +------------------------+----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Return value**       | ``uint32``                                               | 32 bit result of CRC calculation.                                                                                       |
   +------------------------+----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Description**        | This service makes a CRC32 calculation on Crc_Length data bytes.                                                                                                                   |
   +------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Available via**      | Crc.h                                                                                                                                                                              |
   +------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`SRS_LIBS_00005`_, `SRS_LIBS_00009`_, `SRS_LIBS_00011`_, `SRS_LIBS_08521`_)

   .. verify:: Call Function
      :id: VC_SWS_CRC_00020

      Call ``Crc_CalculateCRC32`` and check that the returned CRC value is as expected.

.. sw_req:: SWS_Crc_00016
   :id: SWS_CRC_00016
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_VRTE_CRC_LIB, PUB_VRTE_CRC_LIB

   The function ``Crc_CalculateCRC32`` shall perform a CRC32 calculation using polynomial 0x04C11DB7 on
   `Crc_CalculateCRC32.Crc_Length`_ data bytes, pointed to by `Crc_CalculateCRC32.Crc_DataPtr`_, with the starting value
   of `Crc_CalculateCRC32.Crc_StartValue32`_.

   (`SRS_LIBS_08525`_)

   .. verify:: Call Function
      :id: VC_SWS_CRC_00016

      Call ``Crc_CalculateCRC32`` and check that the returned CRC value is as expected.

.. sw_req:: SWS_Crc_00010
   :id: SWS_CRC_00010
   :status: rejected
   :reject_reason: VRTE_CRC_LIB is a software-only implementation
   :safety_level: QM
   :securityrelevant: False

   If the CRC calculation within the function ``Crc_CalculateCRC32`` is performed by hardware, then the CRC module's
   implementer shall ensure reentrancy of this function by implementing a (software based) locking mechanism.

   (`SRS_LIBS_08518`_, `SRS_LIBS_08526`_)


Note: If large data blocks have to be calculated (>32 bytes, depending on performance of processor platform), the table
based calculation method should be configured for the function ``Crc_CalculateCRC32`` in order to decrease the
calculation time.

The function ``Crc_CalculateCRC32`` requires specification of configuration parameters defined in
`CrcGeneral.Crc32Mode`_.


.. _chap_3a_32_2d_bit_0xFB13_polial_CRC_calion__66060784:

32-bit 0xF4ACFB13 polynomial CRC calculation
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_Crc_00058
   :id: SWS_CRC_00058
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_VRTE_CRC_LIB, PUB_VRTE_CRC_LIB

   +------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Service Name**       | Crc_CalculateCRC32P4\ _`Crc_CalculateCRC32P4`                                                                                                                                        |
   +------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax**             |                                                                                                                                                                                      |
   |                        | .. code-block::                                                                                                                                                                      |
   |                        |                                                                                                                                                                                      |
   |                        |    uint32 Crc_CalculateCRC32P4 (                                                                                                                                                     |
   |                        |      const uint8* Crc_DataPtr,                                                                                                                                                       |
   |                        |      uint32 Crc_Length,                                                                                                                                                              |
   |                        |      uint32 Crc_StartValue32,                                                                                                                                                        |
   |                        |      boolean Crc_IsFirstCall                                                                                                                                                         |
   |                        |    )                                                                                                                                                                                 |
   |                        |                                                                                                                                                                                      |
   +------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Service ID [hex]**   | 0x06                                                                                                                                                                                 |
   +------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Sync/Async**         | Synchronous                                                                                                                                                                          |
   +------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Reentrancy**         | Reentrant                                                                                                                                                                            |
   +------------------------+------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in)**    | Crc_DataPtr\ _`Crc_CalculateCRC32P4.Crc_DataPtr`           | Pointer to start address of data block to be calculated.                                                                |
   +                        +------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   |                        | Crc_Length\ _`Crc_CalculateCRC32P4.Crc_Length`             | Length of data block to be calculated in bytes.                                                                         |
   +                        +------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   |                        | Crc_StartValue32\ _`Crc_CalculateCRC32P4.Crc_StartValue32` | Start value when the algorithm starts.                                                                                  |
   +                        +------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   |                        | Crc_IsFirstCall\ _`Crc_CalculateCRC32P4.Crc_IsFirstCall`   | TRUE: First call in a sequence or individual CRC calculation; start from initial value, ignore Crc_StartValue32. FALSE: |
   |                        |                                                            | Subsequent call in a call sequence; Crc_StartValue32 is interpreted to be the return value of the previous function     |
   |                        |                                                            | call.                                                                                                                   |
   +------------------------+------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (inout)** | None                                                                                                                                                                                 |
   +------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (out)**   | None                                                                                                                                                                                 |
   +------------------------+------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Return value**       | ``uint32``                                                 | 32 bit result of CRC calculation.                                                                                       |
   +------------------------+------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Description**        | This service makes a CRC32 calculation on Crc_Length data bytes, using the polynomial 0xF4ACFB13.                                                                                    |
   |                        |                                                                                                                                                                                      |
   |                        | This CRC routine is used by E2E Profile 4.                                                                                                                                           |
   +------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Available via**      | Crc.h                                                                                                                                                                                |
   +------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`SRS_LIBS_00005`_, `SRS_LIBS_00009`_, `SRS_LIBS_00011`_, `SRS_LIBS_08521`_)

   .. verify:: Call Function
      :id: VC_SWS_CRC_00058

      Call ``Crc_CalculateCRC32P4`` and check that the returned CRC value is as expected.

.. sw_req:: SWS_Crc_00059
   :id: SWS_CRC_00059
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_VRTE_CRC_LIB, PUB_VRTE_CRC_LIB

   The function ``Crc_CalculateCRC32P4`` shall perform a CRC32 calculation using polynomial 0xF4ACFB13 on
   `Crc_CalculateCRC32P4.Crc_Length`_ data bytes, pointed to by `Crc_CalculateCRC32P4.Crc_DataPtr`_, with the starting
   value of `Crc_CalculateCRC32P4.Crc_StartValue32`_.

   (`SRS_LIBS_08525`_)

   .. verify:: Call Function
      :id: VC_SWS_CRC_00059

      Call ``Crc_CalculateCRC32P4`` and check that the returned CRC value is as expected.

.. sw_req:: SWS_Crc_00060
   :id: SWS_CRC_00060
   :status: rejected
   :reject_reason: VRTE_CRC_LIB is a software-only implementation
   :safety_level: QM
   :securityrelevant: False

   If the CRC calculation within the function ``Crc_CalculateCRC32P4`` is performed by hardware, then the CRC module's
   implementer shall ensure reentrancy of this function by implementing a (software based) locking mechanism.

   (`SRS_LIBS_08518`_, `SRS_LIBS_08526`_)


Note: If large data blocks have to be calculated (>32 bytes, depending on performance of processor platform), the (1)
hardware supported CRC calculation or (2) table based calculation method, should be configured for the function
``Crc_CalculateCRC32P4`` in order to decrease the calculation time.

The function ``Crc_CalculateCRC32P4`` requires specification of configuration parameters defined in
`CrcGeneral.Crc32P4Mode`_.


64-bit CRC Calculation
----------------------


64-bit 0x42F0E1EBA9EA3693 polynomial CRC calculation
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_Crc_00061
   :id: SWS_CRC_00061
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_VRTE_CRC_LIB, PUB_VRTE_CRC_LIB

   +------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Service Name**       | Crc_CalculateCRC64\ _`Crc_CalculateCRC64`                                                                                                                                          |
   +------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax**             |                                                                                                                                                                                    |
   |                        | .. code-block::                                                                                                                                                                    |
   |                        |                                                                                                                                                                                    |
   |                        |    uint64 Crc_CalculateCRC64 (                                                                                                                                                     |
   |                        |      const uint8* Crc_DataPtr,                                                                                                                                                     |
   |                        |      uint32 Crc_Length,                                                                                                                                                            |
   |                        |      uint64 Crc_StartValue64,                                                                                                                                                      |
   |                        |      boolean Crc_IsFirstCall                                                                                                                                                       |
   |                        |    )                                                                                                                                                                               |
   |                        |                                                                                                                                                                                    |
   +------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Service ID [hex]**   | 0x07                                                                                                                                                                               |
   +------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Sync/Async**         | Synchronous                                                                                                                                                                        |
   +------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Reentrancy**         | Reentrant                                                                                                                                                                          |
   +------------------------+----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in)**    | Crc_DataPtr\ _`Crc_CalculateCRC64.Crc_DataPtr`           | Pointer to start address of data block to be calculated.                                                                |
   +                        +----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   |                        | Crc_Length\ _`Crc_CalculateCRC64.Crc_Length`             | Length of data block to be calculated in bytes.                                                                         |
   +                        +----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   |                        | Crc_StartValue64\ _`Crc_CalculateCRC64.Crc_StartValue64` | Start value when the algorithm starts.                                                                                  |
   +                        +----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   |                        | Crc_IsFirstCall\ _`Crc_CalculateCRC64.Crc_IsFirstCall`   | TRUE: First call in a sequence or individual CRC calculation; start from initial value, ignore Crc_StartValue64. FALSE: |
   |                        |                                                          | Subsequent call in a call sequence; Crc_StartValue64 is interpreted to be the return value of the previous function     |
   |                        |                                                          | call.                                                                                                                   |
   +------------------------+----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (inout)** | None                                                                                                                                                                               |
   +------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (out)**   | None                                                                                                                                                                               |
   +------------------------+----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Return value**       | ``uint64``                                               | 64 bit result of CRC calculation.                                                                                       |
   +------------------------+----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Description**        | This service makes a CRC64 calculation on Crc_Length data bytes, using the polynomial 0x42F0E1EBA9EA3693.                                                                          |
   |                        |                                                                                                                                                                                    |
   |                        | This CRC routine is used by E2E Profile 7.                                                                                                                                         |
   +------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Available via**      | Crc.h                                                                                                                                                                              |
   +------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`SRS_LIBS_00005`_, `SRS_LIBS_00009`_, `SRS_LIBS_00011`_, `SRS_LIBS_08521`_)

   .. verify:: Call Function
      :id: VC_SWS_CRC_00061

      Call ``Crc_CalculateCRC64`` and check that the returned CRC value is as expected.

.. sw_req:: SWS_Crc_00064
   :id: SWS_CRC_00064
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_VRTE_CRC_LIB, PUB_VRTE_CRC_LIB

   The function ``Crc_CalculateCRC64`` shall perform a CRC64 calculation using polynomial 0x42F0E1EBA9EA3693 on
   `Crc_CalculateCRC64.Crc_Length`_ data bytes, pointed to by `Crc_CalculateCRC64.Crc_DataPtr`_, with the starting value
   of `Crc_CalculateCRC64.Crc_StartValue64`_.

   (`SRS_LIBS_08525`_)

   .. verify:: Call Function
      :id: VC_SWS_CRC_00064

      Call ``Crc_CalculateCRC64`` and check that the returned CRC value is as expected.

.. sw_req:: SWS_Crc_00065
   :id: SWS_CRC_00065
   :status: rejected
   :reject_reason: VRTE_CRC_LIB is a software-only implementation
   :safety_level: QM
   :securityrelevant: False

   If the CRC calculation within the function ``Crc_CalculateCRC64`` is performed by hardware, then the CRC module's
   implementer shall ensure reentrancy of this function by implementing a (software based) locking mechanism.

   (`SRS_LIBS_08518`_, `SRS_LIBS_08526`_)


Note: If large data blocks have to be calculated (>64 bytes, depending on performance of processor platform), the (1)
hardware supported CRC calculation or (2) table based calculation method, should be configured for the function
``Crc_CalculateCRC64`` in order to decrease the calculation time.

The function ``Crc_CalculateCRC64`` requires specification of configuration parameters defined in
`CrcGeneral.Crc64Mode`_.


Crc_GetVersionInfo
------------------

.. sw_req:: SWS_Crc_00021
   :id: SWS_CRC_00021
   :status: rejected
   :reject_reason: Version info is not applicable to the ARA environment
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_VRTE_CRC_LIB, PUB_VRTE_CRC_LIB

   +------------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Service Name**       | Crc_GetVersionInfo\ _`Crc_GetVersionInfo`                                                                          |
   +------------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Syntax**             |                                                                                                                    |
   |                        | .. code-block::                                                                                                    |
   |                        |                                                                                                                    |
   |                        |    void Crc_GetVersionInfo (                                                                                       |
   |                        |      Std_VersionInfoType* Versioninfo                                                                              |
   |                        |    )                                                                                                               |
   |                        |                                                                                                                    |
   +------------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Service ID [hex]**   | 0x04                                                                                                               |
   +------------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Sync/Async**         | Synchronous                                                                                                        |
   +------------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Reentrancy**         | Reentrant                                                                                                          |
   +------------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in)**    | None                                                                                                               |
   +------------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Parameters (inout)** | None                                                                                                               |
   +------------------------+------------------------------------------------+-------------------------------------------------------------------+
   | **Parameters (out)**   | Versioninfo\ _`Crc_GetVersionInfo.Versioninfo` | Pointer to where to store the version information of this module. |
   +------------------------+------------------------------------------------+-------------------------------------------------------------------+
   | **Return value**       | None                                                                                                               |
   +------------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Description**        | This service returns the version information of this module.                                                       |
   +------------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Available via**      | Crc.h                                                                                                              |
   +------------------------+--------------------------------------------------------------------------------------------------------------------+


   (`SRS_LIBS_00005`_, `SRS_LIBS_00009`_, `SRS_LIBS_00011`_)

   .. verify:: Call Function
      :id: VC_SWS_CRC_00021

      Call ``Crc_GetVersionInfo`` and check that the given ``VersionInfo`` parameter is populated as expected

.. sw_req:: SWS_Crc_00011
   :id: SWS_CRC_00011
   :status: rejected
   :reject_reason: Version info is not applicable to the ARA environment
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_VRTE_CRC_LIB, PUB_VRTE_CRC_LIB

   The function ``Crc_GetVersionInfo`` shall return the version information of the CRC module. The version information
   includes:

   - Module Id
   - Vendor Id
   - Vendor specific version numbers (SRS_BSW_00407).

   (`SRS_BSW_00407`_, `SRS_BSW_00411`_)

   .. verify:: Call Function
      :id: VC_SWS_CRC_00011

      Call ``Crc_GetVersionInfo`` and check that the version information is as specified

.. sw_req:: SWS_Crc_00017
   :id: SWS_CRC_00017
   :status: rejected
   :reject_reason: Version info is not applicable to the ARA environment
   :safety_level: QM
   :securityrelevant: False

   If source code for caller and callee of the function ``Crc_GetVersionInfo`` is available, the CRC module should realize
   this function as a macro, defined in the modules header file.

   (`SRS_BSW_00407`_, `SRS_BSW_00411`_)


Callback notifications
======================

None.


Scheduled functions
===================

The Crc module does not have scheduled functions.


Expected interfaces
===================

In this chapter, all interfaces required from other modules are listed.


Mandatory interfaces
--------------------

None


Optional interfaces
-------------------

None.


Configurable interfaces
-----------------------

None.


Service Interfaces
==================

None.


*****************
Sequence diagrams
*****************


Crc_CalculateCRC8()
===================

The following diagram shows the synchronous function call ``Crc_CalculateCRC8``.

.. _`Crc_CalculateCRC8_fig`:

.. figure:: img/Crc_Calculate_8.png

   Crc_CalculateCRC8


Crc_CalculateCRC8H2F()
======================

The following diagram shows the synchronous function call ``Crc_CalculateCRC8H2F``.

.. _`Crc_CalculateCRC8H2F_fig`:

.. figure:: img/Crc_Calculate_8H2F.png

   Crc_CalculateCRC8H2F


Crc_CalculateCRC16()
====================

The following diagram shows the synchronous function call ``Crc_CalculateCRC16``.

.. _`Crc_CalculateCRC16_fig`:

.. figure:: img/Crc_Calculate_16.png

   Crc_CalculateCRC16


Crc_CalculateCRC16ARC()
=======================

The following diagram shows the synchronous function call ``Crc_CalculateCRC16ARC``.

.. _`Crc_CalculateCRC16ARC_fig`:

.. figure:: img/Crc_Calculate_16ARC.png

   Crc_CalculateCRC16ARC


Crc_CalculateCRC32()
====================

The following diagram shows the synchronous function call ``Crc_CalculateCRC32``.

.. _`Crc_CalculateCRC32_fig`:

.. figure:: img/Crc_Calculate_32.png

   Crc_CalculateCRC32


Crc_CalculateCRC32P4()
======================

The following diagram shows the synchronous function call ``Crc_CalculateCRC32P4``.

.. _`Crc_CalculateCRC32P4_fig`:

.. figure:: img/Crc_Calculate_32P4.png

   Crc_CalculateCRC32P4


Crc_CalculateCRC64()
====================

The following diagram shows the synchronous function call ``Crc_CalculateCRC64``.

.. _`Crc_CalculateCRC64_fig`:

.. figure:: img/Crc_Calculate_64.png

   Crc_CalculateCRC64


***************************
Configuration specification
***************************

In general, this chapter defines configuration parameters and their clustering into containers. In order to support the
specification Chapter `How to read this chapter`_ describes fundamentals. It also specifies a template (table) you
shall use for the parameter specification. We intend to leave Chapter `How to read this chapter`_ in the specification
to guarantee comprehension.

Chapter `Containers and configuration parameters`_ specifies the structure (containers) and the parameters of the
module CRC.

Chapter `Published Information`_ specifies published information of the module CRC.


How to read this chapter
========================

For details refer to the chapter 10.1 \`\`Introduction to configuration specification'' in SWS_BSWGeneral.

In addition to this section, it is highly recommended to read the documents:

- AUTOSAR Layered Architecture `DOC_EXP_2d_LayeredSoftwareArchitecture`_
- AUTOSAR ECU Configuration Specification `DOC_TPS_2d_ECUConfiguration`_:

  This document describes the AUTOSAR configuration methodology and the AUTOSAR configuration metamodel in detail.

The following is only a short survey of the topic and it will not replace the ECU Configuration Specification document.


Configuration and configuration parameters
------------------------------------------

Configuration parameters define the variability of the generic part(s) of an implementation of a module. This means
that only generic or configurable module implementation can be adapted to the environment (software/hardware) in use
during system and/or ECU configuration.

The configuration of parameters can be achieved at different times during the software process: before compile time,
before link time or after build time. In the following, the term "configuration class" (of a parameter) shall be used
in order to refer to a specific configuration point in time.


Containers
----------

Containers structure the set of configuration parameters. This means:

- all configuration parameters are kept in containers.
- (sub-) containers can reference (sub-) containers. It is possible to assign a multiplicity to these references. The
  multiplicity then defines the possible number of instances of the contained parameters.


Containers and configuration parameters
=======================================

The following chapters summarize all configuration parameters. The detailed meanings of the parameters are described in
chapters `Functional specification`_ and `API specification`_.

.. _`CRC_fig`:

.. figure:: img/AR_EcucDef_Crc.png

   CRC


Crc
---

.. sw_req:: ECUC_Crc_00033
   :id: ECUC_CRC_00033
   :status: rejected
   :reject_reason: Configuration is not applicable to the ARA environment
   :safety_level: QM
   :securityrelevant: False

   +----------------------------+-------------------------------------------------+
   | Module Name                | Crc\ _`Crc`                                     |
   +----------------------------+-------------------------------------------------+
   | Module Description         | Configuration of the Crc (Crc routines) module. |
   +----------------------------+-------------------------------------------------+
   | Post-Build Variant Support | false                                           |
   +----------------------------+-------------------------------------------------+
   | Supported Config Variants  | VARIANT-PRE-COMPILE                             |
   +----------------------------+-------------------------------------------------+


   +---------------------------------------------------------------------+
   | Included Containers                                                 |
   +----------------+--------------+-------------------------------------+
   | Container Name | Multiplicity | Scope / Dependency                  |
   +================+==============+=====================================+
   | `CrcGeneral`_  | 1            | General configuration of CRC module |
   +----------------+--------------+-------------------------------------+


.. sw_req:: ECUC_Crc_00006
   :id: ECUC_CRC_00006
   :status: rejected
   :reject_reason: Configuration is not applicable to the ARA environment
   :safety_level: QM
   :securityrelevant: False

   +--------------------------+-------------------------------------------+
   | Container Name           | CrcGeneral\ _`CrcGeneral`                 |
   +--------------------------+-------------------------------------------+
   | Parent Container         | `Crc`_                                    |
   +--------------------------+-------------------------------------------+
   | Description              | General configuration of CRC module       |
   +--------------------------+-------------------------------------------+
   | Configuration Parameters                                             |
   +----------------------------------------------------------------------+


   +---------------------------------+
   | Included Parameters             |
   +----------------+----------------+
   | Parameter Name | SWS Item ID    |
   +================+================+
   | Crc16ARCMode   | ECUC_Crc_00035 |
   +----------------+----------------+
   | Crc16Mode      | ECUC_Crc_00025 |
   +----------------+----------------+
   | Crc32Mode      | ECUC_Crc_00026 |
   +----------------+----------------+
   | Crc32P4Mode    | ECUC_Crc_00032 |
   +----------------+----------------+
   | Crc64Mode      | ECUC_Crc_00034 |
   +----------------+----------------+
   | Crc8H2FMode    | ECUC_Crc_00031 |
   +----------------+----------------+
   | Crc8Mode       | ECUC_Crc_00030 |
   +----------------+----------------+


   +------------------------------+
   | No Included Containers       |
   +------------------------------+


.. sw_req:: ECUC_Crc_00035
   :id: ECUC_CRC_00035
   :status: rejected
   :reject_reason: Configuration is not applicable to the ARA environment
   :safety_level: QM
   :securityrelevant: False

   +----------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | Name                             | Crc16ARCMode\ _`CrcGeneral.Crc16ARCMode`                                                                                |
   +----------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | Parent Container                 | `CrcGeneral`_                                                                                                           |
   +----------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | Description                      | Switch to select one of the available CRC-16/ARC (polynomial 8005) calculation methods                                  |
   +----------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | Multiplicity                     | 0..1                                                                                                                    |
   +----------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | Type                             | EcucEnumerationParamDef                                                                                                 |
   +----------------------------------+---------------------------------------------------------------------+---------------------------------------------------+
   | Range                            | CRC_16_ARC_HARDWARE\ _`CrcGeneral.Crc16ARCMode.CRC_16_ARC_HARDWARE` | hardware based CRC16 calculation                  |
   +                                  +---------------------------------------------------------------------+---------------------------------------------------+
   |                                  | CRC_16_ARC_RUNTIME\ _`CrcGeneral.Crc16ARCMode.CRC_16_ARC_RUNTIME`   | runtime based CRC16 calculation                   |
   +                                  +---------------------------------------------------------------------+---------------------------------------------------+
   |                                  | CRC_16_ARC_TABLE\ _`CrcGeneral.Crc16ARCMode.CRC_16_ARC_TABLE`       | table based CRC16 calculation (default selection) |
   +----------------------------------+---------------------------------------------------------------------+---------------------------------------------------+
   | Post-Build Variant Multiplicity  | false                                                                                                                   |
   +----------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | Post-Build Variant Value         | false                                                                                                                   |
   +----------------------------------+---------------------------------------------------------------------+------------------------------------+--------------+
   | Multiplicity Configuration Class | Pre-compile time                                                    | X                                  | All Variants |
   +                                  +---------------------------------------------------------------------+------------------------------------+--------------+
   |                                  | Link time                                                           | --                                 |              |
   +                                  +---------------------------------------------------------------------+------------------------------------+--------------+
   |                                  | Post-build time                                                     | --                                 |              |
   +----------------------------------+---------------------------------------------------------------------+------------------------------------+--------------+
   | Value Configuration Class        | Pre-compile time                                                    | X                                  | All Variants |
   +                                  +---------------------------------------------------------------------+------------------------------------+--------------+
   |                                  | Link time                                                           | --                                 |              |
   +                                  +---------------------------------------------------------------------+------------------------------------+--------------+
   |                                  | Post-build time                                                     | --                                 |              |
   +----------------------------------+---------------------------------------------------------------------+------------------------------------+--------------+
   | Scope / Dependency               | scope: local                                                                                                            |
   +----------------------------------+-------------------------------------------------------------------------------------------------------------------------+


.. sw_req:: ECUC_Crc_00025
   :id: ECUC_CRC_00025
   :status: rejected
   :reject_reason: Configuration is not applicable to the ARA environment
   :safety_level: QM
   :securityrelevant: False

   +----------------------------------+--------------------------------------------------------------------------------------------------------------+
   | Name                             | Crc16Mode\ _`CrcGeneral.Crc16Mode`                                                                           |
   +----------------------------------+--------------------------------------------------------------------------------------------------------------+
   | Parent Container                 | `CrcGeneral`_                                                                                                |
   +----------------------------------+--------------------------------------------------------------------------------------------------------------+
   | Description                      | Switch to select one of the available CRC 16-bit (CCITT) calculation methods                                 |
   +----------------------------------+--------------------------------------------------------------------------------------------------------------+
   | Multiplicity                     | 0..1                                                                                                         |
   +----------------------------------+--------------------------------------------------------------------------------------------------------------+
   | Type                             | EcucEnumerationParamDef                                                                                      |
   +----------------------------------+----------------------------------------------------------+---------------------------------------------------+
   | Range                            | CRC_16_HARDWARE\ _`CrcGeneral.Crc16Mode.CRC_16_HARDWARE` | hardware based CRC16 calculation                  |
   +                                  +----------------------------------------------------------+---------------------------------------------------+
   |                                  | CRC_16_RUNTIME\ _`CrcGeneral.Crc16Mode.CRC_16_RUNTIME`   | runtime based CRC16 calculation                   |
   +                                  +----------------------------------------------------------+---------------------------------------------------+
   |                                  | CRC_16_TABLE\ _`CrcGeneral.Crc16Mode.CRC_16_TABLE`       | table based CRC16 calculation (default selection) |
   +----------------------------------+----------------------------------------------------------+---------------------------------------------------+
   | Post-Build Variant Multiplicity  | false                                                                                                        |
   +----------------------------------+--------------------------------------------------------------------------------------------------------------+
   | Post-Build Variant Value         | false                                                                                                        |
   +----------------------------------+----------------------------------------------------------+------------------------------------+--------------+
   | Multiplicity Configuration Class | Pre-compile time                                         | X                                  | All Variants |
   +                                  +----------------------------------------------------------+------------------------------------+--------------+
   |                                  | Link time                                                | --                                 |              |
   +                                  +----------------------------------------------------------+------------------------------------+--------------+
   |                                  | Post-build time                                          | --                                 |              |
   +----------------------------------+----------------------------------------------------------+------------------------------------+--------------+
   | Value Configuration Class        | Pre-compile time                                         | X                                  | All Variants |
   +                                  +----------------------------------------------------------+------------------------------------+--------------+
   |                                  | Link time                                                | --                                 |              |
   +                                  +----------------------------------------------------------+------------------------------------+--------------+
   |                                  | Post-build time                                          | --                                 |              |
   +----------------------------------+----------------------------------------------------------+------------------------------------+--------------+
   | Scope / Dependency               | scope: local                                                                                                 |
   +----------------------------------+--------------------------------------------------------------------------------------------------------------+


.. sw_req:: ECUC_Crc_00026
   :id: ECUC_CRC_00026
   :status: rejected
   :reject_reason: Configuration is not applicable to the ARA environment
   :safety_level: QM
   :securityrelevant: False

   +----------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
   | Name                             | Crc32Mode\ _`CrcGeneral.Crc32Mode`                                                                                                        |
   +----------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
   | Parent Container                 | `CrcGeneral`_                                                                                                                             |
   +----------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
   | Description                      | Switch to select one of the available CRC 32-bit (IEEE-802.3 CRC32 Ethernet Standard) calculation methods                                 |
   +----------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
   | Multiplicity                     | 0..1                                                                                                                                      |
   +----------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
   | Type                             | EcucEnumerationParamDef                                                                                                                   |
   +----------------------------------+---------------------------------------------------------------------------------------+---------------------------------------------------+
   | Range                            | CRC_32_HARDWARE\ _`CrcGeneral.Crc32Mode.CRC_32_HARDWARE`                              | hardware based CRC32 calculation                  |
   +                                  +---------------------------------------------------------------------------------------+---------------------------------------------------+
   |                                  | CRC_32_RUNTIME\ _`CrcGeneral.Crc32Mode.CRC_32_RUNTIME`                                | runtime based CRC32 calculation                   |
   +                                  +---------------------------------------------------------------------------------------+---------------------------------------------------+
   |                                  | CRC_32_TABLE\ _`CrcGeneral.Crc32Mode.CRC_32_TABLE`                                    | table based CRC32 calculation (default selection) |
   +----------------------------------+---------------------------------------------------------------------------------------+---------------------------------------------------+
   | Post-Build Variant Multiplicity  | false                                                                                                                                     |
   +----------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+
   | Post-Build Variant Value         | false                                                                                                                                     |
   +----------------------------------+---------------------------------------------------------------------------------------+------------------------------------+--------------+
   | Multiplicity Configuration Class | Pre-compile time                                                                      | X                                  | All Variants |
   +                                  +---------------------------------------------------------------------------------------+------------------------------------+--------------+
   |                                  | Link time                                                                             | --                                 |              |
   +                                  +---------------------------------------------------------------------------------------+------------------------------------+--------------+
   |                                  | Post-build time                                                                       | --                                 |              |
   +----------------------------------+---------------------------------------------------------------------------------------+------------------------------------+--------------+
   | Value Configuration Class        | Pre-compile time                                                                      | X                                  | All Variants |
   +                                  +---------------------------------------------------------------------------------------+------------------------------------+--------------+
   |                                  | Link time                                                                             | --                                 |              |
   +                                  +---------------------------------------------------------------------------------------+------------------------------------+--------------+
   |                                  | Post-build time                                                                       | --                                 |              |
   +----------------------------------+---------------------------------------------------------------------------------------+------------------------------------+--------------+
   | Scope / Dependency               | scope: local                                                                                                                              |
   +----------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------+


.. sw_req:: ECUC_Crc_00032
   :id: ECUC_CRC_00032
   :status: rejected
   :reject_reason: Configuration is not applicable to the ARA environment
   :safety_level: QM
   :securityrelevant: False

   +----------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | Name                             | Crc32P4Mode\ _`CrcGeneral.Crc32P4Mode`                                                                                |
   +----------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | Parent Container                 | `CrcGeneral`_                                                                                                         |
   +----------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | Description                      | Switch to select one of the available CRC 32-bit E2E Profile 4 calculation methods.                                   |
   +----------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | Multiplicity                     | 0..1                                                                                                                  |
   +----------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | Type                             | EcucEnumerationParamDef                                                                                               |
   +----------------------------------+-----------------------------------------------------------------+-----------------------------------------------------+
   | Range                            | CRC_32P4_HARDWARE\ _`CrcGeneral.Crc32P4Mode.CRC_32P4_HARDWARE`  | hardware based CRC32P4 calculation                  |
   +                                  +-----------------------------------------------------------------+-----------------------------------------------------+
   |                                  | CRC_32P4_RUNTIME\ _`CrcGeneral.Crc32P4Mode.CRC_32P4_RUNTIME`    | runtime based CRC32P4 calculation                   |
   +                                  +-----------------------------------------------------------------+-----------------------------------------------------+
   |                                  | CRC_32P4_TABLE\ _`CrcGeneral.Crc32P4Mode.CRC_32P4_TABLE`        | table based CRC32P4 calculation (default selection) |
   +----------------------------------+-----------------------------------------------------------------+-----------------------------------------------------+
   | Post-Build Variant Multiplicity  | false                                                                                                                 |
   +----------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | Post-Build Variant Value         | false                                                                                                                 |
   +----------------------------------+-----------------------------------------------------------------+--------------------------------------+--------------+
   | Multiplicity Configuration Class | Pre-compile time                                                | X                                    | All Variants |
   +                                  +-----------------------------------------------------------------+--------------------------------------+--------------+
   |                                  | Link time                                                       | --                                   |              |
   +                                  +-----------------------------------------------------------------+--------------------------------------+--------------+
   |                                  | Post-build time                                                 | --                                   |              |
   +----------------------------------+-----------------------------------------------------------------+--------------------------------------+--------------+
   | Value Configuration Class        | Pre-compile time                                                | X                                    | All Variants |
   +                                  +-----------------------------------------------------------------+--------------------------------------+--------------+
   |                                  | Link time                                                       | --                                   |              |
   +                                  +-----------------------------------------------------------------+--------------------------------------+--------------+
   |                                  | Post-build time                                                 | --                                   |              |
   +----------------------------------+-----------------------------------------------------------------+--------------------------------------+--------------+
   | Scope / Dependency               | scope: local                                                                                                          |
   +----------------------------------+-----------------------------------------------------------------------------------------------------------------------+


.. sw_req:: ECUC_Crc_00034
   :id: ECUC_CRC_00034
   :status: rejected
   :reject_reason: Configuration is not applicable to the ARA environment
   :safety_level: QM
   :securityrelevant: False

   +----------------------------------+--------------------------------------------------------------------------------------------------------------+
   | Name                             | Crc64Mode\ _`CrcGeneral.Crc64Mode`                                                                           |
   +----------------------------------+--------------------------------------------------------------------------------------------------------------+
   | Parent Container                 | `CrcGeneral`_                                                                                                |
   +----------------------------------+--------------------------------------------------------------------------------------------------------------+
   | Description                      | Switch to select one of the available CRC 64-bit calculation methods.                                        |
   +----------------------------------+--------------------------------------------------------------------------------------------------------------+
   | Multiplicity                     | 0..1                                                                                                         |
   +----------------------------------+--------------------------------------------------------------------------------------------------------------+
   | Type                             | EcucEnumerationParamDef                                                                                      |
   +----------------------------------+----------------------------------------------------------+---------------------------------------------------+
   | Range                            | CRC_64_HARDWARE\ _`CrcGeneral.Crc64Mode.CRC_64_HARDWARE` | hardware based CRC64 calculation                  |
   +                                  +----------------------------------------------------------+---------------------------------------------------+
   |                                  | CRC_64_RUNTIME\ _`CrcGeneral.Crc64Mode.CRC_64_RUNTIME`   | runtime based CRC64 calculation                   |
   +                                  +----------------------------------------------------------+---------------------------------------------------+
   |                                  | CRC_64_TABLE\ _`CrcGeneral.Crc64Mode.CRC_64_TABLE`       | table based CRC64 calculation (default selection) |
   +----------------------------------+----------------------------------------------------------+---------------------------------------------------+
   | Post-Build Variant Multiplicity  | false                                                                                                        |
   +----------------------------------+--------------------------------------------------------------------------------------------------------------+
   | Post-Build Variant Value         | false                                                                                                        |
   +----------------------------------+----------------------------------------------------------+------------------------------------+--------------+
   | Multiplicity Configuration Class | Pre-compile time                                         | X                                  | All Variants |
   +                                  +----------------------------------------------------------+------------------------------------+--------------+
   |                                  | Link time                                                | --                                 |              |
   +                                  +----------------------------------------------------------+------------------------------------+--------------+
   |                                  | Post-build time                                          | --                                 |              |
   +----------------------------------+----------------------------------------------------------+------------------------------------+--------------+
   | Value Configuration Class        | Pre-compile time                                         | X                                  | All Variants |
   +                                  +----------------------------------------------------------+------------------------------------+--------------+
   |                                  | Link time                                                | --                                 |              |
   +                                  +----------------------------------------------------------+------------------------------------+--------------+
   |                                  | Post-build time                                          | --                                 |              |
   +----------------------------------+----------------------------------------------------------+------------------------------------+--------------+
   | Scope / Dependency               | scope: local                                                                                                 |
   +----------------------------------+--------------------------------------------------------------------------------------------------------------+


.. sw_req:: ECUC_Crc_00031
   :id: ECUC_CRC_00031
   :status: rejected
   :reject_reason: Configuration is not applicable to the ARA environment
   :safety_level: QM
   :securityrelevant: False

   +----------------------------------+------------------------------------------------------------------------------------------------------------------------+
   | Name                             | Crc8H2FMode\ _`CrcGeneral.Crc8H2FMode`                                                                                 |
   +----------------------------------+------------------------------------------------------------------------------------------------------------------------+
   | Parent Container                 | `CrcGeneral`_                                                                                                          |
   +----------------------------------+------------------------------------------------------------------------------------------------------------------------+
   | Description                      | Switch to select one of the available CRC 8-bit (2Fh polynomial) calculation methods                                   |
   +----------------------------------+------------------------------------------------------------------------------------------------------------------------+
   | Multiplicity                     | 0..1                                                                                                                   |
   +----------------------------------+------------------------------------------------------------------------------------------------------------------------+
   | Type                             | EcucEnumerationParamDef                                                                                                |
   +----------------------------------+------------------------------------------------------------------+-----------------------------------------------------+
   | Range                            | CRC_8H2F_HARDWARE\ _`CrcGeneral.Crc8H2FMode.CRC_8H2F_HARDWARE`   | hardware based CRC8H2F calculation                  |
   +                                  +------------------------------------------------------------------+-----------------------------------------------------+
   |                                  | CRC_8H2F_RUNTIME\ _`CrcGeneral.Crc8H2FMode.CRC_8H2F_RUNTIME`     | runtime based CRC8H2F calculation                   |
   +                                  +------------------------------------------------------------------+-----------------------------------------------------+
   |                                  | CRC_8H2F_TABLE\ _`CrcGeneral.Crc8H2FMode.CRC_8H2F_TABLE`         | table based CRC8H2F calculation (default selection) |
   +----------------------------------+------------------------------------------------------------------+-----------------------------------------------------+
   | Post-Build Variant Multiplicity  | false                                                                                                                  |
   +----------------------------------+------------------------------------------------------------------------------------------------------------------------+
   | Post-Build Variant Value         | false                                                                                                                  |
   +----------------------------------+------------------------------------------------------------------+--------------------------------------+--------------+
   | Multiplicity Configuration Class | Pre-compile time                                                 | X                                    | All Variants |
   +                                  +------------------------------------------------------------------+--------------------------------------+--------------+
   |                                  | Link time                                                        | --                                   |              |
   +                                  +------------------------------------------------------------------+--------------------------------------+--------------+
   |                                  | Post-build time                                                  | --                                   |              |
   +----------------------------------+------------------------------------------------------------------+--------------------------------------+--------------+
   | Value Configuration Class        | Pre-compile time                                                 | X                                    | All Variants |
   +                                  +------------------------------------------------------------------+--------------------------------------+--------------+
   |                                  | Link time                                                        | --                                   |              |
   +                                  +------------------------------------------------------------------+--------------------------------------+--------------+
   |                                  | Post-build time                                                  | --                                   |              |
   +----------------------------------+------------------------------------------------------------------+--------------------------------------+--------------+
   | Scope / Dependency               | scope: local                                                                                                           |
   +----------------------------------+------------------------------------------------------------------------------------------------------------------------+


.. sw_req:: ECUC_Crc_00030
   :id: ECUC_CRC_00030
   :status: rejected
   :reject_reason: Configuration is not applicable to the ARA environment
   :safety_level: QM
   :securityrelevant: False

   +----------------------------------+----------------------------------------------------------------------------------------------------------------+
   | Name                             | Crc8Mode\ _`CrcGeneral.Crc8Mode`                                                                               |
   +----------------------------------+----------------------------------------------------------------------------------------------------------------+
   | Parent Container                 | `CrcGeneral`_                                                                                                  |
   +----------------------------------+----------------------------------------------------------------------------------------------------------------+
   | Description                      | Switch to select one of the available CRC 8-bit (SAE J1850) calculation methods                                |
   +----------------------------------+----------------------------------------------------------------------------------------------------------------+
   | Multiplicity                     | 0..1                                                                                                           |
   +----------------------------------+----------------------------------------------------------------------------------------------------------------+
   | Type                             | EcucEnumerationParamDef                                                                                        |
   +----------------------------------+-------------------------------------------------------------+--------------------------------------------------+
   | Range                            | CRC_8_HARDWARE\ _`CrcGeneral.Crc8Mode.CRC_8_HARDWARE`       | hardware based CRC8 calculation                  |
   +                                  +-------------------------------------------------------------+--------------------------------------------------+
   |                                  | CRC_8_RUNTIME\ _`CrcGeneral.Crc8Mode.CRC_8_RUNTIME`         | runtime based CRC8 calculation                   |
   +                                  +-------------------------------------------------------------+--------------------------------------------------+
   |                                  | CRC_8_TABLE\ _`CrcGeneral.Crc8Mode.CRC_8_TABLE`             | table based CRC8 calculation (default selection) |
   +----------------------------------+-------------------------------------------------------------+--------------------------------------------------+
   | Post-Build Variant Multiplicity  | false                                                                                                          |
   +----------------------------------+----------------------------------------------------------------------------------------------------------------+
   | Post-Build Variant Value         | false                                                                                                          |
   +----------------------------------+-------------------------------------------------------------+-----------------------------------+--------------+
   | Multiplicity Configuration Class | Pre-compile time                                            | X                                 | All Variants |
   +                                  +-------------------------------------------------------------+-----------------------------------+--------------+
   |                                  | Link time                                                   | --                                |              |
   +                                  +-------------------------------------------------------------+-----------------------------------+--------------+
   |                                  | Post-build time                                             | --                                |              |
   +----------------------------------+-------------------------------------------------------------+-----------------------------------+--------------+
   | Value Configuration Class        | Pre-compile time                                            | X                                 | All Variants |
   +                                  +-------------------------------------------------------------+-----------------------------------+--------------+
   |                                  | Link time                                                   | --                                |              |
   +                                  +-------------------------------------------------------------+-----------------------------------+--------------+
   |                                  | Post-build time                                             | --                                |              |
   +----------------------------------+-------------------------------------------------------------+-----------------------------------+--------------+
   | Scope / Dependency               | scope: local                                                                                                   |
   +----------------------------------+----------------------------------------------------------------------------------------------------------------+


Published Information
=====================

For details refer to the chapter 10.3 \`\`Published Information'' in SWS BSWGeneral `DOC_SWS_2d_BSWGeneral`_.

.. sw_req:: SWS_Crc_00050
   :id: SWS_CRC_00050
   :status: rejected
   :reject_reason: Not applicable to the ARA environment
   :safety_level: QM
   :securityrelevant: False

   The standardized common published parameters as required by SRS_BSW_00402 in the SRS General on Basic Software
   Modules `DOC_SRS_2d_SRSBSWGeneral`_ shall be published within the header file of this module and need to be provided in
   the BSW ModuleDescription. The according module abbreviation can be found in the List of Basic Software Modules
   `DOC_TR_2d_BSWModuleList`_.

   (`SRS_BSW_00402`_)

Additional module-specific published parameters are listed below if applicable.

.. sw_req:: SWS_Crc_00048
   :id: SWS_CRC_00048
   :status: rejected
   :reject_reason: Not applicable to the ARA environment
   :safety_level: QM
   :securityrelevant: False

   .. _SWS_CRCLibrary__Table_43:

   +------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Information elements**                                                                                                                                               |
   +---------------------------------+------------------+-------------------------------------------------------------------------------------------------------------------+
   | **Information element name**    | **Type / Range** | **Information element description**                                                                               |
   +---------------------------------+------------------+-------------------------------------------------------------------------------------------------------------------+
   | CRC_VENDOR_ID                   | #define/ uint16  | Vendor ID of the dedicated implementation of this module according to the AUTOSAR vendor list                     |
   +---------------------------------+------------------+-------------------------------------------------------------------------------------------------------------------+
   | CRC_MODULE_ID                   | #define/ uint16  | Module ID of this module from Module List                                                                         |
   +---------------------------------+------------------+-------------------------------------------------------------------------------------------------------------------+
   | CRC_AR_RELEASE_MAJOR_VERSION    | #define/ uint8   | Major version number of AUTOSAR release on which the appropriate implementation is based on.                      |
   +---------------------------------+------------------+-------------------------------------------------------------------------------------------------------------------+
   | CRC_AR_RELEASE_MINOR_VERSION    | #define/ uint8   | Minor version number of AUTOSAR release on which the appropriate implementation is based on.                      |
   +---------------------------------+------------------+-------------------------------------------------------------------------------------------------------------------+
   | CRC_AR_RELEASE_REVISION_VERSION | #define/ uint8   | Patch level version number of AUTOSAR release on which the appropriate implementation is based on.                |
   +---------------------------------+------------------+-------------------------------------------------------------------------------------------------------------------+
   | CRC_SW_MAJOR_VERSION            | #define/ uint8   | Major version number of the vendor specific implementation of the module. The numbering is vendor specific.       |
   +---------------------------------+------------------+-------------------------------------------------------------------------------------------------------------------+
   | CRC_SW_MINOR_VERSION            | #define/ uint8   | Minor version number of the vendor specific implementation of the module. The numbering is vendor specific.       |
   +---------------------------------+------------------+-------------------------------------------------------------------------------------------------------------------+
   | CRC_SW_PATCH_VERSION            | #define/ uint8   | Patch level version number of the vendor specific implementation of the module. The numbering is vendor specific. |
   +---------------------------------+------------------+-------------------------------------------------------------------------------------------------------------------+


********
Appendix
********


Not applicable requirements
===========================

.. sw_req:: SWS_Crc_00051
   :id: SWS_CRC_00051
   :status: rejected
   :reject_reason: Not applicable to ARA environment
   :safety_level: QM
   :securityrelevant: False

   These requirements are not applicable to this specification.

   (`SRS_BSW_00344`_, `SRS_BSW_00404`_, `SRS_BSW_00405`_, `SRS_BSW_00170`_, `SRS_BSW_00383`_, `SRS_BSW_00384`_, `SRS_BSW_00388`_, `SRS_BSW_00389`_, `SRS_BSW_00395`_, `SRS_BSW_00398`_, `SRS_BSW_00399`_, `SRS_BSW_00400`_, `SRS_BSW_00401`_, `SRS_BSW_00375`_, `SRS_BSW_00101`_, `SRS_BSW_00416`_, `SRS_BSW_00406`_, `SRS_BSW_00168`_, `SRS_BSW_00423`_, `SRS_BSW_00424`_, `SRS_BSW_00425`_, `SRS_BSW_00427`_, `SRS_BSW_00428`_, `SRS_BSW_00429`_, `SRS_BSW_00432`_, `SRS_BSW_00433`_, `SRS_BSW_00336`_, `SRS_BSW_00337`_, `SRS_BSW_00369`_, `SRS_BSW_00339`_, `SRS_BSW_00422`_, `SRS_BSW_00417`_, `SRS_BSW_00323`_, `SRS_BSW_00409`_, `SRS_BSW_00385`_, `SRS_BSW_00386`_, `SRS_BSW_00161`_, `SRS_BSW_00162`_, `SRS_BSW_00005`_, `SRS_BSW_00415`_, `SRS_BSW_00164`_, `SRS_BSW_00325`_, `SRS_BSW_00342`_, `SRS_BSW_00343`_, `SRS_BSW_00160`_, `SRS_BSW_00007`_, `SRS_BSW_00347`_, `SRS_BSW_00305`_, `SRS_BSW_00307`_, `SRS_BSW_00373`_, `SRS_BSW_00327`_, `SRS_BSW_00335`_, `SRS_BSW_00350`_, `SRS_BSW_00410`_, `SRS_BSW_00314`_, `SRS_BSW_00348`_, `SRS_BSW_00353`_, `SRS_BSW_00361`_, `SRS_BSW_00302`_, `SRS_BSW_00328`_, `SRS_BSW_00312`_, `SRS_BSW_00006`_, `SRS_BSW_00304`_, `SRS_BSW_00378`_, `SRS_BSW_00306`_, `SRS_BSW_00308`_, `SRS_BSW_00309`_, `SRS_BSW_00358`_, `SRS_BSW_00414`_, `SRS_BSW_00359`_, `SRS_BSW_00360`_, `SRS_BSW_00330`_, `SRS_BSW_00331`_, `SRS_BSW_00009`_, `SRS_BSW_00172`_, `SRS_BSW_00010`_, `SRS_BSW_00333`_, `SRS_BSW_00321`_, `SRS_BSW_00341`_, `SRS_BSW_00334`_, `SRS_LIBS_00001`_, `SRS_LIBS_00002`_, `SRS_LIBS_00003`_, `SRS_LIBS_00004`_, `SRS_LIBS_00007`_, `SRS_LIBS_00008`_, `SRS_LIBS_00010`_, `SRS_LIBS_00012`_, `SRS_LIBS_00013`_, `SRS_LIBS_00015`_, `SRS_LIBS_00016`_, `SRS_LIBS_00017`_)

