The Term Service
================

It is essential to keep in mind that the term *service* is frequently used within this document in particular and the
*AUTOSAR adaptive platform* in general.

This usage has its reasons despite the fact that the meaning of the term *service* on the *AUTOSAR adaptive platform*
collides with other meanings used within AUTOSAR.

In summary, the following meaning of the term *service* exist in the scope of AUTOSAR:

- The Term *service* is used in the layered software architecture `DOC_EXP_2d_LayeredSoftwareArchitecture`_ to denote the
  highest layer of the AUTOSAR software architecture that interacts with the application. In this context, model elements
  like ``ServiceSwComponentType<ARMetaClass_ServiceSwComponentType>``\ ,
  ``SwcServiceDependency<ARMetaClass_SwcServiceDependency>``\ , ``ServiceNeeds<ARMetaClass_ServiceNeeds>``\ , or
  ``PortInterface<ARMetaClass_PortInterface>``\ *isService* have been created on the *AUTOSAR classic platform*.
- The term *service* is used to express that information is related or required in a workshop where a car is
  **serviced**. In this context, *service-only diagnostic trouble codes* (DTC) are defined.
- The term *service* is used to describe the handling of **diagnostic services**, e.g. UDS service
  *ReadDataByIdentifier*, for the communication between a diagnostic tester and a diagnostic stack on an (AUTOSAR) ECU.
- the term *service* is used in the meaning defined by the **service-oriented architecture**
  (SOA) `DOC_SOA_2d_RM_2d_CS`_. This meaning has the strongest relation to the usage of the term *service* on the
  *AUTOSAR adaptive platform*.

