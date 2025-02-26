
Design Decisions
================


.. des_dec:: PIPC Architecture
    :id: DD_PIPC_ARCHITECTURE
    :status: accepted
    :relates_to: 
        SC_PIPC_DAEMON, SC_PIPC_QNX, SC_PIPC_LINUX, SC_PIPC_FIELD, SC_PIPC_NETWORK, SC_PIPC_E2E, SC_PIPC_PIMP, SC_PIPC_PROC_REG,
        SC_PIPC_PROTOCOL, SC_PIPC_PUB_SUB, SC_PIPC_QUEUE, SC_PIPC_RPC, SC_PIPC_RTE, SC_PIPC_SD, SC_PIPC_SESSION, SC_PIPC_SHMEM,
        SC_PIPC_TRANSPORT

    **Question:**

    Develop a custom IPC implementation or use open source implementation Iceoryx?

    **Decision:**

    Custom IPC implementation shall be developed, called PIPC.

    **Rationale:**

    Custom IPC implementation is required, as some properties from Iceoryx make it unsuitable in a safety-critical system (i.e. lack of FFI).
    Additionally, multiple required features are missing in Iceoryx (e.g. RPC, IAM).

    For extended rationale and overview of the PIPC architecture refer to the following `presentation <../../_static/211206_PIPC_Architecture.pptx>`_.

.. des_dec:: Preallocation of listener threads in Daemon
    :id: DD_PIPC_DAEMON_PREALLOCATE_THREADS
    :status: accepted
    :relates_to: SC_PIPC_DAEMON
    
    **Question:**

    How to preallocate the listener threads at Daemon startup?

    **Decision:**

    At the startup of the Daemon, it is possible to start the listener threads for all the entries in the ProcRegistry, because the proc entries are already initialized and the sd sockets are created.
    Taking into consideration the big number of threads to be created, in order to save memory, the thread stack size will be set to 16 KB

    **Rationale:**
    
    According to the safety manual, it is not allowed to perform dynamic heap allocation after kRunning is reported.
    The creation of threads includes dynamic resource allocation, and in order to not violate the safety manual, the threads shall be preallocated during initialization.
    
.. des_dec:: Toggle mechanism for preallocation of listener threads in Daemon
    :status: accepted
    :relates_to: SC_PIPC_DAEMON, SC_PIPC_SD
    
    **Question:**

    Can the allocation mode of listener threads be configured at runtime?

    **Decision:**

    The allocation mode of listener threads in the Daemon can be controlled using environment variable ``PIPC_PREALLOCATE_THREADS``:

    - in case ``PIPC_PREALLOCATE_THREADS`` is set to ON, the listener threads will be started at the startup of the Daemon
    - in case ``PIPC_PREALLOCATE_THREADS`` is set to OFF, listener threads will be started at new connection requests
    - in case ``PIPC_PREALLOCATE_THREADS`` is not set, the default option will be used which is dynamic allocation

    **Rationale:**
    
    The toggle mechanism enables the possibility to switch the allocation mode of listener threads, for specific situations where a defined allocation mode is wanted.


.. des_dec:: Thread-safety for sending messages on the Socket
    :id: DD_PIPC_PIMP_THREAD_SAFETY
    :status: accepted
    :relates_to: SC_PIPC_PIMP, SC_PIPC_QUEUE
    
    **Question:**

    How to ensure that sending messages on the Socket is thread-safe?

    **Decision:**

    Pimp Sockets communications channels are configured to use a Multi-Producer, Single-Consumer lock-free queue which allows multiple threads to enqueue messages to a queue, and allows only one thread to dequeue from it.
    For the Sockets with notifier, a lock shall be used to make the send+notification operation atomic.

    **Rationale:**
    
    According to :need:`SWS_PIPC_SA_00050` sending messages on the Socket may be done concurrently.

.. des_dec:: Access Posix interface
    :id: DD_PIPC_PSX
    :status: accepted
    :relates_to: SC_PIPC_PSX
    
    **Question:**

    How to access the Posix interface efficiently and maintainably?

    **Decision:**

    Wrapper functionality is needed for the exchange of Posix functionality.    

    **Rationale:**
    
    The use of wrappers enables better interchangeability of Posix functionality.

