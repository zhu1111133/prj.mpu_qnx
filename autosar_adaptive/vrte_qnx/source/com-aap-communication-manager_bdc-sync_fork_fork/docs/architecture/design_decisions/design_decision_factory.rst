****************
Design Decision
****************

.. des_dec:: Binding Factory
    :id: DD_BINDING_FACTORY
    :status: draft
    :relates_to: SC_COM_SERVICE_DEPLOYMENT


    **Disclamer:** This document is not finished yet and not completely up-to-date.


    **Problem Description:** Currently the serializers are generated and need to be exchanged to enable different serializer settings.
    This should be possible without recompiling the application using COM and therefore the serializers.
    Hence it shall be possible to move out the serializers into a shared library.
    The challenge is how to attach and access the code in this library.
    A basic decision already made is that a factory should be used to guarantee a clean interface and a separation between the application-used interface and the details which can later be exchanged.

    **Solution Approach:** Three solutions are evaluated.

    **Serializer Factory:** Located in folder prototypes/serializer_factory.

    The factory-interface is implemented in the generic code delivered from the VRTE (needs to be compiled at customer side in order to support the user-defined datatypes), and a dedicated serializer factory is generated.

    **Service Factory:** Located in folder prototypes/service_factory.

    The factory-interface is generated at customer side and only generic parts are delivered as code from VRTE (the generator is of course also delivered from VRTE).

    **Generic Proxy/Skeleton factory:** Current implementation.

    A generic Proxy and Skeleton factory is provided, which receives generic serializers from the generated layer on invocation.


    **Commonalities:**
    In all examples the skeleton files are assumed to be generated as well as the serializers.
    Both approaches have the same code as "main" which is meant as the COM-user application.
    Also the impl_type_Bar.hpp (datatype Bar) and impl_type_Bar2.hpp (datatype Bar2) are the same in both approaches.
    In order to identifiy the most problems in the examples without spending too much effort the user-applications contain two services each with one event of type Bar.

    Each service should use a different binding and a different serialization.
    The different bindings are depicted as eventsender-type1.hpp and eventsender-type2.hpp and the different serializers are part of the "hand-generated" files starting with (S/s)ervice* .
    When building and running the examples one can observe the different bindings and serializers by the output they produce on the shell.

    Also the services and the event-senders are considerably simplified.

    **Type Safety:**
    The datatype Bar2 is only used to demonstrate the type-safety of the shared-object-approach.

    For service 1 there exists an alternative version for the parts going into the shared library which uses Bar2 instead of Bar. Both applications complain in this case in one way or the other. The idea here is to detect the following likely bug scenario:

    * The developer generates code using datatype Bar2 and builds the application and the shared library from them.
    * Later the developer refactors the code and uses datatype Bar instead, but only regenerates and rebuilds the application without rebuilding the library.
    * Alternatively the developer may rebuild the library, but forgets to deploy it on the target, so an outdated version is available.
    * In those cases, there should be a complaint about type mismatch.

    In the case of the Service Factory, the additonal template type ensures this error is found at startup link type latest

    `./a.out: symbol lookup error: ./a.out: undefined symbol: _ZN8service115service1factory16get_event1senderI3BarEEP11eventsenderIT_Ev`

    In case of the Serializer Factory, the type missmatch is either detected at compile time, or can only be detected at runtime (due to a missing registered serializer). See the README.md for details.

    **Remarks on the prototype code:**
    
    * The Service Factory code contains an example for static code-based configuration of the factory class.
    * There is no such example in the Serializer Factory prototype. There is no factory class, but only a function call.
    For configuration options a class may be preferrable.


    **Pros and Cons:** Main differences are that in case of the Serializer Factory, the appropriate serializer for a service is done by using the factory-aggregation example from the factory-aggregator folder.
    In contrast for ther Service Factory the appropriate serializer is found via startup-linker and namespaces 

    .. _table_pros_cons:
        
        +-----------------------------------------+---------------------------------------------------------------------+------------------------------------------------------------------------------------+----------------------------------------------------------------+
        | Issue                                   | Service Factory                                                     | Serializer Factory                                                                 |  P/S Factory                                                   |
        +-----------------------------------------+---------------------------------------------------------------------+------------------------------------------------------------------------------------+----------------------------------------------------------------+
        | Serializer lookup time                  | \+ efficient                                                        | \- runtime overhead, but only at initialization time                               |  \+ efficient                                                  |
        +-----------------------------------------+---------------------------------------------------------------------+------------------------------------------------------------------------------------+----------------------------------------------------------------+
        | Wrong/missing serializers               | \+ lead to startup linker error                                     | \- can only be detected at runtime                                                 |  \+ lead to startup linker error (?)                           |
        +-----------------------------------------+---------------------------------------------------------------------+------------------------------------------------------------------------------------+----------------------------------------------------------------+
        | Binding selection                       | \+ at runtime or code generation time (depending on implementation) | \- at runtime (selection code is in the compiled application)                      |  \- at runtime (selection code is in the compiled application) |
        +-----------------------------------------+---------------------------------------------------------------------+------------------------------------------------------------------------------------+----------------------------------------------------------------+
        | Compatability with exiting generators   | \+ works with existing tooling                                      | \- requires tooling change to work (generation of type-specific factory aggregator)|  \+ works with existing tooling                                |
        +-----------------------------------------+---------------------------------------------------------------------+------------------------------------------------------------------------------------+----------------------------------------------------------------+
        | Amount of generated code                | \- generated factory interface                                      | \+ generic interface, but additional type specific cpp file                        |  \+ minimum generated code                                     |
        +-----------------------------------------+---------------------------------------------------------------------+------------------------------------------------------------------------------------+----------------------------------------------------------------+
        | Content of factories                    | \- contains more than (de-)serializers                              | \+ contains only (de-)serializers and the respective factories                     |  \+ minimum, but complex code using template argument unrolling|
        +-----------------------------------------+---------------------------------------------------------------------+------------------------------------------------------------------------------------+----------------------------------------------------------------+


    **Decision:** After previously selecting the Service Factory approach for its simple and easy implementation,
    we switched to the generic Proxy / Skeleton factory.

    This resolves the serialization selection problem by forwarding serializers in the generated code of proxies and skeletons.
    This may cause trouble when more bindings are added, but this problem will be addressed once imminent.


    **Outlook:** In case the serialization code of a type (e.g. Bar in the example) will become more generic and e.g. runtime configurable, all approaches will become essentially the same with regards to serializer selection, as an explicit lookup of serialization code is not required anymore.
    This would lead to a removal of the aggregation factory in the Serializer Factory case and the possiblity to remove the service factory in the Service Factory case.
