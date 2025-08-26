######################################
Detailed Design for Service Deployment
######################################

Service configuration
*********************
By using the client flatbuffer (:need:`CFG_COMCLIENT_FLATBUFFER`), various configurations are supported without recompilation for explicit IPC deployment and for SOMEIP deployment.
The flatbuffer bin files contain the IPC and SOMEIP deployment configuration.

The two deployment types differ in terms of which event, method and field types they support: 

.. list-table:: 
   :widths: auto

   * - **SOMEIP deployment** 
     - **IPC deployment**  
   * - | Service interface name
       | Service Id  
       | Major version 
       | Minor version 
       | SOMEIP events
       | SOMEIP methods
       | SOMEIP field
     - | Service interface name
       | Service Id  
       | Major version
       | Minor version
       | IPC events
       | IPC methods
       | IPC field



The events, methods and fields can have the following properties dependening on the deployment type:

.. list-table:: 
   :widths: auto

   * - 
     - **SOMEIP deployment** 
     - **IPC deployment**
   * - **Event**
     - | Name
       | Id
       | Max serialization size
       | Max publisher slots
       | Max subscriber slots
       | Transport Protocol \[UDP, TCP\]
       | Segment length 
       | Session handling 
       | Signal based
     - | Name
       | Id
       | Max serialization size
       | Max publisher slots
       | Max subscriber slots
       | 
       |  
       | 
       | 
   * - **Method**
     - | Name
       | Id
       | Request max serialization size
       | Response max serialization size
       | Max slots
     - | Name
       | Id
       | Request max serialization size
       | Response max serialization size
       | Max slots
   * - **Field**
     - | Name
       | Has Notifier
       | Has Getter
       | Has Setter
       | Notifier
       | Getter
       | Setter
     - | Name
       | Has Notifier
       | Has Getter
       | Has Setter
       | Notifier
       | Getter
       | Setter


Depending on the deployment type, the following properties can be defined for provided and requested instances:



.. list-table:: 
   :widths: auto

   * - 
     - **SOMEIP deployment**  
     - **IPC deployment**
   * - **Provided instance**
     - | Name 
       | Instance Id 
       | Deployment \[SomeipServiceInterfaceDeployment\]
       | Event protection properties 
       | Method protection properties 
       | Signal triggering to event mapping
     - | Name
       | Instance Id 
       | Deployment \[UserDefinedServiceInterfaceDeployment\]
       |
       |
       |
   * - **Required instance**
     - | Name
       | Instance Id 
       | Requiered min version
       | Minimum minor version flag
       | Deployment \[UserDefinedInterfaceDeployment\]
       | Blacklist versions
       | Event protection properties
       | Method protection properties
       | Signal triggering to event mapping
     - | Name
       | Instance Id 
       | Requiered min version
       | Minimum minor version flag
       | Deployment \[UserDefinedServiceInterfaceDeployment\]
       | Blacklist versions
       |
       |
       |

A step-by-step guide for configuring an IPC deployment in VRTE Adaptive Studio can be found in :ref:`IPC_DEPLOYMENT_ROLLOUT`. 

Interface diagrams
******************

Service Deployment provides a common implementation for the proxy/skeleton design pattern, with the addition of factory classes for service elements.
The following diagram shows the classes that are used and how they relate to the generated code.

.. uml:: ServiceDeployment.puml

Under the hood, service deployment uses the following other components: config reader, e2e, s2s, serializer, binding_pipc.
These are mainly used for service element creation in the proxy/skeleton factory.

.. uml:: ServiceDeployment_extended.puml

The following diagram illustrates a detailed representation of the service configuration which is being used.

.. uml:: ServiceIntfConfig.puml

S2S event creation
******************

Provide S2S E2E protectors for sending s2s events
==================================================

The following diagram illustrates sequence that provides S2S E2E protectors to S2S events when createSkeleton is executed.
S2S E2E protectors are created from the client flatbuffer based on the arxml configuration.

.. uml:: s2s_e2e_create_skeleton.puml

Provide S2S E2E checkers for receiving s2s events
==================================================

The following diagram illustrates sequence that provides S2S E2E checkers to S2S events when createProxy is executed.
S2S E2E checkers are created from the client flatbuffer based on the arxml configuration.

.. uml:: s2s_e2e_create_proxy.puml