.. des_dec:: Access Control List permissions array
    :id: DD_PIPC_PSX_ACL_PERMISSIONS
    :status: accepted
    :relates_to: SC_PIPC_PSX
    
    **Question:**

    How to store acl permissions without heap allocation?

    **Decision:**

    Permissions should be stored in a std::array with a maximum of PIPC_MAX_PERMISSION_ENTRIES. 

    **Rationale:**
    
    To adhere to the safety manual standards, it is necessary to store data on the stack during application runtime 
    to prevent heap exceptions in case the system runs out of memory. 
    In order to achieve this, permissions are now stored in a std::array, on stack, instead of a utils::Vector.

.. des_dec:: Introducing Method Server Classes Invariants
    :id: DD_PIPC_RPC_INVARIANTS
    :status: accepted
    :relates_to: SC_PIPC_RPC
    
    **Question:**

    How to keep track of the active and the invalid method calls to be able to remove heap-allocation from method queues, then-context, etc.?

    **Decision:**

    Introducing two new class invariants:

    - The first one (validRequestCnt) keeps track of the active method calls (from receiving to replying). It is incremented by 1 when the server receives a new request, decremented by 1 when sending the reply and performs -n for the disconnected client's pending requests. This only applies to non fire and forget methods.
    - The second one (invalidRequestCnt) keeps track of the invalid method calls which are still present in the skeleton's method queue. It is decremented by 1 when the method queue hits an empty pendingRequests queue or when a request is received in the local queue. The counter performs +n for the client's invalid requests still present in the method queue after he disconnected.
    
    The maximum value (PIPC_MAX_PENDING_RPC_REQUESTS) should be state in the invariants.

    **Rationale:**
    
    To adhere to the safety manual guidelines, we must remove heap-allocation.
    The first counter was added because we could run into the scenario where requests were made, popped from the pendingRequests queue, but are not finished by the time a client makes another request. In order to avoid overflow, we must keep track of all the method requests.
    The second counter is needed because we get into a situation where a client disconnects, the pendingRequests queue is cleared, but they remain active in the method queue, so we must track them and not allow any other request to be made until those are also cleared. Another solution could have been to implement removal on skeleton side, but that operation is too expensive.

.. des_dec:: Preallocation of listener threads in SD Runtime
    :id: DD_PIPC_SD_PREALLOCATE_THREADS
    :status: accepted
    :relates_to: SC_PIPC_SD
    
    **Question:**

    How to preallocate the listener threads at SD Runtime startup?

    **Decision:**
    
    The Runtime will contain a configurable size thread pool. The threads from the pool will be created at startup , and they will wait on a semaphore until they are put to listen to a specific socket. They will store an internal state, to know which are available and which are busy.
    The Runtime will offer a function `setConnectionThreadPoolSize` which, when called, it will set the size of the thread pool and will preallocate the configured number of threads. In case this function is not called or is called with value 0, the listener threads will be created dynamically, at connection requests.
    

    **Rationale:**
    
    According to the safety manual, it is not allowed to perform dynamic heap allocation after kRunning is reported.
    The creation of threads includes dynamic resource allocation, and in order to not violate the safety manual, the threads shall be preallocated during initialization.

.. des_dec:: Cache line size in C++17
    :id: DD_PIPC_UTILS
    :status: accepted
    :relates_to: SC_PIPC_UTILS
    
    **Question:**

    The efficiency of synchronization primitives can be greatly increased by
    placing values in different cache lines.
    The required value alignment is determined by the size of a single cache
    line.
    But how can the size of a single cache line be determined?

    **Decision:**

    The size of a cache line is assumed to be 64 bytes.

    **Rationale:**

    Initially, we assumed that the cache line size is 64 bytes.
    Starting with C++17 the standard library provides a constant named
    ``std::hardware_destructive_interference_size`` for exactly this purpose.
    The constant is optional and its existence can be determined via the
    ``__cpp_lib_hardware_interference_size`` feature-test macro.

    However, this feature-test macro is not reliable, because i.e. the
    QNX compiler defines it but not the constant.

    As a countermeasure a CMake check with the ``check_cxx_source_compiles``
    function was implemented that checked whether the constant exists.
    Depending on the outcome, the constant or the assumed size of 64 bytes was
    used.

    After a second thought all changes were reverted back to the original.
    The reasons for this are:
    
    * QNX as the main target does not define the constant. As a result, the main
      target would always use the fallback value.
    * The value of ``hardware_destructive_interference_size`` is expected to be
      imprecise unless the compiler generates code exactly for the specific
      target processor.
    * A cache line size of 64 bytes is used in almost all modern x86-64
      processors. It is also a sensible default value for ARM, although older
      processors have only used 32 byte wide lines.
      For more information see the "L1 Data cache" entries in the
      `7zip benchmark results <https://www.7-cpu.com/>`_.
      It is most likely that ``hardware_destructive_interference_size`` is set
      to 64, anyhow.

