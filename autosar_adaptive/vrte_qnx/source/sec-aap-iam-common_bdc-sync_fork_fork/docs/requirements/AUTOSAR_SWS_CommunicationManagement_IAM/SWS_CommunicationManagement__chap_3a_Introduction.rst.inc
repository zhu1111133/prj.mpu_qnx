************************************
Introduction and functional overview
************************************

This document contains the requirements on the functionality, API and the configuration of the AUTOSAR Adaptive
Communication Management as part of the Adaptive AUTOSAR platform foundation.

The Communication Management realizes Service Oriented Communication between Adaptive AUTOSAR Applications for all
levels of communication, e.g. IntraProcess, InterProcess, InterMachine. It consists of potentially generated Service
Provider Skeletons and Service Requester Proxies and optionally the generic Communication Manager software for central
brokering and configuration.

The Communication Management provides a built-in safety mechanism (E2E protection), which can be used for all levels of
communication for events and methods.

The documentation of the Communication Management consists of two documents:

- the ARAComAPI explanatory document `DOC_EXP_2d_ARAComAPI`_, providing explanations of the design and behavior
  descriptions of the ara::com API,
- this document, providing the requirements on the ara::com API.

Therefore it is recommended to read the ARAComAPI explanatory document first to get an overview and understanding, and
to read this document afterward.

