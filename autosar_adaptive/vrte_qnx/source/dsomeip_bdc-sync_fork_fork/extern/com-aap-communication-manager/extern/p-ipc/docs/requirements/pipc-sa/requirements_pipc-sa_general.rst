#############################################
General PIPC-SA (Standalone) SWS Requirements
#############################################

Error and Exception Handling
=============================

.. sw_req:: Public member functions indicate errors by return code
   :id: SWS_PIPC_SA_00001
   :status: accepted
   :satisfied_by: SC_PIPC_PIMP, SC_PIPC_PSX, SC_PIPC_SHMEM, PUB_ACCESS_CONTROL_LIST, PUB_MAPPED_PTR, PUB_SOCKET, DD_PIPC_RETURN_CODE
   :safety_level: ASIL-B
   :securityrelevant: false

   Public member functions of public interfaces indicate success or failure
   to the caller through return codes.

   Return codes can hold one of the following values:
   
   * kOk = 0
   * kGeneralError = 1
   * kInvalidInput = 3
   * kBusy = 4
   * kPermissionDenied = 5
   * kExists = 7
   * kNotAvailable = 8
   * kBadFileDescriptor = 10
   * kNoSuchProcess = 11
   * kNoSuchFileOrDirectory = 12
   * kTooManyOpenFiles = 13
   * kOutOfMemory = 20
   * kQueueEmpty = 21
   * kQueueFull = 22
   * kQueueStateCorrupt = 23
   * kQueuePayloadCorrupt = 24

   .. verify:: Public function signatures include return codes
      :id: VC_SWS_PIPC_SA_00001
      
      The signature of failable public functions are checked via type traits to
      return return codes.


.. sw_req:: Exceptionless member functions
   :id: SWS_PIPC_SA_00005
   :status: accepted
   :satisfied_by: SC_PIPC_PIMP, SC_PIPC_PSX, SC_PIPC_SHMEM, PUB_ACCESS_CONTROL_LIST, PUB_MAPPED_PTR, PUB_SOCKET, DD_PIPC_NOEXCEPT
   :safety_level: ASIL-B
   :securityrelevant: false

   Public member functions of public interfaces - except constructors, copy
   constructors and copy operators - shall not throw exceptions.

   .. verify:: Public member function signatures are marked as noexcept
      :id: VC_SWS_PIPC_SA_00005

      Public member function signatures are checked with the noexcept operator
      to be defined as noexcept.


.. sw_req:: Public member function return value shall always be valid
   :id: SWS_PIPC_SA_00006
   :status: verified
   :satisfied_by: SC_PIPC_PIMP, SC_PIPC_PSX, SC_PIPC_SHMEM, PUB_ACCESS_CONTROL_LIST, PUB_MAPPED_PTR, PUB_SOCKET, DD_PIPC_RETURN_CODE
   :safety_level: ASIL-B
   :securityrelevant: false

   Functions that cannot fail shall return `void` or a value. Functions that
   may fail due to invalid values, shall return a return code and use an
   out-parameter to return the value. The out-parameter shall always contain a
   valid value if no error (`kOk`) is returned.

   .. note:: A getter can return the value directly if it is always valid.

   .. verify:: Public member function return valid values only
      :id: VC_SWS_PIPC_SA_00006

      The return value of public member functions that return a value are
      checked for correctness.
      The out-parameter of public member functions that return a return code are
      checked for correctness in case of success (`kOk`).


.. sw_req:: Translation of POSIX error (errno) to return codes
   :id: SWS_PIPC_SA_00007
   :status: verified
   :satisfied_by: SC_PIPC_PIMP, SC_PIPC_PSX, SC_PIPC_SHMEM, PUB_ACCESS_CONTROL_LIST, PUB_MAPPED_PTR, PUB_SOCKET
   :safety_level: ASIL-B
   :securityrelevant: false

   Public member functions shall translate the following errors resulting from
   POSIX calls to return codes [:need:`SWS_PIPC_SA_00001`]. The following
   mapping from POSIX errors to return codes shall be used.

   * EACCES -> kPermissionDenied
   * EPERM -> kPermissionDenied
   * ECONNREFUSED -> kNotAvailable
   * EINVAL -> kInvalidInput
   * EEXIST -> kExists
   * ENOENT -> kNoSuchFileOrDirectory
   * EMFILE -> kTooManyOpenFiles
   * ENFILE -> kTooManyOpenFiles
   * ENOMEM -> kOutOfMemory
   * EBADF -> kBadFileDescriptor
   * ESRCH -> kNoSuchProcess

   .. verify:: Return codes permit to identify the reason of the error
      :id: VC_SWS_PIPC_SA_00007

      Public member functions are called with mocked POSIX calls, that return
      the possible POSIX errors. It is checked that the corresponding return
      code is returned by the public member function.


.. sw_req:: Unhandled POSIX errors
   :id: SWS_PIPC_SA_00008
   :status: verified
   :satisfied_by: SC_PIPC_PIMP, SC_PIPC_PSX, SC_PIPC_SHMEM, PUB_ACCESS_CONTROL_LIST, PUB_MAPPED_PTR, PUB_SOCKET
   :safety_level: ASIL-B
   :securityrelevant: false

   POSIX errors (errno) not covered by the mapping in :need:`SWS_PIPC_SA_00006`
   shall be translated to `kGeneralError`.

   .. verify:: Unhandled POSIX errors lead to kGeneralError
      :id: VC_SWS_PIPC_SA_00008

      Public member functions are called with mocked POSIX calls, that return
      an unhandled POSIX error. It is checked that the return code
      `kGeneralError` is returned by the public member function.


.. sw_req:: The invocation of a public member function shall always return
   :id: SWS_PIPC_SA_00009
   :status: verified
   :satisfied_by: SC_PIPC_PIMP, SC_PIPC_PSX, SC_PIPC_SHMEM, PUB_ACCESS_CONTROL_LIST, PUB_MAPPED_PTR, PUB_SOCKET
   :safety_level: ASIL-B
   :securityrelevant: false

   The invocation of a public member function shall always return. That is, it
   shall not crash, abort or terminate the application.

   .. verify:: No direct or indirect call to termination functions
      :id: VC_SWS_PIPC_SA_00009

      There shall be no direct or indirect call to std::terminate or
      std::abort; nor shall any `throw` be used (functions are exceptionless
      and marked `noexcept` by :need:`SWS_PIPC_SA_00005`, thus any thrown
      exception leads to a call to std::terminate).


Operating System resources
==========================

.. sw_req:: Supported POSIX Standard
   :id: SWS_PIPC_SA_00047
   :status: accepted
   :satisfied_by: SC_PIPC_SHMEM
   :safety_level: ASIL-B
   :securityrelevant: false

   PIPC-SA shall comply to POSIX 1003.1-2008.

   .. verify:: Used POSIX APIs comply to the specified version 
      :id: VC_SWS_PIPC_SA_00047
      
      PIPC-SA uses just those POSIX APIs which are specified in the specified standard.

.. sw_req:: Maximum length of the Identifier
   :id: SWS_PIPC_SA_00015
   :status: verified
   :satisfied_by: SC_PIPC_SHMEM
   :safety_level: ASIL-B
   :securityrelevant: false

   All identifiers used in the PIPC-SA context shall respect the POSIX's *NAME_MAX* limit. 
   The first character of the identifier shall be a slash ("/"), according to :need:`SWS_PIPC_SA_00047`.

   .. verify:: The Identifier is constructed according to the specification
      :id: VC_SWS_PIPC_SA_00015
      
      The Identifier is constructed with a leading slash and a maximum length of *NAME_MAX*. Illegal values according to this requirement are handled.