.. des_dec:: Introduction of FixedString
    :id: DD_PIPC_UTILS_FIXED_STRING
    :status: accepted
    :relates_to: SC_PIPC_UTILS
    
    **Question:**

    How to use strings without heap allocation ?

    **Decision:**

    Utils FixedString must be introduced that has a maximum capacity and is located on the stack.
    The FixedString must be 0 terminated.

    **Rationale:**
    
    To be in compliance with the safety manual, data must be stored on the stack during runtime 
    of applications so that heap exceptions do not occur if the system is out of memory. 
    Thus, a FixedString which uses stack memory shall be used.

.. des_dec:: FixedString max capacity
    :id: DD_PIPC_UTILS_FIXED_STRING_MAX_CAPACITY
    :status: accepted
    :relates_to: SC_PIPC_UTILS
    
    **Question:**

    How to not cause Thread Exceptions when creating FixedStrings on Thread Stack

    **Decision:**

    Introduce a static assert that checks the FixedString max capacity to be lower or equal to 1024.

    **Rationale:**
    
    The static assert will cause the compilation to fail if FixedString with more than 1024 characters are created.

.. des_dec:: FixedString insufficient capacity
    :id: DD_PIPC_UTILS_FIXED_INSUFFICIENT_CAPACITY
    :status: accepted
    :relates_to: SC_PIPC_UTILS
    
    **Question:**

    How to proceed if the FixedString has insufficient capacity to store the data ?

    **Decision:**

    Call ErrorHandler::CriticalError() if there is insufficient space.

    **Rationale:**
    
    There should be sufficient space to store the data + the 0 terminated character. If the stack memory is not sufficient to store
    all the information, ErrorHandler::CriticalError() must be called because this shows that there is a programmer error.


.. des_dec:: Annotate public member functions with noexcept
    :id: DD_PIPC_NOEXCEPT
    :status: accepted
    :relates_to: SC_PIPC_PIMP, SC_PIPC_PSX, SC_PIPC_SHMEM, PUB_ACCESS_CONTROL_LIST, PUB_MAPPED_PTR, PUB_SOCKET

    **Question:**

    How to ensure that public member functions do not throw exceptions?

    **Decision:**

    Public member functions must be annotated with the ``noexcept`` keyword.
    Constructors, copy constructors and copy operators are excluded from this
    rule.

    **Rationale:**

    The compiler produces warnings, if a ``throw`` statement is used inside
    ``noexcept`` annotated functions. Moreover, a thrown exception leads to a
    call to ``std::terminate()`` which will terminate the whole program.

.. des_dec:: Function return valid values only or a return code
    :id: DD_PIPC_RETURN_CODE
    :status: draft
    :relates_to: SC_PIPC_PIMP, SC_PIPC_SHMEM, PUB_ACCESS_CONTROL_LIST, PUB_MAPPED_PTR, PUB_SOCKET

    **Question:**

    Should public member functions be allowed to return values that indicate
    a special circumstance (like an error) or an invalid value (like `nullptr`
    or `-1` for an invalid file descriptor)?

    **Decision:**

    Public member function shall only return valid values; or if they may
    return invalid values or error, they shall return a return code and use
    an out-parameter for the value.

    **Rationale:**

    If special values (for errors or invalid data) were allowed, there is no
    way of ensuring that they are handled in a special way. This
    would lead to detecting the error indirectly only later or not at all.
    Forcing to use a return code to be returned, ensures that errors and invalid
    conditions are handled or explicitly forwarded directly after the call.
    Moreover, the out-parameter always contains a valid value if the return
    code is kOk.

.. des_dec:: Integrate loan pattern in pipc design
    :id: DD_PIPC_LOAN 
    :status: accepted
    :relates_to: SC_PIPC_LOAN
    
    **Question:**

    How can the current pipc design be adapted to integrate the loan pattern?

    **Decision:**

    With the introduction of creditors and debitors, it must be ensured that loans are granted properly. This can be achieved if the provider checks whether 
    the subscriber has free slots and only if this is the case is a loan granted.

    **Rationale:**
    
    The decision may result in the subscriber missing an event if the subscriber did not have a free slot at the time the provider checked the free slots.
    Mechanisms can be implemented to ensure that no events are missed. The risk of missed events or the effort for a workaround for this is estimated to be 
    lower than the benefit derived from the implementation of this pattern. 

