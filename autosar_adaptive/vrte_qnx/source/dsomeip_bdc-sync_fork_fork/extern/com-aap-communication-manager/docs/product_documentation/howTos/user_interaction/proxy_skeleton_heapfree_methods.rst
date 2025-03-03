.. _HEAPFREE_METHODS_PROXIES_SKELETONS:

How to allocate a promise in a method on skeleton side
******************************************************

Users must be careful when creating promises, since by default they are created
on the heap.
If heap-allocations are not desired, an allocator and a safe memory resource
should be used.

For details about the safe memory resource and allocator, refer to the ara::core documentation.

First create the safe memory resource and the allocator.

.. code-block:: c++

    ara::core::pmr::safe_memory_resource promiseResource_{ara::core::pmr::get_storage_requirement_of_promise<T,N>()};
    ara::core::pmr::polymorphic_allocator<int> promiseAllocator_{&promiseResource_};

You can use the function `std::size_t ara::core::pmr::get_storage_requirement_of_promise<T,N>()`
for determining the required memory size for N number of promises for type T, which will exist 
at the same time during runtime.

.. attention::

    It has to be made sure that the memory resource outlives all instantiated
    objects allocated in it. Destroying the memory resource too soon, will lead
    to undefined behavior.

It may be useful to test if the memory recourse has enough space for
allocating the promise. It may be necessary to protect the probe of the
allocation and the actual allocation with a mutex against other threads
allocating in parallel.

.. literalinclude:: ../../../../tests/examples_heap_free/someip/skeleton/main.cpp
    :language: cpp
    :start-after: start_doc_tag_skeleton_heapfree_methods_promise_probe_allocation
    :end-before: end_doc_tag_skeleton_heapfree_methods_promise_probe_allocation

Finally, the promise can be allocated and used normally.

.. literalinclude:: ../../../../tests/examples_heap_free/someip/skeleton/main.cpp
    :language: cpp
    :start-after: start_doc_tag_skeleton_heapfree_methods_promise_allocate
    :end-before: end_doc_tag_skeleton_heapfree_methods_promise_allocate

A full example can be found in `tests/examples_heap_free/someip/skeleton/main.cpp`.

How to use a continuation clause ("then") on futures
****************************************************

A future allows to add a function or lambda to it, that will be executed once
the future becomes ready. In order not to use the default heap allocation, one
has to be careful to specify a custom allocator for it.

.. literalinclude:: ../../../../tests/examples_heap_free/someip/proxy/main.cpp
    :language: cpp
    :start-after: start_doc_tag_proxy_heapfree_future_then_allocate
    :end-before: end_doc_tag_proxy_heapfree_future_then_allocate

For creating a safe memory resource and an allocator refer to the previous
section.
You can use the function `std::size_t ara::core::pmr::get_storage_requirement_of_callable<T,N>()`
for determining the required memory size for N number of callables of type T, which will exist 
at the same time during runtime.

The `then`-function returns a new future, whose type depends on the function or
lambda passed in. It should be tested for validity, in case the allocation
failed.

.. literalinclude:: ../../../../tests/examples_heap_free/someip/proxy/main.cpp
    :language: cpp
    :start-after: start_doc_tag_proxy_heapfree_future_then_check
    :end-before: end_doc_tag_proxy_heapfree_future_then_check

A full example can be found in `tests/examples_heap_free/someip/proxy/main.cpp`.
