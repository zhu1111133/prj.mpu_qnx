#######
binding
#######

.. sw_comp:: binding
    :id: SC_COM_BINDING
    :status: accepted
 
    Generic, reusable parts of ara::com bindings.

    Detailed Design: :doc:`../../detailed_design/binding/detailed_design`.

****************
Design Decisions
****************

.. des_dec:: Integration of PIPC into the COM code base
    :id: DD_COM_PIPC_INTEGRATION
    :status: accepted
    :relates_to: SC_COM_BINDING

    **Question:**

    | PIPC does not implement AUTOSAR features or parts of AUTOSAR functionality. COM has to be compliant to the AUTOSAR requirements and integrate PIPC in a way to satisfy the AUTOSAR requirements.
    | Thus, COM has to respect the PIPC design and on the other hand fulfill the AUTOSAR requirements. How to ensure the compatibility?
    | PIPC provides two components which are relevant for COM: the PIPC-PubSub and the PIPC-Rpc. 
    | PubSub provides the basis for event based communication, it provides a provider and subscriber implementation. An internal protocol is used to subscribe to providers. 
    | From COM perspective, a service event component relates to either a Provider or a Subscriber class instance.
    | Rpc provides the basis for the implementation of AUTOSAR methods. From COM perspective, a service method component relates to either a rpc server or client class instance.
    | PIPC does not consider specific datatypes which shall be transmitted, it just transports chunks of Bytes of a given size and amount.
    | Until COM calls a PIPC function or passes data to the PIPC stack, the following points have to be considered:
    
    1. Class structure: The coupling between generated classes and PIPC shall be as loose as possible.
    2. Class structure: Configuration details of service components shall not require updates of PIPC classes.
    3. Class structure: Generated interfaces shall comply to the AUTOSAR requirements, are not be influenced by the internal PIPC logic e.g. function signature changes.
    4. Object structure: The creation of an arbitrary number of service components shall be possible.
    5. Object structure: Each object shall be free from interference of other objects, if they are not related or a procedure does not require to interfere with other objects.
    6. Object structure: Implementation details shall be hidden from the user of the service component.

    | To achieve a good design, it has to be answered how the PubSub and Rpc components of PIPC are best utilized to satisfy AUTOSAR's requirements for method and event communication.

    | **Option 1:**

    | Use a factory class which creates objects of the PIPC classes. 
    
    .. figure:: binding/DD_COM_PIPC_COMPLIANCE_1.drawio.svg
        :scale: 100%
        :align: center
   
    | The considerable points are satisfied like:

    1. Point - Bad: The coupling is strong, as the user class of the created object directly utilizes PIPC functions and data.  
    2. Point - Ok: For each service component, the factory creates an object based on the binding and the properties of the component.
    3. Point - Bad: The generated interface class would transparently use the PIPC classes.
    4. Point - Good: The factory creates as many event or method class objects, as required to fulfill the configuration. All components are created by factories depending on the components configuration which acts as a parameter for the factory.
    5. Point - Good: The factory creates objects which are independent from each other. On PubSub provider/subscriber per event, one Rpc server/client per method.
    6. Point - Bad: The implementation details of the service components are transparent for the user of the generated interface class.

    | **Option 2:**

    | Based on Option 1, the design can be improved by using binding classes. The binding classes are glue code between COM code and PIPC code. 
    | The binding classes provide public COM specific interfaces for the service components and hide the redirection to PIPC classes. 
    | The factory constructs objects from these binding classes which correlate to the PIPC classes. A service's event component is implemented by a binding event class which redirects to a PIPC provider or subscriber class. 
    | A service's method component is implemented by a binding method class which redirects to a PIPC server or client class.

    .. figure:: binding/DD_COM_PIPC_COMPLIANCE_2.drawio.svg
        :scale: 100%
        :align: center
   
    1. Point - Ok: Slightly improved as the coupling of COM internal classes is strong. The coupling to PIPC classes is still considerable, but details are encapsulated in the binding classes.  
    2. Point - Ok: For each service component, the factory creates an object based on the binding and the properties of the component.
    3. Point - Ok: Generated interface classes do not expose PIPC code anymore.
    4. Point - Good: The factory creates as many event or method class objects, as required to fulfill the configuration. All components are created by factories depending on the components configuration which acts as a parameter for the factory.
    5. Point - Good: The factory creates objects which are independent from each other. On PubSub provider/subscriber per event, one Rpc server/client per method.
    6. Point - Bad: The implementation details of the service components are transparent for the user of the generated interface class.

    | **Option 3:**

    | Based on Option 2, the design can be further improved by using the pointer to implementation idiom. The pointer to implementation idiom is a design pattern which is used to remove the implementation details of a class from its object representation by placing them in a separate class, accessed through an opaque pointer. 
    | This design requires a COM class which holds the pointer to the implementation. 
    | In case of a proxy these classes are ProxyEvent and ProxyMethod. The ProxyEvent and ProxyMethod classes are exposed to the User.
    | In case of a skeleton these classes are SkeletonEvent and SkeletonMethod. The SkeletonEvent and SkeletonMethod classes are exposed to the User.
    | All four classes have a member which is the pointer to the implementation. 
    | The factory constructs an objects of this class for each event service component. As part of the construction, the factory creates a binding class object which, in fact, is the implementation. 
    | The binding class object is referenced by the pointer member of the ProxyEvent or ProxyMethod class.
    
    .. figure:: binding/DD_COM_PIPC_COMPLIANCE_3.drawio.svg
        :scale: 100%
        :align: center
   
    1. Point - Ok: Slightly improved as the coupling of COM internal classes is strong. The coupling to PIPC classes is still considerable, but details are encapsulated in the binding classes.  
    2. Point - Ok: For each service component, the factory creates an object based on the binding and the properties of the component.
    3. Point - Ok: Generated interface classes do not expose PIPC code anymore.
    4. Point - Good: The factory creates as many event or method class objects, as required to fulfill the configuration. All components are created by factories depending on the components configuration which acts as a parameter for the factory.
    5. Point - Good: The factory creates objects which are independent from each other. On PubSub provider/subscriber per event, one Rpc server/client per method.
    6. Point - Good: The implementation details of the service components are removed from the object representation.

    | **Rationale:**
    
    | The described options are an evolution of a possible design to ensure, that a COM service interface with its configured components can be constructed by addressing the design of PIPC. 
    | PIPC does not consider a service, PIPC just considers a provider or subscriber and a server or client. These are components of the COM User Service Interface. 
    | With the design of Option 3 the considerable points are addressed: 
    | The implementation details are hidden from the user, the coupling between the generated classes and PIPC is as loose as possible, and changes in PIPC or COM do not require updates of the other part.
    | The pattern which are used to reach this are the factory pattern and the pointer to implementation idiom. 

    | Further possible improvements:
    | The factory could be an abstract factory using a selector to create the correct objects.
    | The code structure should be further improved by using a Interface Class for ProxyEvent, ProxyMethod, and so on.
    | Additionally PIPC supports with a tailored reactor pattern (see dispatching in PIPC) the handover of callback functions from COM to PIPCs. The handover is encapsulated in the binding classes.
    | But these architecture and implementation details are not required to emphasize the design decision to enforce that PIPC is correctly used in COM. 
    
    | Thus, Option 3 provides the possibility to utilize PIPC updates by changing the binding classes but no other code in COM. Compliance to design decisions in PIPC are ensured within these binding classes. As these classes are of such importance an own sw component was created, see :ref:`SC_COM_BINDING`.


