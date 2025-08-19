.. _dd_safeallocator:

Dynamic Memory Management
=========================

Collectively represents all classes & supporting constructs that help with dynamic memory allocation & management
within allocator-aware types in :need:`SB_CORETYPES` and by users from the xAAP platform (or) applications layer.


Polymorphic Allocator
---------------------

.. doxygenclass:: ara::core::pmr::polymorphic_allocator
   :project: ara-core
   :members:
   :protected-members:
   :private-members:
   :undoc-members:


Memory Resource
---------------

.. doxygenclass:: ara::core::pmr::memory_resource
   :project: ara-core
   :members:
   :protected-members:
   :private-members:
   :undoc-members:


Default Memory Resource
-----------------------

.. doxygenfunction:: ara::core::pmr::create_default_memory_resource
   :project: ara-core

.. doxygenfunction:: ara::core::pmr::destroy_default_memory_resource
   :project: ara-core

.. doxygenfunction:: ara::core::pmr::get_default_resource
   :project: ara-core


New/Delete Memory Resource
--------------------------

.. doxygenclass:: ara::core::pmr::internal::new_delete_memory_resource
   :project: ara-core
   :members:
   :protected-members:
   :private-members:
   :undoc-members:

.. doxygenfunction:: ara::core::pmr::get_new_delete_resource
   :project: ara-core


Helper Utilities
----------------

.. doxygenfunction:: ara::core::pmr::calculate_map_capacity_in_bytes
   :project: ara-core

.. doxygenfunction:: ara::core::pmr::calculate_vector_capacity_in_bytes
   :project: ara-core

.. doxygenfunction:: ara::core::pmr::get_storage_requirement_of_promise
   :project: ara-core

.. doxygenfunction:: ara::core::pmr::get_storage_requirement_of_callable
   :project: ara-core

.. doxygenfunction:: ara::core::pmr::get_size_of_promise_instance
   :project: ara-core

.. doxygenfunction:: ara::core::pmr::get_size_of_callable_instance
   :project: ara-core


Safe Memory Resource
--------------------

.. doxygenclass:: ara::core::pmr::safe_memory_resource
   :project: ara-core
   :members:
   :protected-members:
   :private-members:
   :undoc-members:


Thread Safe Memory Resource
---------------------------

.. doxygenclass:: ara::core::pmr::thread_safe_memory_resource
   :project: ara-core
   :members:
   :protected-members:
   :private-members:
   :undoc-members:


Two-Level Segregated Fit (TLSF) Implementation
----------------------------------------------

.. doxygenfunction:: ara::core::tlsf::create_from_memory_pool
   :project: ara-core

.. doxygenfunction:: ara::core::tlsf::malloc
   :project: ara-core

.. doxygenfunction:: ara::core::tlsf::free
   :project: ara-core

.. doxygennamespace:: ara::core::tlsf::internal
   :project: ara-core


Global Memory Pool
------------------

.. doxygenclass:: ara::core::pmr::GlobalSafeMemoryPool
   :project: ara-core
   :members:
   :protected-members:
   :private-members:
   :undoc-members:
