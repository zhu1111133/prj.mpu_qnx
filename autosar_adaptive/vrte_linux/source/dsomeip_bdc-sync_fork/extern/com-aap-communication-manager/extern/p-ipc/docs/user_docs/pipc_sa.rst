PIPC Standalone (PIPC-SA)
#########################

PIPC-SA is a subset of PIPC classes, intended for usage within other Function Clusters to streamline and align IPC implementations.
In order to continue efficient development of PIPC within COM, it is kept as submodule there instead of using it as a conan dependency.
That leads to the necesity of separating the published PIPC-SA from the complete PIPC package.

**So please be aware of the following points:**

- **Includes are accessible under a different path: pipc_sa/Syz.hpp instead of pipc/Syz.hpp**
- **Symbols are available under a different namespace: pipc_sa instead of pipc**
- **CMake files are available under a different name: pipc_sa instead of pipc**

The main public API classes are:

- pipc_sa::pimp::Socket
- pipc_sa::shmem::MappedPtr

**Below you can find the doxygen documentation for the two classes with the original namespace "pipc"**

PIMP Socket
-----------

.. uml:: Socket_RelatedClasses.puml

.. doxygenclass:: pipc::pimp::internal::SocketBase
   :project: PIPC
   :members:

.. doxygenclass:: pipc::pimp::Socket
   :project: PIPC
   :members:

.. doxygenclass:: pipc::pimp::Socket< MaxPayload, N, true >
   :project: PIPC
   :members:

MappedPtr
---------

.. uml:: MappedPtr_RelatedClasses.puml

.. doxygenclass:: pipc::shmem::MappedPtr
   :project: PIPC
   :members:
