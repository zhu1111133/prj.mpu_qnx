# Prototype code for a service-specific factory which may (or may not) a generic base class

Compile service1factory.cpp and service2factory.cpp into libservices.so 

Compile main.cpp and generic-factory.cpp and Service1Skeleton.cpp and Service2Skeleton.cpp into the main program and link it against libserializer.so 

Alternate options:
The service1factory_alt.cpp is an example with a wrong type to demonstrate the type safety (does not compile).
The service2factory_alt.cpp is an example which uses the runtime binding (eventsender type) selection.

"generated" code:
Every file starting with service* or Service*, as well as impl_type_Bar* (not through COM ftl files).

Alternatively the service* files can also be compiled into the main program.

Compile the lib with 

g++ -fPIC -shared <files> -o libservices.so 

and the rest with

g++ <files> -L. -lservices

Run with

LD_LIBRARY_PATH=./ ./a.out
