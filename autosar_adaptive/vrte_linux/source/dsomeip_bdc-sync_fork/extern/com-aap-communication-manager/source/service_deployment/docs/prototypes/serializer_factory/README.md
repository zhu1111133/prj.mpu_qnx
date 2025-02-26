# Prototype code for a generic event factory and a generated serialization factory

Compile Bar_FactoryAggregator.cpp, Service1_Bar_Serializer.cpp and Service2_Bar_Serializer.cpp into
libserializer.so .

Compile EventFactory.cpp, main.cpp, Service1Skeleton.cpp and Service2Skeleton.cpp into the main program and link it against libserializer.so .

Alternate options:
The Service1_Bar_Serializer_alt.cpp is an example with a wrong type to demonstrate the type safety. Bar2_FactoryAggregator.cpp can also be added in this case (this would be the case in the likely error scenario). If Bar2_FactoryAggregator.cpp is added the error will be detected at runtime otherwise at startup link time.

"Generated" code:
Every file starting with Service* and the Bar_FactoryAggregator.cpp (special generation needed to avoid duplication), as well as impl_type_Bar* (not through COM ftl files).

Alternatively the files used in the *.so can also be compiled into the main program.


Compile the lib with 

g++ -fPIC -shared <files> -o libserializer.so

and the rest with

g++ <files> -L. -lserializer

Run with

LD_LIBRARY_PATH=./ ./a.out
