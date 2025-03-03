Concept for IPC deployment configuration
****************************************

This folder includes two files to discuss the concept to configure ipc deployments and instances for PIPC.
It describes the open points and the results of the discussions about the ipc configuration.
Changes to the files should be made in copies of the original files, marked without any _v00 in the file name. 
Reason: Therewith it is possible to diff between the files and discuss the changes or provide different possible configuration in diff the differences to make a decision.

Points to be discussed
======================

- In which way do we want to configure the required IDs like
    - Event ID
    - Method ID
    - Service Interface ID
    - Service Instance ID
    - ?
    - PIPC specific Information
- PIPC specific Information includes
    - Chunk size
    - Number of Chunks - not part of this initial example
    - ?
- Do we need a COMMUNICATION-CONNECTOR for IPC. How shall it look like?
- E2E is not yet configured. There is a schema valid way without SDs. - not part of this intial example, but its part of the example arxml.
- Configuration of fields: Currently we do not configure explicit methods and fields for getter/setter and notifier. In case of the User-Defined-Deployment we do not have the possibility anymore to configure the method ID and event ID schematically correct with a given child element. we either have to explicitely reference a method or event which is then configured using SDs or we have to use SDs directly at the field setter/getter/notifier deployment. The explicit way leads to other, propably more difficult problems! Decision: Explicit references to methods or events in the field notifier and getter/setter deployment is not supported and shall be forbidden already by the schema schema validation (current state for near future)

Questions
=========
- SecOC relevant? - SecOC is not relevant, to authentificate over IPC an OS mechanism will be used.
- Which concepts of SOMEIP, which we currently support, are relevant for IPC, thinking about service versioning and so on.

Content of different files
==========================
1. ipc-deployment and someip-deployment provide a comparable minimum version.
2. ipc-deployment_v01_SDG-GID provides a possible solution for 
    - Event, Method, Service Interface and Service Instance IDs
    - it uses SDGs and SD with a set GID to identify the value

Data Types
==========

The following data types and their ranges are described below (see [PRS_SOMEIP_00245]):

- Event-ID    - type uint16_t, range: 0x0000-0x7FFF
  
- Method-ID   - type uint16_t, range: 0x0000-0x7FFF
  
- Service-ID  - type uint16_t
  
- Instance-ID - type uint16_t