.. des_dec:: Improvement for the Service Factory classes
    :id: DD_COM_SERVICE_FACTORY_IMPROVEMENT
    :status: accepted
    :relates_to: SC_COM_BINDING

    | **Question:**

    | How to improve the Service Factory classes, so that the actual deployment can be used as the selector for the factory?

    | **Decision:**

    | Idea:
    | The selector can be the binding information of a service, like IPC Implicit, IPC explicit or SOMEIP. 
    | Based on this information the factory creates the required objects, where all objects have to implement the same interface.
    | Such a design has some advantages:

    1. The factory can be used for all services, the selector is part of the service configuration. This requires less boilerplate and housekeeping code to satisfy the user configuration.
    2. The code maintainability is improved, as the factory is an abstract factory. The deployment information is encapsulated in the selector class. This class is just designed to carry this information. 
    3. The extensibility is improved, as the factory can be extended by adding new selectors. The factory does not require changes to add new services.
    4. The design improves the separation of business logic/functionality and configuration.

    | The disadvantages are:

    1. The complexity of the combined patterns and idioms is high and requires a deep understanding of the code structure.
    
    | Integration into the current code structure:
    | As most of the code depends on templates the object creation sequences depend on template unrolling. 
    | Additionally the factory has to create other objects for a complete service deployment, which require other configuration information and do not directly depend on the deployment of a service, e.g. E2E.
    | Therefore the abstract factory pattern and the selector have to be tailored for the use to fit to the code structure of COM.
    | First, the factory as abstract factory would require some different factories which implement the abstract factory. This would highly increase the complexity of the code and decrease the maintainability and readability.
    | Second, as we use template unrolling to create all component objects of a service object, the selector should be used select the correct factory and the correct components. 
    | Third, in addition to the component selector, different method types which implement the same interface can be configured, thus a method selector is needed to create the right method component object.
    | Thus, we have to break the pattern and tailor it to our needs. That means, the selecting information is the Binding configuration of a service. Based on this information the selector for the service components can be created.

    .. figure:: binding/DD_COM_SERVICE_FACTORY_IMPROVEMENT_1.drawio.svg
        :scale: 100%
        :align: center
    
    | **Rationale:**

    | The discussed and decided design is an improvement of the situation which we had after the design decision :need:`DD_COM_PIPC_INTEGRATION` and the transition to :need:`DD_CONF_FLATBUFFER`.
    | It combines the possibilities which we have since the transition to flatbuffer because we can reorganize the configuration of a service and the deployment of a service based on our needs. 
    | Thus, a newly introduces NetworkBinding Enum and different Service.hpp classes for each deployment type were created. These classes build the base of the tailored factory + selector pattern.
    | It allows us, to use configuration information to create all required objects for a service in a clean and maintainable way.
    | The template unrolling strategy keeps to be basic mechanism to distinguish between different service components and to create the correct objects.