.. des_dec:: Ensure correct subscription
    :id: DD_PIPC_SUBSCRIPTION
    :status: accepted
    :relates_to: SC_PIPC_LOAN
    
    **Question:**

    With the changes resulting from :need:`DD_PIPC_LOAN`, how to ensure that a subscriber receives all the events for which they have registered?

    **Decision:**

    For all events and fields where a EventReceiveHandler is registered after the Subscribe(n), at least once after the registerEventReceiveHandler() the 
    application must poll with GetNewSamples(func(), n). Otherwise the subscriber communication might be blocked. 
    If EventReceiveHandler is registered before the Subscribe(n) no additional actions are needed. 

    **Rationale:**
    
    If the EventReceiveHandler is registered after the Subscribe(n) and the maximum sample size is equal to the number of samples in the queue, 
    then the Subscriber would not receive any new events. It is therefore important to adhere to the specified sequence. 

.. des_dec:: Slow event receiver
    :id: DD_PIPC_SLOW
    :status: accepted
    :relates_to: SC_PIPC_LOAN
    
    **Question:**

    In event communication, it is theoretically possible for an event receiver to block other communication partners, e.g. if the loan is returned too late 
    (large data transmission) or not at all (error).
    The question therefore arises as to how it can be ensured that a slow event receiver cannot affect other communication partners of the provider.

    **Decision:**

    The user has to set appropriate limits on the amount of samples that a receiver can hold and a publisher can provide at a certain time.

    **Rationale:**
    
    If the following aspects receive meaningful limits:

    - the number of events that a receiver can hold at a certain time
    - the number of samples in a subscription (this limit has to be less than or equal to the limit of samples that a receiver can hold)
    - the number of samples that a publisher can provide

    Then it can be assumed that a slow event receiver cannot affect other communication partners of the provider.

.. des_dec:: Constructors which may fail
    :id: DD_PIPC_FAILING_CONSTRUCTOR
    :status: accepted
    :relates_to: SC_PIPC_SHMEM

    **Question:**

    In some places, a constructor is needed that may fail depending on the input parameters or other circumstances.
    How to handle such cases without using an exception, since a constructor cannot return a value and needs to
    construct an instance if not throwing?

    **Decision:**

    One or more constructors are used creating an instance of the class which can be valid or 
    invalid. The signature of the constructors is `ClassName(<args>) noexcept`.

    Additionally, a member variable `status_` with type `pipc::ReturnCode` is added, which is initially set to
    `pipc::ReturnCode::kNotInitialized`. The constructors can set an error in `status_` or set `pipc::ReturnCode::kOk`
    if no error occurred. The getter `getStatus()` is also provided.

    The default constructor (with no arguments) must exist for filling vector-like data structures, and may leave
    `status_` to `ReturnCode::kNotInitialized` if it cannot construct a valid instance.

    Here is an example for a hypothetical class `Class`:
    
    .. code-block:: cpp

        class Class
        {
        public:
            Class() {} // default constructor, leaves the instance not initialized
            explicit Class(int i) noexcept
            {
                // check i and other things
                if (someError)
                {
                    status_ = pipc::ReturnCode::kInvalidArgument;
                }
                else
                {
                    // continue initialization ...
                    status_ = pipc::ReturnCode::kOk;
                }
            }
            pipc::ReturnCode getStatus() const { return status_; }
        private:
            pipc::ReturnCode status_{kNotInitialized};
        };

        // user code:
        Class c{3};
        if (c.getStatus() == pipc::ReturnCode::kOk)
        {
            // use c normally
        }
        else
        {
            // error, do something with c.getStatus() only
        }

    **Rationale:**

    Constructor usually provide a way of constructing a valid object. Adding the member `status_` permits to leave the
    object is in an invalid state and all member functions should return the error `pipc::ReturnCode::kNotInitialized`.

    Another option would have been a default constructor and a member function `init(...)`. The main drawback would
    have been that the call to `init` cannot be enforced. With named constructors on the other hand, the call is
    mandatory.

    A third option would have been a named constructor returning a variant with either a `pipc::ReturnCode` or an
    object (or equivalent concepts like `ara::core::Result`). But since we need the default constructor (for filling
    vector-like data structures), we would anyway need a `status_` member for valid and invalid instances. That's
    why we opt for the named constructors returning an object directly.

    A fourth option would have been a named constructor together with the member `status_`. This works nicely as long
    as the class in movable or copyable. Unfortunately, we also need the use-case with non-movable and non-copyable
    classes. (Note: with C++17, since it has guaranteed copy-elision and we could have used named constructors and
    construct the object in the return-statement directly even with non-movable and non-copyable classes.)
