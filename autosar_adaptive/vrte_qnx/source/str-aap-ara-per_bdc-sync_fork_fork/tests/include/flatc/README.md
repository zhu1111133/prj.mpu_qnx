Normally our UTs are structured like so:
- declaration of type not being tested is included from header file in `/source/*`
- definition of that type comes from a mock file in `/tests/include/tests/mocks/*`
- the UT links against the `.cpp` file of the type being tested, and the definitions of non-tested types come from mock headers

This above only works when declaration and definition are separated into `.h` and `.cpp` files.  
Importantly, the compiler cannot see the definitions of non-tested types, and relies on the linker to provide them.

With the flatbuffers generated header file, the definitions are provided directly in the header file.  
This makes them impossible to mock with conventional means, since you would break the One-Definition-Rule (ODR) and get 
a compiler error.

Instead, we provide our own header file with the same name, but all the types are replaced with their mock equivalents.  
When a file from `/source/*` includes the generated header file, which file gets included depends on how it is being built:
- if it's built as part of `ara-per-lib` target, then the real header file is included
- if it's built as part of any `ara-per-test-*` target, then the mock header file is included
