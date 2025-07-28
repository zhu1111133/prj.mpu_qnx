############
Introduction
############

Communication Management (COM) is a Functional Cluster within the Adaptive Platform architecture.
As a Functional Cluster, Communication Management presents a C++ API to applications
that implements service-oriented communication. A service is a functional unit offered by
an application that can be dynamically discovered by another application at run-time and
invoked.

The Communication Management C++ API is implemented within the namespace ara::com, 
and provides the service-oriented communication (provider Skeleton and client Proxy
classes), and supports service discovery to enable clients and services to be programmatically
connected.

The connection and discovery is done via a binding. This can be either via SOME/IP protocol or
via an IPC mechanism.

The Functional Cluster code is provided as a set of libraries. These libraries need
to be linked into any application that uses service-oriented communication.

The Functional Cluster consists of:

- Two libraries (libcom-communication-manager.a & libpipc.a). These libraries need to be linked into any application that uses service-oriented communication.
- Two daemons (``arapipcd`` and ``someip_domain_gateway``). These daemons need to run on the same OS-instance in order to support the functionality of the library.
  Note that ``someip_domain_gateway`` only needs to run if communication with SOME/IP binding is required.
- A set of headers to be compiled into any application that uses service-oriented communication.
- A code-generator which is part of VRTE-Studio and vrte_fs to generate code which needs to be compiled with/into any application that uses service-oriented communication. 
  This is not part of the cluster package but comes with the tooling-packages.
- A configuration-generator which is part of VRTE-Studio and vrte_fs to generate configuration artifacts. This is not part of the cluster package but comes with the tooling-packages.


A good introduction to COM in Adaptive AUTOSAR is the `AUTOSAR_EXP_ARAComAPI.pdf` available under
`https://www.autosar.org/`. The chapters 1 to 7 of this explanatory document introduce the concepts of
proxies , skeletons, services, events, methods, fields, instance identifiers and instance specifiers.
This background is needed to work through the following sections.
