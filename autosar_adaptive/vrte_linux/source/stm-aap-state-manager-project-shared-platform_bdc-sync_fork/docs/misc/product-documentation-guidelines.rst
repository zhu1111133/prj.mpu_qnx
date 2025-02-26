STM Product Documentation Guidelines
====================================

Due to the fact that in the current docs as code workflow the cross linking between repositories is not convinient, STM product documentation has to tackle some compromises.
This is the documentation of our defined documentation guidelines including the reasons why we do so.

STM product documentation consists of two parts according to the two STM repositories. The main entry point for STM Product documentation is in st-project-daemon repo (stm-aap-state-manager-project-shared-platform).
This has been changed with release R23-01. Before the main documentation part was in generic repo.

1. to fulfill the maximum tracebility it is decided that the project repository contains the 
    - Requirements 
    - Architecture
    - general description of functionalities
    - Delivery notes and known limitatations


2. detailed design should be as close as possible to the code, therefore both parts (generic and project) contain their specific detailed design.

3. detailed design descriptiion contains a doxygen documentation of the corresponding repository as well as a kind of user documnetation out of the formerly used Readme.md files.

3. binary test documentation will be hosted as close as possible to the tests and therefore it is in project-repo since the binary and the tests are contained in project repo.

4. Sequence diagrams usually describing dynamic behavior. For tracebility reasons it is decided to put at least one descriptive sequence diagram into a Design Decision "DD-need". 
   For better user readibility the sequence diagrams beside the Design Decisions are hosted in an own sub-chapter under Architecture/Sequence-diagrams. 