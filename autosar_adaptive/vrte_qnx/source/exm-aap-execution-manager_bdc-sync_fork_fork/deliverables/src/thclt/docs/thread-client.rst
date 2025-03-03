.. _thread_client:

##########################
Thread Client
##########################

.. sw_comp:: Thread Client
    :id: SC_EXM_THCLT
    :status: accepted

The ThreadClient shall be usable with simplicity and facilitate the creation of threads via a general C++ interface 
without the need for any direct pthread API calls.

**Provided Interface:**
    * :cpp:class:`bosch::vrte::exm::Thread`

**Detailed Design:** 
    * :cpp:class:`bosch::vrte::exm::ThreadAttr`
    * :cpp:class:`bosch::vrte::exm::ThreadCallable`
    * :cpp:class:`bosch::vrte::exm::ThreadAttrParser`
    * :cpp:class:`bosch::vrte::exm::IThreadAttrParserUtility`

***************************
Design Decisions
***************************

.. des_dec:: Thread Client
    :id: DD_EXM_THCLT
    :status: accepted
    :relates_to: SC_EXM_THCLT

    For the creation of a thread, an interface shall be provided similar to the one offered by std::thread. 
    This means that a function with arguments can be given to the class constructor to be taken as the starting 
    function of the thread, and the constructor will immediately lead to the creation of it. 
    Likewise, threads can be joined upon by either explicit request or by destroying the owning Thread object.

    The Thread class shall allow additional, optional features on top of std::thread such as setting thread 
    attributes or others, which are needed for the XAAP.

.. des_dec:: LambdaWrapper Usage
    :id: DD_EXM_THCLT_LAMBDA_WRAPPER
    :status: accepted
    :relates_to: SC_EXM_THCLT

    A lambda is used internally to bind the function’s arguments into an object and make it callable at the start of 
    the thread via an interface. The lambda needs to be forwarded to a templated class, e.g. :cpp:class:`bosch::vrte::exm::LambdaWrapper`, 
    to render it callable and destructible, since its type is anonymous. 
    
    This also means that the storage memory for the lambda must be outside of :cpp:class:`bosch::vrte::exm::LambdaWrapper`, 
    because the lambda must be created before it can be forwarded.
    This results in an upper class :cpp:class:`bosch::vrte::exm::ThreadCallable` owning two objects. 
    
    - One for storage of the lambda, and 
    - the :cpp:class:`bosch::vrte::exm::LambdaWrapper` for managing it. 
    
    The :cpp:class:`bosch::vrte::exm::LambdaWrapper` is associated to the lambda and can call & destruct it, but both the :cpp:class:`bosch::vrte::exm::LambdaWrapper` 
    and the Lambda are technically owned by :cpp:class:`bosch::vrte::exm::ThreadCallable`.

    Constraints:

    Functions with variable references as inputs cannot be used as threads (which is the same with std::thread). 
    Reference input arguments could be wrapped with a function like std::ref, though.

    The lambda for capturing the function and its arguments has limited memory, which restricts the amount & size of arguments 
    that can be passed. Failure of storing the lambda is reported during compile-time by a static assertion.


***************************
Satisfies Requirements
***************************

.. needtable::
    :filter: type == "sw_req" and "SC_EXM_THCLT" in satisfied_by
    :style: table
    :columns: id;content

***************************
Tested by
***************************
.. needtable::
    :filter: type == "test_spec" and "SC_EXM_THCLT" in tests
    :style: table
    :columns: id;status
   