.. des_dec:: Handling of fields in COM
    :id: DD_COM_FIELD_HANDLING
    :status: accepted
    :relates_to: SC_COM_BINDING

    | **Question:**

    | How to handle fields in COM?

    | **Decision:**
    
    | An AUTOSAR field can have three properties, a notifier, a getter and a setter. In fact, the notifier is an event. A getter and a setter a method. 
    | Also AUTOSAR requires to provide the same APIs to the user to register handlers and methods for the field which are equal to AUTOSAR event and method handling.
    | Thus, a field is can be implemented by an event and two methods which are constructed based on the field configuration.

    | **Rationale:**

    | With the decision to reuse the implementation of events and methods for fields, the field requirements can be automatically satisfied because AUTOSAR requires the same behavior to the field notifier and getter/setter as for its AUTOSAR counterparts. 
    | Thus, the design decision does not only prevent duplicated code, it also ensures, that the field implementation is compliant to the AUTOSAR requirements.


.. des_dec:: Handling of unrecoverable errors during runtime
    :id: DD_COM_UNRECOVERABLE_ERRORS
    :status: accepted
    :relates_to: SC_COM_BINDING

    | **Question:**

    | How to handle unrecoverable errors during runtime?

    | **Decision:**
    
    | According to stakeholder requirements, there are situations which shall be treated as violation.
    | An example is the construction of a skeleton, for which no deployment information can be found by COM. 
    | In such cases COM shall treat such a situation as violation according to SWS_CORE_00003. This requirement states, that either a throw with an appropriate error code or an abortion of the application shall be performed. 
    | The VRTE safety manual forbids to throw exceptions. 
    | As COM satisfies AUTOSAR requirement which require the existence of constructors and named constructors, where named constructors shall be explicitly noexcept, COM should throw in such special situations. 
    | Therefore, the decision is about a rule when to throw and when to abort to satisfy the safety manual and inform the user about COM's behavior. 
    | The background is that the safety manual states in AOU_SW_API_SELECTION, that ASIL-B rated interfaces shall not throw exceptions because otherwise dynamic memory would be allocated during runtime. Which might lead to other undefined behavior. 
    | To prevent such behavior for the COM UserLib, which is rated to satisfy ASIL-B, exception shall not be thrown, as long as not requires otherwise. 

    | Therefore, the general design rule is, that COM shall be noexcept even in situations which are not recoverable. 
    | A CriticalError specified by AUTOSAR shall be used in such situation. It handles a violation according to the AUTOSAR specification and leads to an abort. 
    | The exceptions from this rule are:

    1. if the AUTOSAR standard explicitly requires the existence of a constructor which includes operations which might return non recoverable errors. Then the constructor will throw an exception. 
    2. AUTOSAR explicitly requires to throw an exception. 

    | Therewith, COM satisfies the Assumptions Of Use in the Safety Manual. Namely AOU_SW_NODISCARD Handling of errors and AOU_SW_API_SELECTION to prevent throws.

    | **Rationale:**
    
    | If an error occurs at a point in time from which it is no longer possible to return to a clean state, COM shall return abort the application as the general design rule followed by the whole code base.
    | This can be achieved by calling COM::ErrorHandler::CriticalError. The design rules are based on the safety manual and the AUTOSAR requirements and satisfies the ASIL-B safety rating of the COM UserLib. 
    | Just in rare case explicitly states exceptions from this general design rule are allowed. The functions should then not be used for ASIL-B rated functions. 


**********************
Satisfies Requirements
**********************

.. needtable::
   :filter: type == "sw_req" and "SC_COM_BINDING" in satisfied_by
   :style: table
   :columns: id;content

*********
Tested by
*********

.. needtable::
   :filter: type == "test_spec" and "SC_COM_BINDING" in tests
   :style: table
   :columns: id;status