.. sw_req:: Resources of the Operating System shall be transparently allocated using the POSIX API
   :id: SWS_PIPC_SA_00045
   :status: implemented
   :satisfied_by: SC_PIPC_PIMP, SC_PIPC_PSX, SC_PIPC_SHMEM
   :safety_level: QM
   :securityrelevant: false

   The allocation of Resources handled by the Operating System shall depend on the POSIX API to ensure the portability between different POSIX Operating Systems like QNX.
   Operating System Resources shall be allocated as named Operating System resources (e.g. shared memory, semaphores, etc.).
   Anonymous Operating System Resources shall be allowed to be allocated as a member of named resources (e.g. anonymous semaphore as a member of a named shared memory).

   .. verify:: Transparent impact on Operating System
      :id: VC_SWS_PIPC_SA_00045
      
      Verify that the allocation of Operating System Resources transparently impacts the state of the Operating System and all allocated resources are named. 


.. sw_req:: Avoidance of logging and tracing mechanisms
   :id: SWS_PIPC_SA_00011
   :status: implemented
   :satisfied_by: SC_PIPC_PIMP, SC_PIPC_PSX, SC_PIPC_SHMEM, PUB_ACCESS_CONTROL_LIST, PUB_MAPPED_PTR, PUB_SOCKET
   :safety_level: QM
   :securityrelevant: false

   Public member functions shall not use logging or tracing of any kind.

   .. verify:: Unit-tests shall not print to console
      :id: VC_SWS_PIPC_SA_00011

      Standard output and error output shall be redirected before the
      unit-tests to a custom stream. After the unit-tests, it shall be verified
      that nothing has been streamed to the custom stream.


.. sw_req:: Restricted dynamic memory allocation
   :id: SWS_PIPC_SA_00012
   :status: verified
   :satisfied_by: SC_PIPC_PIMP, SC_PIPC_PSX, SC_PIPC_SHMEM, PUB_ACCESS_CONTROL_LIST, PUB_MAPPED_PTR, PUB_SOCKET
   :safety_level: ASIL-B
   :securityrelevant: false

   Dynamic memory shall only be allocated during the initialization sequence.
   The sequence covers the execution of constructors, initialization functions
   and setting permissions via Access Control List entries.

   .. verify:: Non constructor member functions do not allocate
      :id: VC_SWS_PIPC_SA_00012

      A :term:`Socket<Socket>` and a MappedPtr is initialized. Next, the member functions are
      called. By mocking the global new operator it can be verified that no
      allocation happened.


.. sw_req:: Handling of allocation failures
   :id: SWS_PIPC_SA_00013
   :status: accepted
   :satisfied_by: SC_PIPC_PIMP, SC_PIPC_PSX, SC_PIPC_SHMEM, PUB_ACCESS_CONTROL_LIST, PUB_MAPPED_PTR, PUB_SOCKET
   :safety_level: ASIL-B
   :securityrelevant: false

   Dynamic memory allocation failures shall be reported by the functions
   according to :need:`SWS_PIPC_SA_00001`.

   .. verify:: Allocation failures reported through return code
      :id: VC_SWS_PIPC_SA_00013

      The global new operator is mocked to throw a ``std::bad_alloc`` exception.
      Then, a :term:`Socket<Socket>`, a MappedPtr and an AccessControlList is initialized and
      the return codes are checked.


.. sw_req:: If a PIPC-SA object successfully leaves its scope, all allocated resources shall be properly freed.
   :id: SWS_PIPC_SA_00016
   :status: accepted
   :satisfied_by: SC_PIPC_PIMP
   :safety_level: ASIL-B
   :securityrelevant: false

   Whenever a PIPC-SA object (e.g. :term:`Socket<Socket>`) goes out of scope (i.e. the lifetime of the object ended), 
   all allocated resources owned by the object shall be freed. The OS shall be left in a clean and defined state.
   This shall not apply for exits which require a signal handler (e.g. std::abort).

   .. verify:: Calling the destructor frees all allocated resources
      :id: VC_SWS_PIPC_SA_00016
      
      A PIPC-SA object, e.g. :term:`Socket<Socket>` is successfully created and opened. Then it shall be destructed. 
      Afterwards no resources and file descriptor reside on the Operating System.
