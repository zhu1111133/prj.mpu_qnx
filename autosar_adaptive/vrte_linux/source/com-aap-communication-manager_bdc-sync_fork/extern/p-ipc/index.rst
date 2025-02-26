The **P** IPC
=============

.. warning::
  This documentation is **internal** and not meant for the customer!

Welcome to the `PIPC` documentation!

PIPC is a middleware for interprocess communication with a socket-like API and further layers to support Publish/Subscribe and RPC communication patterns.
The 'P' in `PIPC` stands for...

Performant
   Blazing-fast communication and support for zero-copy mechanics.
   All the communication code is carefully optimized for optimal performance and 
   state-of-the-art lock-free algorithms are used to maximize throughput 
   and prevent potential priority inversion issues in realtime systems.

Polite
   Security concerns are considered and addressed. PIPC doesn't connect communication peers automatically, they have to ask nicely!

Paranoid
   It is designed with Mixed Criticality Systems & FFI in mind. The processes' communication entities are kept substantially separate,
   while the critical elements for copying data and signaling perform thorough sanity checks.

In order to streamline all the IPC implementations of all the Function Clusters within the project, a subset of the whole PIPC package is provided: PIPC-SA (PIPC Standalone).
This subset has two main components to be used:

- pimp: Performant message passing
- shmem: Handling of shared memory

For more details on the public API of the main classes, see the documentation in :doc:`./docs/user_docs/pipc_sa`.

..
   Requirements are commented out because they have too many points, which are neither up to date nor really agreed on!
   .. toctree::
      :maxdepth: 2
      :caption: Top-level requirements
      
      docs/requirements/requirements.rst


.. toctree::
   :maxdepth: 1
   :caption: Documentation

   docs/user_docs/product_doc.rst
   docs/user_docs/pipc_sa.rst
   docs/user_docs/release_notes.rst
   docs/user_docs/known_limitations.rst


.. toctree::
   :maxdepth: 1
   :caption: Developer Documentation

   docs/developer_docs/developer_docs.rst
   docs/doxygen.rst


.. toctree::
   :maxdepth: 1
   :caption: Engineering Artifacts

   docs/requirements/requirements.rst
   docs/architecture/architecture.rst
   docs/detailed_design/index.rst
   docs/tests/tests.rst


.. toctree::
   :maxdepth: 2
   :caption: Open Points
   
   docs/open_points/open_points.rst
