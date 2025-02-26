###########
Interaction
###########

.. note:: This chapter explains the internal interaction of components and not the interaction with other Function Clusters. 
 
.. uml:: arch_overview.plantuml

The diagram shows the basic parts of the AUTOSAR VRTE COM architecture.

The AUTOSAR proxy and skeleton applications communicate with each other and the daemons over ara::com interfaces, which are implemented using an IPC mechanism.

Service discovery is handled by the ``arapipcd`` daemon for IPC bindings and by the ``someip_domain_gateway`` for SOME/IP bindings.
After completing FindService via service discovery, each AUTOSAR application communicates directly with the other application.

In case of a SOME/IP binding, the gateways on the local & remote machine create a communication bridge for both applications:
The gateway on the local machine converts the data to SOME/IP packets and sends them to the gateway on the remote machine via a network stack,
which handles the distribution of the date at the receiver side.


Basic flow of data between AUTOSAR applications
""""""""""""""""""""""""""""""""""""""""""""""""

.. uml:: arch_detailed.plantuml

For instance an AUTOSAR application providing a service with an event needs to model the service and
event via VRTE Adaptive Studio. This modelling gets transformed into standard AUTOSAR arxml. Out of this
arxml VRTE tools generate C++ ara::com source code classes (Proxy and Skeleton) and the configuration files for the binaries.

The AUTOSAR application (also C++) can use these ara::com interface classes (Proxy & Skeleton) to publish & receive data via the event in the service.

Internally, the generated ara::com binding classes transmit the data of the published event directly
to shared memory locations setup by the ARA on PIPC Daemon (arapipcd) and inform all subscribers that new event data is available.

If the service of the event was configured to use IPC (Inter process communication) only, AUTOSAR applications
that have subscribed via ara::com to this event will fetch the data directly from the shared memory locations set up by ``arapipcd``.
Methods also use shared memory locations set up by the ``arapipcd``.

In the IPC use-case service-discovery, events, methods and fields only require a running ``arapipcd``. 
This means that in case all applications only provide and use IPC services, there is no need to start the ``someip_domain_gateway``.

If the service of the event was configured to use SOME/IP as the underlying network binding,
the ``someip_domain_gateway`` acts as an additional subscriber and receives the data of the published event in these shared memory locations.
It then forwards the data of the event via the someip library (based on com-someip) over the network to all remote subscribers
of the event by using the TCP/IP stack of the OS.


***********************************************
Handling of unrecoverable Errors during runtime
***********************************************

During runtime it might be that an erroneous state is reached which is identified by unrecoverable error because it depends on a malfunctioning configuration, lack of resources or illegal usage of the AUTOSAR API.
Examples are:
1. No environment variable PROCESSIDENTIFIER is set, because neither EXM is used nor the variable is set by the User Application.
2. The required shared memory for a newly created PIPC socket can not be allocated.
3. An attempt to connect to a socket which is not created or accessible is detected.
Then the ARA_COM UserLib ``libcom-communication-manager`` calls ara::core::Abort() which terminates the application process. If an error occurs which leads to an unrecoverable error in the ``someip_domain_gateway``, the ``someip_domain_gateway`` will abort. An aborting ``someip_domain_gateway`` also aborts all dependent application processes. 


******************
Application Errors
******************

For Methods it shall also be possible to define application errors as potential return values for Methods.
Those errors are defined as ErrorCodes which basically consist of an error condition value and
a error domain they belong to. The interfaces for those error classes are defined within the ARA CORE specification.

Currently it is not supported to generate user defined error domains out of hadl.
Therefore a workaround is introduced which has some prerequisites for the user to fulfill in order to facilitate the
application error functionality. 

The prerequisites are:

- The user has to implement the application error domains acc. to the ARA CORE specification in a separate .hpp header file
  for each error domain. Those files must follow the naming convention `<domain_shortName_in_lowercase>_error_domain.hpp` for
  the automated include mechanism to work.
- The application errors and error domains have to be defined in hadl and associated with the methods capable of producing those
  errors. This is necessary to generate the back resolution functions on the Method caller side.

.. code-block::
   :caption: HADL extract how to define errors, error domains and associate them with methods

   errordomain errdom1 namespace com = 42
   error err1 of errdom1 = 1
   error err2 of errdom1 = 2
   interface interface_name {
		method method1(in input of uint32_t, out output of uint32_t) throws err1, err2
	}

- The include directory of the implemented error domain header files has to be added via the CMake structure to the comapi target.

.. code-block:: cmake
   :caption: Example how to add the include path for the application errors

   target_include_directories(<target_name>_comapi 
   PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../include)


.. _INTERACTION_LOCAL_IAM:

************************************
Local Identity and Access Management
************************************

Local IAM is performed for communication within a machine, i.e. explicit IPC. It ensures that only the right authorized identities can access the right resources.

Information for how to configure local IAM can be found in `this <https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-AdaptiveTooling/vrte-adaptive-studio/temp_in/ud-edtr-ipc.html?highlight=iam#ipc-inter-process-communication-configuration-page>`_ presentation. 

The IAM documentation can be found `here <https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-Security/iam-common/latest/index.html>`_ .

Users should be aware that the ID range for explicit IPC is shortened, as the first bit is reserved for the mask, leaving 15 bits for the ID. 
There are no further relevant changes for the users of COM. 
