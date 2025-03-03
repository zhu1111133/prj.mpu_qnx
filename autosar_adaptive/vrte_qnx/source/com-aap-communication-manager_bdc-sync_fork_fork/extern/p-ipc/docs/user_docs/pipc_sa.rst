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
- pipc_sa::psx::AccessControlList

**Below you can find the doxygen documentation for the classes which are situated in the original namespace "pipc"**

PIMP Socket
-----------

.. uml:: Socket_RelatedClasses.puml

* `pipc::pimp::internal::SocketBase <../../doxygen/html/classpipc_1_1pimp_1_1internal_1_1SocketBase.html>`_

* `pipc::pimp::Socket <../../doxygen/html/classpipc_1_1pimp_1_1Socket.html>`_

* `pipc::pimp::Socket< MaxPayload, N, true > <../../doxygen/html/classpipc_1_1pimp_1_1Socket_3_01MaxPayload_00_01N_00_01true_01_4.html>`_

MappedPtr
---------

.. uml:: MappedPtr_RelatedClasses.puml


The MappedPtr provides an explicit constructor to create and initialize a new MappedPtr object. If the default constructor is used, it has to be followed by a call to init(..) to initialize the object.
In all cases the explicit constructor shall be in favour of the default constructor. The default constructor is just provided for the creation of vectors or arrays of MappedPtrs. 
When creating a MappedPtrs of type const-.. by the method create the memory is not readonly it can still be overwritten by a dirty const_cast.

`pipc::shmem::MappedPtr <../../doxygen/html/classpipc_1_1shmem_1_1MappedPtr.html>`_

AccessControlList
-----------------

Class used to control file permissions.

.. uml:: AccessControlList.puml

How to use it:
   1. Create an AccessControlList object for the file using a file descriptor or a file path.
   2. Add the wanted permissions to the entry list using AccessControlList::addPermissionEntry.
   3. Apply the permissions from the entry list to the file using AccessControlList::writePermissionsToFile. A ReturnCode::kOk will be returned in case permissions were added successfully, an error code otherwise.

`pipc::psx::AccessControlList <../../doxygen/html/classpipc_1_1psx_1_1AccessControlList.html>`_

.. _PIPC_SA_CONFIGURATION_ACL:

Configuration and Integration
-----------------------------

See :doc:`integration_advice`.
