shmem
#######

The Shmem component provides the functions to handle shared memory files. It includes the creation, management and closure of these files.
The lifetime of a file handle is organized via the MappedPtr class which acts as a smart pointer.
Be informed, that all Shmem classes redirect to the PIPC ErrorHandler which leads to an exit() or abort() based on the critically.

.. uml:: Shmem_Classes.puml


API (doxygen)
=============

`Link to doxygen page <../../../doxygen/html/namespacepipc_1_1shmem.html>`_.
