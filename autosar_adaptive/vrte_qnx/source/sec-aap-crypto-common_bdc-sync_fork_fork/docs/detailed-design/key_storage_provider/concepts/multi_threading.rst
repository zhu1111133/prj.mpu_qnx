Multi-Threaded access to CryptoObjects
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

CryptoObjects might need simultaneous access from multiple threads i.e. a key might be used in multiple different crypto contexts, which may reside in different threads.
On the other hand CryptoObjects are potentially confidential information, which might need restrictive storage constraints and specific handling.
Furthermore, the resources which fulfil the restrictive storage constraints are limited.
In order to fulfil all these goals, all CryptoObjects are commonly stored in the RuntimeKeyContainer.
Hereby the RuntimeKeyContainer can make use of an appropriate restrictive storage mechanism.
Furthermore, in order to allows multi-threaded access to the data, certain restrictions are implemented and need to be followed in order to use content of the RuntimeKeyContainer.

Each element in the RuntimeKeyContainer is therefore in one of the two states: writeable or read-only.

A writeable element can be modified via APIs of the RuntimeKeyContainer e.g. new data can be stored in the element or the content properties can be changed. 
As long as the state is writeable, reading of the data is not allowed.

In order to access the data, the element needs to be switched into the read-only state via an RuntimeKeyContainer API. 
After this switch, the data of the element can be accessed, however no modifications are possible.
Hereby, it is not possible to switch the element back into the writeable state.
This is due to the fact, that some entity may have already requested and stored a reference to the data stored in the element.

By implementing this state handling, a concurrent read access to CryptoObjects is possible, while still having a single, dedicated storage location.
