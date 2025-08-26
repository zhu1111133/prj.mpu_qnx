xAAP Extensions to AUTOSAR AdaptivePlatformCore Specification
=============================================================

AUTOSAR Adaptive Data-Types
---------------------------

Array
^^^^^

.. sw_req:: Swapping two empty Array instances shall not throw exceptions
   :id: SWS_AUTOSAR_CORETYPES_EXT_223331
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_CONTAINERS, PUB_CORE_ARRAY_INTERFACE

   Calling the ``swap()`` method on two empty Array instances, the operation shall not throw any exceptions. This is in
   accordance with the behavior of ``std::array`` type from the C++ standard library.

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_223331
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_223331

      Verify that no exceptions are thrown when calling the ``swap`` method on two empty Array instances.

Byte
^^^^

CoreErrorDomain
^^^^^^^^^^^^^^^

ErrorCode
^^^^^^^^^

.. sw_req:: Support tracing out all data members of the ErrorCode class to the standard output stream
   :id: SWS_AUTOSAR_CORETYPES_EXT_222463
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_ERROR_HANDLING, PUB_CORE_ERRORCODE_INTERFACE

   It shall be possible for users of the ErrorCode type to log all data-members of the class i.e the ErrorCode value ``mValue``,
   the supplementary error context data ``mSupportData`` and the name of the associated ErrorDomain via ``mDomain`` to the
   standard output stream by overloading the stream operator.

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222463
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222463

      Verify that all related attributes of an ErrorCode instance can be logged to the standard output stream by passing it
      as an argument to a character/string output stream using the stream/indirection operator.

ErrorDomain
^^^^^^^^^^^

Exception
^^^^^^^^^

Future
^^^^^^

.. sw_req:: Support execution of asynchronous methods on Future<T> without heap memory allocations
   :id: SWS_AUTOSAR_CORETYPES_EXT_223312
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_CONCURRENCY, PUB_CORE_FUTURE_INTERFACE

   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                             |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | then (const Alloc& alloc, F &&func)                                                                                                                                  |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::core::Future< T, E >                                                                                                                                      |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``template <typename Alloc, typename F>``                                                                                                                            |
   |                      |                                                                                                                                                                      |
   |                      | ``auto then (const Alloc& alloc, F &&func) -> Future< <T> >;``                                                                                                       |
   +----------------------+-----------------------------------------------------------------------------------------------------------+----------------------------------------------------------+
   | **Parameters (in):** | alloc                                                                                                     | allocator                                                |
   |                      | func                                                                                                      | a callable to register                                   |
   +----------------------+-----------------------------------------------------------------------------------------------------------+----------------------------------------------------------+
   | **Return value:**    | Future< <see description below> >                                                                         | a new Future instance for the result of the continuation |
   +----------------------+-----------------------------------------------------------------------------------------------------------+----------------------------------------------------------+
   | **Header file:**     | #include "ara/core/future.h"                                                                                                                                         |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | This requirement extends the functionality as specified by :need:`SWS_CORE_00331`, the additional constraint being -                                                 |
   |                      |                                                                                                                                                                      |
   |                      | The callable will be stored in memory provided by the parameter ``alloc``. Type `Alloc`` must meet the C++ named Allocator requirements.                             |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: VC_AUTOSAR_CORETYPES_EXT_223312
      :id: VC_AUTOSAR_CORETYPES_EXT_223312

      - Check that the callable is stored into memory storage provided by the allocator function parameter
      - Check that the callable is executed post registration and after a value is injected
      - Validate that no heap memory allocation occurs when the callable is executed on the ``Future<T>`` instance


.. sw_req:: Support execution of asynchronous methods on Future<void> without heap memory allocations
   :id: SWS_AUTOSAR_CORETYPES_EXT_223322
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_CONCURRENCY, PUB_CORE_FUTURE_INTERFACE

   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                             |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | then (const Alloc& alloc, F &&func)                                                                                                                                  |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::core::Future< void, E >                                                                                                                                   |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``template <typename Alloc, typename F>``                                                                                                                            |
   |                      |                                                                                                                                                                      |
   |                      | ``auto then (const Alloc& alloc, F &&func) -> Future< <void> >;``                                                                                                    |
   +----------------------+-----------------------------------------------------------------------------------------------------------+----------------------------------------------------------+
   | **Parameters (in):** | alloc                                                                                                     | allocator                                                |
   |                      | func                                                                                                      | a callable to register                                   |
   +----------------------+-----------------------------------------------------------------------------------------------------------+----------------------------------------------------------+
   | **Return value:**    | Future< <see description below> >                                                                         | a new Future instance for the result of the continuation |
   +----------------------+-----------------------------------------------------------------------------------------------------------+----------------------------------------------------------+
   | **Header file:**     | #include "ara/core/future.h"                                                                                                                                         |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | This requirement extends the functionality as specified by :need:`SWS_CORE_06231`, the additional constraint being -                                                 |
   |                      |                                                                                                                                                                      |
   |                      | The callable will be stored in memory provided by the parameter ``alloc``. Type `Alloc`` must meet the C++ named Allocator requirements.                             |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: VC_AUTOSAR_CORETYPES_EXT_223322
      :id: VC_AUTOSAR_CORETYPES_EXT_223322

      - Check that the callable is stored into memory storage provided by the allocator function parameter
      - Check that the callable is executed post registration and after a value is injected
      - Validate that no heap memory allocation occurs when the callable is executed on the ``Future<void>`` instance


Promise
^^^^^^^

.. sw_req:: Support construction of a Promise<T> instance without heap memory allocation
   :id: SWS_AUTOSAR_CORETYPES_EXT_223332
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_CONCURRENCY, PUB_CORE_PROMISE_INTERFACE

   +----------------------+-------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                              |
   +----------------------+-------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | Promise (std::allocator_arg_t, const Alloc& alloc)                                                    |
   +----------------------+-------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::core::Promise< T, E >                                                                      |
   +----------------------+-------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``template <typename Alloc>``                                                                         |
   |                      |                                                                                                       |
   |                      | ``Promise (std::allocator_arg_t, const Alloc& alloc);``                                               |
   +----------------------+-------------------------------------------------------------------------------------------------------+
   | **Parameters (in):** | allocator_arg                                     | tag to disambiguate the constructor overloads     |
   |                      | alloc                                             | allocator                                         |
   +----------------------+-------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/core/promise.h"                                                                         |
   +----------------------+-------------------------------------------------------------------------------------------------------+
   | **Description:**     | Constructs the Promise<T> instance with an empty shared state.                                        |
   |                      | All required memory is allocated using ``alloc``.                                                     |
   |                      | Type ``Alloc`` must meet the C++ named Allocator requirements.                                        |
   +----------------------+-------------------------------------------------------------------------------------------------------+

   .. verify:: VC_AUTOSAR_CORETYPES_EXT_223332
      :id: VC_AUTOSAR_CORETYPES_EXT_223332

      - All required memory for the ``Promise<T>`` object and its shared state is allocated using the supplied ``alloc`` parameter
      - No heap memory allocation occurs when this constructor is invoked to create a new ``Promise<T>`` instance


.. sw_req:: Support construction of a Promise<void> instance without heap memory allocation
   :id: SWS_AUTOSAR_CORETYPES_EXT_223342
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_CONCURRENCY, PUB_CORE_PROMISE_INTERFACE

   +----------------------+-------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                              |
   +----------------------+-------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | Promise (std::allocator_arg_t, const Alloc& alloc)                                                    |
   +----------------------+-------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::core::Promise< void, E >                                                                   |
   +----------------------+-------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``template <typename Alloc>``                                                                         |
   |                      |                                                                                                       |
   |                      | ``Promise (std::allocator_arg_t, const Alloc& alloc);``                                               |
   +----------------------+-------------------------------------------------------------------------------------------------------+
   | **Parameters (in):** | allocator_arg                                     | tag to disambiguate the constructor overloads     |
   |                      | alloc                                             | allocator                                         |
   +----------------------+-------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/core/promise.h"                                                                         |
   +----------------------+-------------------------------------------------------------------------------------------------------+
   | **Description:**     | Constructs the Promise<void> instance with an empty shared state.                                     |
   |                      | All required memory is allocated using ``alloc``.                                                     |
   |                      | Type ``Alloc`` must meet the C++ named Allocator requirements.                                        |
   +----------------------+-------------------------------------------------------------------------------------------------------+

   .. verify:: VC_AUTOSAR_CORETYPES_EXT_223342
      :id: VC_AUTOSAR_CORETYPES_EXT_223342

      - All required memory for the ``Promise<void>`` object and its shared state is allocated using the supplied ``alloc`` parameter
      - No heap memory allocation occurs when this constructor is invoked to create a new ``Promise<void>`` instance


FutureErrorDomain
^^^^^^^^^^^^^^^^^

FutureException
^^^^^^^^^^^^^^^

Generic helper functions
^^^^^^^^^^^^^^^^^^^^^^^^

InstanceSpecifier
^^^^^^^^^^^^^^^^^

Map
^^^

The Map type defined as part of :need:`SWS_CORE_01400` is poorly specified. Furthermore, the :ref:`Known Limitations<ara_reqs_known_lims>`
chapter reiterates this point - the Map type lacks precise scope in its specification. In order to reconcile both these
limitations but still offer the type in a manner that is functionally equivalent to the ``std::map`` type, we define:

.. sw_req:: Provide a Map data-type within the ara::core namespace
   :id: SWS_AUTOSAR_CORETYPES_EXT_223352
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_CONTAINERS, PUB_CORE_MAP_INTERFACE

   An ``ara::core::Map`` type that aliases the respective ``std::map`` class shall be provided in the ``ara::core`` namespace.

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_223352
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_223352

      A test that verifies that a Map data-type implementation exists within the ``ara::core`` namespace. Due to the fundamental
      nature of the type-alias programming/language construct, it is guaranteed that this type behaves exactly like ``std::map``.


Optional
^^^^^^^^

.. sw_req:: Supported class-members of Optional type
   :id: SWS_AUTOSAR_CORETYPES_EXT_222466
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_RETURN_VALUE, PUB_CORE_OPTIONAL_INTERFACE

   :need:`SWS_CORE_01033` states the following -

      [...]All members of this class and supporting constructs (such as global relational operators) shall behave identical to those of header <optional>[...]

   without exactly defining the supported *members of this class*. The implemented **class-members** for the type shall be:

   - constructors for ``Optional`` that allow default-initialization & creation from:

      - ``nullopt`` type
      - other ``Optional`` instances (copy & move constructors)
      - any value type (converting constructors)
      - ``std::initializer_list`` of values

   - Copy and Move assignment overloads
   - A default destructor
   - Class observer functions (``operator->``, ``operator*``, ``operator()``) for lvalue and rvalue types
   - The ``has_value()`` API that returns whether ``Optional`` contains a value
   - The ``value_or()`` API that returns either the contained value or provided default-value
   - The ``swap()`` function that exchanges the contents of the current instance with the passed ``Optional`` value

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222466
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222466

      Verify with tests that:
      
      - The described class-member functions of the ``ara::core::Optional`` class are implemented
      - Their behavior is functionally equivalent to the respective counterpart functions of the ``std::optional`` type


.. sw_req:: Non-class supporting-constructs of Optional type
   :id: SWS_AUTOSAR_CORETYPES_EXT_222470
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_RETURN_VALUE, PUB_CORE_OPTIONAL_INTERFACE

   :need:`SWS_CORE_01033` states the following -

      [...]All members of this class and supporting constructs (such as global relational operators) shall behave identical to those of header <optional>[...]

   without exactly defining the term *supporting constructs*. The implemented **non-class supporting constructs** shall be:

   - ``nullopt`` type
   - The global relational operator (``==``, ``!=``, ``>``, ``<``, ``>=``, ``<=``) overloads used to compare ``Optional``
     objects to:

      - other ``Optional`` objects
      - the value type used to create the ``Optional``
      - ``nullopt`` type

   - The ``make_optional()`` API
   - The ``std::hash`` template specialization for ``Optional``

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222470
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222470

      Verify with tests that:
      
      - The described Non-class supporting constructs in the ``ara::core`` namespace are implemented for the ``Optional`` type
      - Their behavior is functionally equivalent to the respective counterpart APIs from the ``std::_`` namespace


Result
^^^^^^

.. sw_req:: A default constructed Result instance of type T that is not void will be value-initialized
   :id: SWS_AUTOSAR_CORETYPES_EXT_222468
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_RETURN_VALUE, PUB_CORE_RESULT_INTERFACE

   A default constructor is provided for the Result class specialized for any type ``T`` that is not void, which will
   value-initialize the instance to contain an expected value - provided that the type ``T`` is default-constructible.

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222468
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222468

      Verify that a default constructed Result instance of type ``T`` that is not void is value-initialized if the type
      can be default constructed i.e the ``HasValue()`` API returns true.

Span
^^^^

String
^^^^^^

.. sw_req:: Supported class-members of String type
   :id: SWS_AUTOSAR_CORETYPES_EXT_222467
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_CONTAINERS, PUB_CORE_STRING_INTERFACE

   :need:`SWS_CORE_03000` states the following -

      [...]All members of this class and supporting constructs (such as global relational operators) shall behave identical to those of std::basic_string in header <string>[...]

   without exactly defining the supported *members of this class*. The implemented **class-members** for the type shall be:

   - Constructors for ``String`` that allow default-initialization & creation from:

      - other ``String`` instances (copy and move constructors)
      - ``std::basic_string`` type
      - value types like a single character, a character array and const character pointer
      - value types together with a custom ``Allocator`` instance
      - objects of type ``Iterator``
      - ``std::initializer_list`` of values

   - A default destructor
   - Copy and Move assignment operator overloads for lvalue and rvalue types
   - A ``compare`` function for all the above supported types and ``swap`` method
   - Insertion functions (``operator+``, ``operator+=``, ``append``, ``assign`` and ``insert``)
   - Extraction functions (``erase``, ``replace`` and ``copy``)
   - Accessor functions (``operator[]``, ``at``, ``find``, ``rfind``, ``substr``, ``front``, ``back``)
   - Size functions (``empty``, ``size``, ``length``, ``max_size``, ``capacity``, ``shrink_to_fit``, ``clear``, ``reserve`` and ``resize``)
   - Iterator based functions (``begin``, ``end``, ``cbegin``, ``cend``, ``crbegin`` and ``crend``)

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222467
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222467

      Verify with tests that:

      - The described class-member functions of the ``ara::core::String`` class are implemented
      - Their behavior is functionally equivalent to the respective counterpart functions of the ``std::string`` type


.. sw_req:: Non-throwing behavior of string default constructor
   :id: SWS_AUTOSAR_CORETYPES_EXT_222471
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_CONTAINERS, PUB_CORE_STRING_INTERFACE

   The default constructor of ``String`` shall be defined ``noexcept`` since the default constructor of ``std::basic_string``
   is also implemented in the same manner, even if it is not explicitly specified in the ISO C++ standard.

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222471
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222471

      Verify with a type-trait check that the String default-constructor is non-throwing i.e declared ``noexcept``.

     
.. sw_req:: Non-class supporting-constructs of String type
   :id: SWS_AUTOSAR_CORETYPES_EXT_222472
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_CONTAINERS, PUB_CORE_STRING_INTERFACE

   :need:`SWS_CORE_03000` states the following -

      [...]All members of this class and supporting constructs (such as global relational operators) shall behave identical to those of std::basic_string in header <string>[...]

   without exactly defining the term *supporting constructs*. The implemented **non-class supporting constructs** shall be:

   - The ``swap`` API accepting 2 ``String`` arguments
   - The extraction/"put-to" ``operator>>`` and insertion/"get-from" ``operator<<`` overloads
   - Compound Assignment operator (``+``, ``+=``) overloads that concatenate a ``String`` with:

      - Other ``String`` instances
      - Objects of type ``std::basic_string``
      - Single character values
      - Arrays of character values (with & without specified size and position arguments)

   - Global relational operator (``==``, ``!=``, ``>``, ``<``, ``>=``, ``<=``) overloads to compare ``String`` objects
     against the above mentioned types
   - The numeric conversion functions ``stoi``, ``stol``, ``stoll``, ``stoul``, ``stoull``, ``stof``, ``stod`` and ``stold``
   - The ``getline`` function
   - The ``std::hash`` template specialization for ``String``

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222472
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222472

      Verify with tests that:
      
      - The described Non-class supporting constructs in the ``ara::core`` namespace are implemented for the ``String`` type
      - Their behavior is functionally equivalent to the respective counterpart APIs from the ``std::_`` namespace


StringView
^^^^^^^^^^

.. sw_req:: Supported class-members of StringView type
   :id: SWS_AUTOSAR_CORETYPES_EXT_222469
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_STATICVIEW, PUB_CORE_STRINGVIEW_INTERFACE

   :need:`SWS_CORE_02001` states the following -

      [...]All members of this class and supporting constructs (such as global relational operators) shall behave identical to those of header <string_view>[...]

   without exactly defining the supported *members of this class*. The implemented **class-members** for the type shall be:

   - Constructors for ``StringView`` that allow default-initialization & creation from:

      - other ``StringView`` instances (copy constructor)
      - ``nullptr``
      - Objects of type ``std::basic_string``
      - A value type pointer and a size
      - A value type pointer
      - A pair of iterators

   - Copy assignment from other ``StringView`` instances
   - Permutations of the ``compare`` function to compare two StringViews or the subranges of two StringViews
   - Accessor functions (``operator[]``, ``at``, ``find``, ``rfind``, ``find_first_of``, ``find_last_of``, 
     ``find_first_not_of``, ``find_last_not_of``, ``front``, ``back`` and ``data``)
   - Copying functions (``copy``, ``substr``)
   - Functions to modify the viewed range (``remove_prefix``, ``remove_suffix``, ``swap``)
   - Size functions (``empty``, ``size``, ``length``, ``max_size``)
   - Iterator based functions (``begin``, ``end``, ``cbegin``, ``cend``, ``crbegin`` and ``crend``)

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222469
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222469

      Verify with tests that:

      - The described class-member functions of the ``ara::core::StringView`` class are implemented
      - Their behavior is functionally equivalent to the respective counterpart functions of the ``std::basic_string_view`` type


.. sw_req:: Non-class supporting-constructs of StringView type
   :id: SWS_AUTOSAR_CORETYPES_EXT_222473
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_STATICVIEW, PUB_CORE_STRINGVIEW_INTERFACE

   :need:`SWS_CORE_02001` states the following -

      [...]All members of this class and supporting constructs (such as global relational operators) shall behave identical to those of header <string_view>[...]

   without exactly defining the term *supporting constructs*. The implemented **non-class supporting constructs** shall be:

   - The  insertion/"get-from" ``operator<<`` overload
   - Global relational operator (``==``, ``!=``, ``>``, ``<``, ``>=``, ``<=``) overloads to compare two ``StringView`` objects

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222473
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222473

      Verify with tests that:
      
      - The described Non-class supporting constructs in the ``ara::core`` namespace are implemented for the ``StringView`` type
      - Their behavior is functionally equivalent to the respective counterpart APIs from the ``std::_`` namespace

Variant
^^^^^^^

The class template *ara::core::Variant*, which provides a type-safe union representation, is described in :ref:`SWS_AdaptivePlatformCore`. Whenever there is a mention of the standard C++17 Item *std::variant*, the implied source material is `DOC_ISO148822017_3a_N4659`_.

The class template ``std::variant`` and correspondingly ``ara::core::Variant`` at a given time either holds a value of one of its alternative types, or in the case of an error, no value.

.. sw_req:: Variant Class Template
   :id: SWS_CM_01050
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False

   AdaptivePlatformCore shall at least provide a *Variant* class template which provides a type-safe union representation.

   .. code-block::

      template< class... Types >
      class Variant {
      
        // Default constructor
        Variant() noexcept;
        // Move constructor
        Variant( Variant&& ) noexcept;
        // Copy constructor
        Variant( const Variant& );
      
        // Converting constructor
        template< class T >
        Variant ( T&& ) noexcept;
        // Explicit converting constructors
        template< class T, class... Args >
        explicit Variant ( std::in_place_type_t<T> , Arg&&... );
        template< class T, class U, class... Args >
        explicit Variant ( std::in_place_type_t<T> , std::initializer_list<U> ,
                           Arg&&... );
        template< std::size_t I, class... Args >
        explicit Variant ( std::in_place_index_t<I> , Arg&&... );
        template< std::size_t I, class U, class... Args >
        explicit Variant ( std::in_place_index_t<I> , std::initializer_list<U> ,
                           Arg&&... );

        // Destructor
         Variant() noexcept;

        // Move assignment operator
        Variant& operator=( Variant&& ) noexcept;
        // Default copy assignment operator
        Variant& operator=( const Variant& );
        // Converting assignment operator
        template < class T >
        Variant& operator=( T&& ) noexcept;

        // Returns the zero-based index of the alternative
        std::size_t index();
        // Checks if the Variant is an invalid state
        bool valueless_by_exception() const noexcept;

        // Modifiers
        template < class T, class... Args >
        void emplace( Args&&... );
        template < class T, class U, class... Args >
        void emplace( std::initializer_list<U> , Args&&... );
        template < std::size_t I, class... Args >
        void emplace( Args&&... );
        template <std::size_t I, class U, class... Args>
        void emplace( initializer_list<U> , Args&&... );

        // Swap
        void swap( Variant& ) noexcept;

      };

   (``RS_AP_00114``, ``RS_AP_00127``, ``RS_AP_00132``, ``RS_AP_00134``)

   .. verify:: Check existence of Variant class template
      :id: VC_SWS_CM_01050

      Verify the existence of the Variant class template via instantiation of the type instance. Supporting constructs are
      implicitly verified via tests for the successive requirements.


.. sw_req:: Variant default constructor
   :id: SWS_CM_01051
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False

   The *Variant* constructor

   .. code-block::

      Variant();

   behaves as the *std::variant* constructor   

   .. code-block::

      variant();

   (``RS_AP_00114``)

   .. verify:: Check existence of Variant class default constructor
      :id: VC_SWS_CM_01051

      Verify the creation of a default Variant type instance via usage/invocation of the default constructor.


.. sw_req:: Variant move constructor
   :id: SWS_CM_01052
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False

   The *Variant* move constructor

   .. code-block::

      Variant( Variant&&) noexcept;

   behaves as the *std::variant* move constructor

   .. code-block::

      constexpr variant( variant&& other ) noexcept;

   (``RS_AP_00114``, ``RS_AP_00132``)

   .. verify:: Check existence of Variant class move constructor
      :id: VC_SWS_CM_01052

      Verify the creation of a Variant type instance from another instance via usage/invocation of the move constructor.


.. sw_req:: Variant copy constructor
   :id: SWS_CM_01053
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False

   The *Variant* copy constructor

   .. code-block::

      Variant( const Variant& );

   behaves as the *std::variant* copy constructor   

   .. code-block::

      constexpr variant( const variant& other );

   (``RS_AP_00114``)

   .. verify:: Check existence of Variant class copy constructor
      :id: VC_SWS_CM_01053

      Verify the creation of a Variant type instance from another instance via usage/invocation of the copy constructor.


.. sw_req:: Variant converting constructor
   :id: SWS_CM_01054
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False

   The *Variant* converting constructor   

   .. code-block::

      template< class T >
      Variant ( T&& ) noexcept;

   behaves as the *std::variant* converting constructor   

   .. code-block::

      template< class T >
      constexpr variant( TT& t ) noexcept;

   (``RS_AP_00114``, ``RS_AP_00132``)

   .. verify:: Check existence of Variant class converting constructor
      :id: VC_SWS_CM_01054

      Verify the creation of a Variant instance from any type ``T`` using its value via usage/invocation of the default
      converting constructor.


.. sw_req:: Variant explicit converting constructor with specified alternative
   :id: SWS_CM_01055
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False

   The *Variant* explicit converting constructor with specified alternative   

   .. code-block::

      template< class T, class... Args >
      explicit Variant ( std::in_place_type_t<T> , Arg&&... );

   behaves as the *std::variant* explicit converting constructor with specified alternative   

   .. code-block::

      template< class T, class... Args >
      constexpr explicit variant ( std::in_place_type_t<T> , Arg&&... args );

   (``RS_AP_00114``, ``RS_AP_00132``)

   .. verify:: Check existence of Variant class converting constructor with alternative type argument
      :id: VC_SWS_CM_01055

      Verify the creation of a Variant instance from any type ``T`` using its value via usage/invocation of the converting
      constructor, using the ``in_place_type`` alternative-type tag as argument.


.. sw_req:: Variant explicit converting constructor with specified alternative and initializer list
   :id: SWS_CM_01056
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False

   The *Variant* explicit converting constructor with specified alternative type and initializer list   

   .. code-block::

      template< class T, class U, class... Args >
      explicit Variant ( std::in_place_type_t<T> , std::initializer_list<U> , Arg&&... );

   behaves as the *std::variant* explicit converting constructor with specified alternative and initializer list   

   .. code-block::

      template< class T, class U, class... Args >
      constexpr explicit variant ( std::in_place_type_t<T> , std::initializer_list<U> il, Arg&&... args );

   (``RS_AP_00114``)

   .. verify:: Check existence of Variant class converting constructor with alternative type + initializer list arguments
      :id: VC_SWS_CM_01056

      Verify the creation of a Variant instance from any type ``T`` using its value via usage/invocation of the converting
      constructor, using the ``in_place_type`` alternative-type tag and supplying an ``initializer_list`` as arguments.


.. sw_req:: Variant explicit converting constructor with alternative specified by index
   :id: SWS_CM_01057
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False

   The *Variant* explicit converting constructor with alternative specified by index   

   .. code-block::

      template< std::size_t I, class... Args >
      explicit Variant ( std::in_place_index_t<I> , Arg&&... );

   behaves as the *std::variant* with alternative specified by index   

   .. code-block::

      template< std::size_t I, class... Args >
      constexpr explicit variant ( std::in_place_index_t<I> , Arg&&... args );

   (``RS_AP_00114``)

   .. verify:: Check existence of Variant class converting constructor with alternative index argument
      :id: VC_SWS_CM_01057

      Verify the creation of a Variant instance from any type ``T`` using its value via usage/invocation of the converting
      constructor, using the ``in_place_index`` alternative-index tag as argument.


.. sw_req:: Variant explicit converting constructor with alternative specified by index and initializer list
   :id: SWS_CM_01058
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False

   The *Variant* explicit converting constructor with alternative specified by index and initializer list   

   .. code-block::

      template< std::size_t I, class U, class... Args >
      explicit Variant ( std::in_place_index_t<I> , std::initializer_list<U> , Arg&&... );

   behaves as the *std::variant* with alternative specified by index and initializer list   

   .. code-block::

      template< std::size_t I, class U, class... Args >
      constexpr explicit variant ( std::in_place_index_t<I> , std::initializer_list<U> il, Arg&&... args );

   (``RS_AP_00114``)

   .. verify:: Check existence of Variant class converting constructor with alternative index + initializer list arguments
      :id: VC_SWS_CM_01058

      Verify the creation of a Variant instance from any type ``T`` using its value via usage/invocation of the converting
      constructor, using the ``in_place_index`` alternative-index tag and supplying an ``initializer_list`` as arguments.


.. sw_req:: Variant destructor
   :id: SWS_CM_01059
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False

   The *Variant* destructor   

   .. code-block:: 

      ~Variant() noexcept;

   behaves as the *std::variant* destructor with noexcept specifier

   .. code-block::

      ~variant() noexcept;

   (``RS_AP_00114``, ``RS_AP_00134``)

   .. verify:: Check existence of Variant class destructor
      :id: VC_SWS_CM_01059

      Verify the usage/invocation of the Variant class destructor when a Variant instance is destroyed.


.. sw_req:: Variant move assignment operator
   :id: SWS_CM_01060
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False

   The *Variant* move assignment operator   

   .. code-block:: 

      Variant& operator=( Variant&& ) noexcept;

   behaves as the *std::variant* move assignment operator   

   .. code-block:: 

      constexpr variant( variant&& rhs ) noexcept

   (``RS_AP_00114``, ``RS_AP_00132``)

   .. verify:: Check existence of Variant class move assignment operator
      :id: VC_SWS_CM_01060

      Verify the creation of a Variant type instance from another rvalue instance via usage/invocation of the move
      assignment operator.


.. sw_req:: Variant default copy assignment operator
   :id: SWS_CM_01061
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False

   The *Variant* default copy assignment operator   

   .. code-block:: 

      Variant& operator=(const Variant&);

   behaves as the *std::variant* default copy assignment operator   

   .. code-block:: 

      variant& operator=( const variant& rhs );

   (``RS_AP_00114``)

   .. verify:: Check existence of Variant class copy assignment operator
      :id: VC_SWS_CM_01061

      Verify the creation of a Variant type instance from another lvalue instance via usage/invocation of the copy
      assignment operator.


.. sw_req:: Variant converting assignment operator
   :id: SWS_CM_01062
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False

   The *Variant* converting assignment operator   

   .. code-block:: 

      template < class T >
      Variant& operator=( T&& ) noexcept;

   behaves as the *std::variant* converting assignment operator

   .. code-block:: 

      template < class T >
      variant& operator=( T&& t ) noexcept;

   (``RS_AP_00114``, ``RS_AP_00132``)

   .. verify:: Check existence of Variant class converting assignment operator
      :id: VC_SWS_CM_01062

      Verify the creation of a Variant type instance from the value of any type ``T`` via usage/invocation of the
      converting assignment operator.


.. sw_req:: Variant function to return the zero-based index of the alternative
   :id: SWS_CM_01063
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_RETURN_VALUE, PUB_CORE_VARIANT_INTERFACE

   The *Variant* function ``index()`` returns the zero-based index of the alternative   

   .. code-block:: 

      std::size_t index();

   behaves as the *std::variant* function to return the zero-based index of the alternative   

   .. code-block:: 

      constexpr std::size_t index();

   (``RS_AP_00114``)

   .. verify:: Validate the behavior of Variant class index() API
      :id: VC_SWS_CM_01063

      Verify that the ``index()`` API called on a Variant type instance returns the correct index of the current "active"
      type alternative, with the starting index beginning from zero.


.. sw_req:: Variant function to check if the Variant is in invalid state
   :id: SWS_CM_01064
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_RETURN_VALUE, PUB_CORE_VARIANT_INTERFACE

   The *Variant* function ``valueless_by_exception()`` checks if the Variant is in invalid state

   .. code-block::

      bool valueless_by_exception() const noexcept;

   behaves as the *std::variant* function to return false if the variant holds a value, else true

   .. code-block::

      constexpr bool valueless_by_exception() const noexcept;

   (``RS_AP_00114``, ``RS_AP_00132``)

   .. verify:: Validate the behavior of Variant class valueless_by_exception() API
      :id: VC_SWS_CM_01064

      Verify that the ``valueless_by_exception()`` API called on a Variant type instance returns ``true`` if it does not
      hold a value, else ``false`` to indicate that a valid value is stored in the instance.


.. sw_req:: Variant function to swap two Variants
   :id: SWS_CM_01065
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False

   The *Variant* function ``swap()`` swaps two Variants   

   .. code-block:: 

      void swap( Variant& ) noexcept;

   behaves as the *std::variant* function to swap two Variants   

   .. code-block::

      void swap( variant& rhs ) noexcept;

   (``RS_AP_00114``, ``RS_AP_00132``)

   .. verify:: Validate the behavior of Variant class swap() API invoked on a Variant instance
      :id: VC_SWS_CM_01065

      Verify that the ``swap()`` API called on an existing Variant type instance by passing another instance exchanges
      the values contained within each Variant object.


.. sw_req:: Variant function to create a new value in-place, in an existing Variant object
   :id: SWS_CM_01066
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False

   .. note:: Contradicts with :need:`SWS_CORE_01601`, which specifies the return value to be a reference to the new contained value.

   The *Variant* creates a new value in-place, in an existing Variant object

   .. code-block::

      template < class T, class... Args >
      void emplace( Args&&... );

   behaves as the *std::variant* emplace function to create a new value in-place, in an existing Variant object

   .. code-block::

      template < class T, class... Args >
      void emplace( Args&&... args );

   (``RS_AP_00114``)

   .. verify:: Validate the behavior of Variant class emplace() API on an existing instance
      :id: VC_SWS_CM_01066

      Verify that the ``emplace()`` API called on an existing Variant type instance by passing a valid value creates
      this passed/new value within the instance.


.. sw_req:: Variant function to create a new value in-place, in an existing Variant object using an initializer list
   :id: SWS_CM_01067
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False

   .. note:: Contradicts with :need:`SWS_CORE_01601`, which specifies the return value to be a reference to the new contained value.

   The *Variant* creates a new value in-place, in an existing Variant object using initializer list   

   .. code-block::

      template < class T, class U, class... Args >
      void emplace( std::initializer_list<U> , Args&&... );

   behaves as the *std::variant* emplace function to create a new value in-place, in an existing Variant object using an initializer list
   
   .. code-block::

      template < class T, class U, class... Args >
      void emplace( std::initializer_list<U> il , Args&&... args );

   (``RS_AP_00114``)

   .. verify:: Validate the behavior of Variant class emplace() API when passing an initializer_list of arguments
      :id: VC_SWS_CM_01067

      Verify that the ``emplace()`` API called on an existing Variant type instance by passing an ``initializer_list`` of
      a valid argument value creates this passed/new value within the instance.


.. sw_req:: Variant function to create a new value in-place, in an existing Variant object by destoying and initializing the contained value
   :id: SWS_CM_01068
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False

   .. note:: Contradicts with :need:`SWS_CORE_01601`, which specifies the return value to be a reference to the new contained value.

   The *Variant* creates a new value in-place, in an existing Variant object by destroying and initializing the contained value

   .. code-block::

      template < std::size_t I, class... Args >
      void emplace( Args&&... );

   behaves as the *std::variant* emplace function to create a new value in-place, in an existing Variant object by destroying and initializing the contained value

   .. code-block::

      template < std::size_t I, class... Args >
      void emplace( Args&&... args );

   The behavior is undefined if I is not less than sizeof...(Types)

   (``RS_AP_00114``)

   .. verify:: Validate the behavior of Variant class emplace() API with an in-place index value as template argument
      :id: VC_SWS_CM_01068

      Verify that the templated ``emplace()`` API called on an existing Variant type instance by passing an in-place index
      value as template argument destroys the value at that index and constructs the passed/new value within the instance.


.. sw_req:: Variant function to create a new value in-place, in an existing Variant object by destroying and initializing the contained value using an initializer list
   :id: SWS_CM_01069
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False

   .. note:: Contradicts with :need:`SWS_CORE_01601`, which specifies the return value to be a reference to the new contained value.

   The *Variant* creates a new value in-place, in an existing Variant object by destroying and initializing the contained value using an initializer list

   .. code-block::

      template <std::size_t I, class U, class... Args>
      void emplace( initializer_list<U> , Args&&... );

   behaves as the *std::variant* emplace function to create a new value in-place, in an existing Variant object by destroying and initializing the contained value using an initializer list

   .. code-block::

      template <std::size_t I, class U, class... Args>
      void emplace( initializer_list<U> il , Args&&... args );

   The behavior is undefined if I is not less than sizeof...(Types)

   (``RS_AP_00114``)

   .. verify:: Validate the behavior of Variant class emplace() API with an in-place index value as template argument and initializer_list
      :id: VC_SWS_CM_01069

      Verify that the templated ``emplace()`` API called on an existing Variant type instance by passing an in-place index value
      as template argument and an ``initializer_list`` destroys the value at that index and constructs the passed/new value.


.. sw_req:: Construction, Assignment and Destruction of the Variant type
   :id: SWS_AUTOSAR_CORETYPES_EXT_222474
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_RETURN_VALUE, PUB_CORE_VARIANT_INTERFACE

   :need:`SWS_CORE_01601` states the following -

      [...]All members and supporting constructs (such as global relational operators) of this class shall behave identical to those of header ``<variant>`` [...]

   without exactly defining the supported *members of this class*. The implemented *class-members* for the type that
   allow users to **construct a new instance, assign a value to (or) destroy a current instance** shall be:

   - Constructors for ``Variant`` that perform:

      - Default-initialization and returns ``INVALID_VARIANT_INDEX`` as the index
      - in-place construction of a contained type ``T`` at a specific index

         - with an initializer list (may throw based on ``T``)
         - without an initializer list

      - in-place construction of a contained type ``T``

         - with an initializer list (may throw based on ``T``)
         - without an initializer list

      - Copy and Move construction from another ``Variant`` instance
      - Converting Constructor for any contained type ``T`` (may throw, if T is not ``no-throw-constructible``)

   - Copy and Move assignment operators from another ``Variant`` instance
   - A Converting assignment operator for any contained type ``T``
   - A Destructor, which cleans up the resources of the ``Variant`` instance regardless of the manner of construction/
     initialization & explicitly calls the destructor of the underlying active member (when ``T`` is non-POD)

   Unless explicitly stated, all functions described above shall be non-exception-throwing by default (``noexcept``)

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222474
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222474

      Verify with tests that:

      - The defined Constructors, Destructor and Assignment Operators of the ``ara::core::Variant`` type are implemented
        and available
      - Their behavior is compliant with the functional expectations outlined in this requirement


.. sw_req:: Observer and Modifier Functions of the Variant class
   :id: SWS_AUTOSAR_CORETYPES_EXT_222475
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_RETURN_VALUE, PUB_CORE_VARIANT_INTERFACE

   :need:`SWS_CORE_01601` states the following -

      [...]All members and supporting constructs (such as global relational operators) of this class shall behave identical to those of header ``<variant>`` [...]

   without exactly defining the supported *members of this class*. The implemented *class-members* for the type that
   allow users to **either query (Observers) or modify (Modifiers) its current state** shall be:

   - Emplace functions that allow the construction of any contained type ``T``:

      - without an initializer list, at ``T`` or at a specific index
      - with an initializer list, at ``T`` or at a specific index (may throw based on ``T``)

   - APIs that return either:
   
      - A pointer (or) constant pointer to the value of a contained type ``T``
      - A pointer (or) constant pointer to the value of a contained type ``T``, at a specific index
      - ``nullptr``, if the type ``T`` is not present in the ``Variant`` instance

   - Functions that accept a default value of any type ``T`` and return either:
   
      - a pointer (or) constant pointer to the value of ``T`` inside the ``Variant``, if present
      - the passed default value, if ``T`` is not present

   - An API to swap the contents of the ``Variant`` instance with another

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222475
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222475

      Verify with tests that:

      - The defined Observer and Modifier functions of the ``ara::core::Variant`` type are implemented and available
      - Their behavior is compliant with the functional expectations outlined in this requirement


.. sw_req:: Non-class supporting-constructs of the Variant type
   :id: SWS_AUTOSAR_CORETYPES_EXT_222476
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_RETURN_VALUE, PUB_CORE_VARIANT_INTERFACE

   :need:`SWS_CORE_01601` states the following -

      [...]All members and supporting constructs (such as global relational operators) of this class shall behave identical to those of header ``<variant>`` [...]

   without exactly defining the term *supporting constructs*. The implemented **non-class supporting constructs** shall be:

   - An API that checks if the ``Variant`` currently holds a given type ``T``
   - Functions that accept a ``Variant`` instance as argument and return either:

      - A constant pointer to the contained type ``T``
      - A pointer to the contained type ``T``
      - ``nullptr``, if the type ``T`` is not present

   All functions described above shall be non-exception-throwing by default (``noexcept``)

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222476
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222476

      Verify with tests that:
      
      - The described non-class supporting constructs in the ``ara::core`` namespace are implemented for the ``Variant`` type
      - Their behavior is compliant with the functional expectations outlined in this requirement


Vector
^^^^^^

The Vector type defined as part of :need:`SWS_CORE_01301` is poorly specified. Furthermore, the :ref:`Known Limitations<ara_reqs_known_lims>`
chapter reiterates this point - the Vector type lacks precise scope in its specification. In order to reconcile both these
limitations but still offer the type in a manner that is functionally equivalent to the ``std::vector`` type, we define:

.. sw_req:: Provide a Vector data-type within the ara::core namespace
   :id: SWS_AUTOSAR_CORETYPES_EXT_223362
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_CONTAINERS, PUB_CORE_VECTOR_INTERFACE

   An ``ara::core::Vector`` type that aliases the respective ``std::vector`` class shall be provided in the ``ara::core`` namespace.

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_223362
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_223362

      A test that verifies that a Vector type implementation exists within the ``ara::core`` namespace. Due to the fundamental
      nature of the type-alias programming/language construct, it is guaranteed that this type behaves exactly like ``std::vector``.


xAAP-specific Data-Types
------------------------

Mutex
^^^^^

.. sw_req:: Offer a Mutex type within the ara::core namespace that prevents priority inversion issues
   :id: SWS_AUTOSAR_CORETYPES_EXT_222923
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_CONCURRENCY, PUB_CORE_EXTENSION_MUTEX_INTERFACE

   A mutual-exclusion synchronization primitive (Mutex) shall be provided within the ``ara::core`` namespace, which offers
   the same APIs as ``std::mutex``. Additionally, the following behavior is implemented -

      * the protocol attribute is set to ``PTHREAD_PRIO_INHERIT``
      * the type attribute is set to ``PTHREAD_MUTEX_ERRORCHECK``
      * in the event of an error, ``ara::core::Abort`` is called instead of throwing an exception.
   
   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222923
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222923

      Verify with a Binary test the following aspects of the Mutex type:

      - Check that no priority inversion occurs when using the Mutex type.
      - Non-recoverable error states lead to the invocation of ``ara::core::Abort()`` API instead of exceptions.


Initialization and Deinitialization Framework
---------------------------------------------

The (De)Initialize API are all functions of the AUTOSAR Core Types specification that manage the initialization or deinitialization of the Adaptive Runtime Environment.

.. sw_req:: Consistent (De)Initialization across multiple execution contexts
   :id: SWS_AUTOSAR_CORETYPES_EXT_222462
   :dng_id: 222462
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_INIT_FRAMEWORK, PUB_CORE_INITDEINIT_INTERFACE

   When the (De)Initialize API is called concurrently from multiple execution contexts of a process, all calls shall either be successful or fail (not both).

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222462
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222462

      * Verify that both sequential and concurrent Initialize() and Deinitialize() calls from multiple execution contexts consistently result in either success or failure, without mixed outcomes.
      * Test how the system handles exceptions or errors that occur during concurrent (De)Initialization calls and ensure it maintains consistency.
      * Ensure proper handling of exceptions or errors during (De)Initialization calls and maintain consistent behavior.


.. sw_req:: Repeated initialization with the same shared objects
   :id: SWS_AUTOSAR_CORETYPES_EXT_222384
   :dng_id: 222384
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_INIT_FRAMEWORK, PUB_CORE_INITDEINIT_INTERFACE

   The Initialize() API must consistently produce an identical result when called repeatedly, provided that the same shared objects are loaded and the Deinitialize() API has not been invoked.

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222384
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222384

      * Call Initialize() multiple times with the same shared objects and verify that the output remains unchanged in all instances.
      * Call Initialize() with different shared objects and verify that the output is different when compared to the previous test case.
      * Call Deinitialize() after calling Initialize() and then call Initialize() again with the same shared objects. Verify that the output remains consistent and unchanged.
      * Call Deinitialize() and then call Initialize() with different shared objects. Verify that the output is different when compared to the previous test case.
      * Verify the behavior when calling Initialize() and Deinitialize() in various sequences with different shared objects to ensure proper handling and adherence to the requirement.


.. sw_req:: Reset on successful deinitialization
   :id: SWS_AUTOSAR_CORETYPES_EXT_222589
   :dng_id: 222589
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_INIT_FRAMEWORK, PUB_CORE_INITDEINIT_INTERFACE

   The Deinitialize() API must reset all internal states of :need:`SC_ARA_CORE_INIT_FRAMEWORK` upon successful execution, enabling subsequent calls to Initialize().

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222589
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222589

      * Verify that after a successful Deinitialize(), Initialize() can be called again without issues.
      * Confirm that Deinitialize() behaves correctly under error conditions, ensuring it does not unintentionally reset the internal state.
      * Validate the ability of Deinitialize() to reset the internal state when called from multiple threads or processes.
      * Ensure that Deinitialize() resets all aspects of the internal state, not just the parts configured during the first initialization.
      * Test cases where Deinitialize() should fail and verify that a failure does not result in an unintended reset.


.. sw_req:: Adaptive-Runtime initialization on first Initialize() call
   :id: SWS_AUTOSAR_CORETYPES_EXT_222559
   :dng_id: 222559
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_INIT_FRAMEWORK, PUB_CORE_INITDEINIT_INTERFACE

   The Adaptive Runtime shall be initialized upon the initial invocation of the Initialize() API.

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222559
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222559

      Verify that the Adaptive Runtime initializes correctly upon the first invocation of the Initialize API.


.. sw_req:: Prevent re-execution of (De)Initialization functions
   :id: SWS_AUTOSAR_CORETYPES_EXT_222736
   :dng_id: 222736
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_INIT_FRAMEWORK, PUB_CORE_INITDEINIT_INTERFACE

   The (De)Initialize API shall prevent the re-execution of (de)initialization functions after a successful execution.

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222736
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222736

      Verify that (De)Initialize APIs do not re-execute (de)initialization functions upon successful execution.


.. sw_req:: Execution of Initialization functions in ara::core
   :id: SWS_AUTOSAR_CORETYPES_EXT_222464
   :dng_id: 222464
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_INIT_FRAMEWORK, PUB_CORE_INITDEINIT_INTERFACE

   The Initialization API shall trigger the execution of declared initialization functions within the ara::core functionality.

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222464
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222464

      Verify that calling the Initialization API correctly triggers the execution of declared initialization functions within ara::core.


.. sw_req:: Declaration of individual Initialization functions for shared objects
   :id: SWS_AUTOSAR_CORETYPES_EXT_222648
   :dng_id: 222648
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_INIT_FRAMEWORK, PUB_CORE_INITDEINIT_INTERFACE

   The ara::core functionality shall enable the declaration of a single initialization function for each loadable shared object in a process (library) via a predefined symbol exposed in the shared object.

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222648
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222648

      Verify that ara::core functionality allows the declaration of a single initialization function for each loadable shared object through the exposed predefined symbol.


.. sw_req:: Standardized Initialization and Deinitialization function signature
   :id: SWS_AUTOSAR_CORETYPES_EXT_222465
   :dng_id: 222465
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_INIT_FRAMEWORK, PUB_CORE_INITDEINIT_INTERFACE

   All initialization and deinitialization functions must adhere to a single, standardized function signature.

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222465
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222465

      Verify that all initialization and deinitialization functions conform to the specified standardized function signature and can be used across different shared objects.


.. sw_req:: Deinitialize API constraint
   :id: SWS_AUTOSAR_CORETYPES_EXT_222590
   :dng_id: 222590
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_INIT_FRAMEWORK, PUB_CORE_INITDEINIT_INTERFACE

   The Deinitialize() API must exclusively invoke deinitialization functions associated with successfully executed initialization functions.

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222590
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222590

      Verify that the Deinitialize() API only calls deinitialization functions linked to previously successful initialization functions.


.. sw_req:: Error reporting in (De)Initialization
   :id: SWS_AUTOSAR_CORETYPES_EXT_222558
   :dng_id: 222558
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_INIT_FRAMEWORK, PUB_CORE_INITDEINIT_INTERFACE

    In case of an error during (de)initialization, it must be reported through the (De)Initialization API.

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222558
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222558

      Verify that any error occurring during (de)initialization is properly communicated through the (De)Initialization API.


.. sw_req:: Error Handling in (De)Initialize() API
   :id: SWS_AUTOSAR_CORETYPES_EXT_222567
   :dng_id: 222567
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_INIT_FRAMEWORK, PUB_CORE_INITDEINIT_INTERFACE

   The (De)Initialize() API must cease further (de)initialization functions upon encountering an error.

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222567
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222567

      Verify that when an error occurs during the execution of (De)Initialize() API, no additional (de)initialization functions are executed thereafter.


.. sw_req:: Dependency signaling in Initialization functions
   :id: SWS_AUTOSAR_CORETYPES_EXT_222662
   :dng_id: 222662
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_INIT_FRAMEWORK, PUB_CORE_INITDEINIT_INTERFACE

   The Initialize feature must allow individual initialization functions to indicate unmet dependencies on the initialization of other functions.

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222662
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222662

      Verify that each initialization function can communicate its unfulfilled dependencies on other functions during the Initialization process.   


.. sw_req:: Failure signaling in (De)Initialization functions 
   :id: SWS_AUTOSAR_CORETYPES_EXT_222564
   :dng_id: 222564
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_INIT_FRAMEWORK, PUB_CORE_INITDEINIT_INTERFACE

   The (de)initialize functionality must allow individual (de)initialization functions to indicate their ultimate failure during (de)initialization.

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222564
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222564

      Verify that (de)initialize functionality permits individual (de)initialization functions to report failures.


.. sw_req:: Iterative (De)Initialization process 
   :id: SWS_AUTOSAR_CORETYPES_EXT_222663
   :dng_id: 222663
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_INIT_FRAMEWORK, PUB_CORE_INITDEINIT_INTERFACE

   The (de)initialize process must continue calling (de)initialization functions until either all functions succeed or one function fails.

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222663
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222663

      * Verify that the (de)initialize functionality repeatedly calls (de)initialization functions.
      * Confirm that the (de)initialize process terminates successfully when all (de)initialization functions succeed.
      * Ensure that the (de)initialize process terminates immediately if any (de)initialization function fails.


.. sw_req:: Initialization Error Handling for dependencies 
   :id: SWS_AUTOSAR_CORETYPES_EXT_222565
   :dng_id: 222565
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_INIT_FRAMEWORK, PUB_CORE_INITDEINIT_INTERFACE

   The Initialize() API shall fail with an error if consecutive initialization functions signal a dependency requirement.

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222565
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222565

      Verify that the Initialize() API returns an error when consecutive initialization functions indicate a need for dependencies.

.. sw_req:: Deinitialization order 
   :id: SWS_AUTOSAR_CORETYPES_EXT_222566
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_INIT_FRAMEWORK, PUB_CORE_INITDEINIT_INTERFACE

   Deinitialization functions shall be called in the reverse order of their corresponding initialization functions.

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222566
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222566

      Verify that the Deinitialize() API calls deinitialization functions in the reverse order of their corresponding initialization functions.


AbortHandler Framework
----------------------

.. sw_req:: Deviation to SWS_CORE_00050
   :id: SWS_AUTOSAR_CORETYPES_EXT_222658
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_INIT_FRAMEWORK, PUB_CORE_ABORT_INTERFACE

   :need:`SWS_CORE_00050` is rejected because ``noexcept`` cannot be a part of a type-alias as per C++14 language standards.
   To be compatible with C++14, the **type-alias** ``AbortHandler`` is provided as specified below:

   .. code-block::

      using AbortHandler = void (*)();
   
   This shall then be used as the return-value type for any custom handler function registered via the ``SetAbortHandler()`` API.

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222658
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222658

      Verify the existence of the ``AbortHandler`` type-alias and that it is functionally equivalent to the return-type
      of a test custom handler function.


Dynamic Memory Management
-------------------------

Guiding Principles
^^^^^^^^^^^^^^^^^^

- According to ``ISO 26262-6:8.4.4``, dynamic objects or variables are not allowed for a software unit.
- The standard STL allocator can lead to memory fragmentation, and the default use of new and delete operations may result
  in non-deterministic execution times.
- This is a problem for embedded C++ applications where compliance with AUTOSAR rule A18-5-5 is expected.
- To offer an alternative memory management solution, a custom allocator implementation is proposed.
- When objects of different sizes are allocated and deallocated, the issue of fragmentation arises. Allowing a wide range
  of object sizes to share the same memory pool can exacerbate the fragmentation problem.
- When implementing debug features for a custom allocator, the following aspects should also be taken into account:

   - Heap memory allocation often occurs during process startup.
   - In typical memory management, especially in debug builds, it's possible to detect problems such as memory area
     boundary violations.

Requirements
^^^^^^^^^^^^

.. sw_req:: Offer a stateless real-time polymorphic allocator implementation
   :id: SWS_AUTOSAR_CORETYPES_EXT_222123
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_MEMORY_ALLOCATION, PUB_CORE_DYNAMIC_MEMORY_MANAGEMENT_INTERFACE

   *core-types* shall provide a ``ara::core::pmr::polymorphic_allocator`` type with behavior matching that of ``std::pmr::polymorphic_allocator`` from ISO/IEC 14882:2017, including its members and related constructs.

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222123
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222123

      * Verify that ``ara::core::pmr::polymorphic_allocator`` functions and behaves in accordance with ISO/IEC 14882:2017's ``std::pmr::polymorphic_allocator``.
      * Verify that the full functionality set, provided by injecting the allocator interface into allocator-aware containers i.e.,
        ``ara::core::Map<Key, T, Compare, ::polymorphic_allocator<std::pair<const Key, T>>>`` and ``ara::core::Vector<T, ::polymorphic_allocator<T>>``
        is implemented using a runtime polymorphic instance of ``ara::core::pmr::polymorphic_allocator``.


.. sw_req:: Provide a memory-resource implementation to be used in conjunction with the allocator
   :id: SWS_AUTOSAR_CORETYPES_EXT_222223
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_MEMORY_ALLOCATION, PUB_CORE_DYNAMIC_MEMORY_MANAGEMENT_INTERFACE

   *core-types* shall offer a ``ara::core::pmr::memory_resource`` type, with behavior matching ISO/IEC 14882:2017's ``std::pmr::memory_resource``, including its members and related constructs.

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222223
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222223

      * Verify that ``ara::core::pmr::memory_resource`` matches ISO/IEC 14882:2017 ``std::pmr::memory_resource`` behavior, including members and related constructs.
      * Verify that the full functionality set provided by injecting a ``memory_resource`` into allocator-aware containers i.e.,
        ``ara::core::Map<Key, T, Compare, ::memory_resource<std::pair<const Key, T>>>`` and ``ara::core::Vector<T, ::memory_resource<T>>``
        is realized through a runtime polymorphic instance of ``ara::core::pmr::memory_resource``.


.. sw_req:: Default Memory Resource Implementation
   :id: SWS_AUTOSAR_CORETYPES_EXT_222523
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_MEMORY_ALLOCATION, PUB_CORE_DYNAMIC_MEMORY_MANAGEMENT_INTERFACE

   *core-types* shall support ISO/IEC 14882:2017's functionality provided with
      ``std::pmr::new_delete_resource``
      ``std::pmr::get_default_resource``
      ``std::pmr::set_default_resource``

   by implementing the following set of functions:
      ``ara::core::pmr::create_default_memory_resource`` - explicit creation of the default memory resource
      ``ara::core::pmr::destroy_default_memory_resource`` - explicit destruction of the default memory resource
      ``ara::core::pmr::get_default_resource`` - functional equivalent of ``std::pmr::get_default_resource``
      ``ara::core::pmr::get_new_delete_resource`` - functional equivalent of ``std::pmr::new_delete_resource``

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222523
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222523

      * All interfaces provided as part of this requirement are verified.
      * Default-instantiated ``ara::core::Map<Key, T, Compare, ::memory_resource<std::pair<const Key, T>>>``
        and ``ara::core::Vector<T, ::memory_resource<T>>``
        are used to validate the functional behavior of the provided interfaces, equivalent to their ``std::pmr::_`` type.


.. sw_req:: Memory Resource Implementation utilizing heap-allocation functions
   :id: SWS_AUTOSAR_CORETYPES_EXT_222323
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_MEMORY_ALLOCATION, PUB_CORE_DYNAMIC_MEMORY_MANAGEMENT_INTERFACE

   *core-types* shall offer a memory resource based on ``ara::core::pmr::memory_resource`` that uses the global ``new`` and ``delete`` operators to allocate heap memory depending on the use-case.

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222323
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222323

      * Verify that the core-types module uses ``ara::core::pmr::memory_resource`` and employs global ``new`` and ``delete`` operators for memory management.
      * The full functionality set provided by injecting a ``new_delete_memory_resource`` into allocator-aware containers i.e.,
        ``ara::core::Map<Key, T, Compare, ::new_delete_memory_resource<std::pair<const Key, T>>>``
        and ``ara::core::Vector<T, ::new_delete_memory_resource<T>>``
        behave functionally equivalent to their instances instantiated with ``std::allocator``.
      * When the container instances are resized, the ``new_delete_memory_resource`` dynamically allocates more memory from the OS.


.. sw_req:: Bounded-time memory allocation/deallocation operations with relatively minimal fragmentation
   :id: SWS_AUTOSAR_CORETYPES_EXT_222623
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_MEMORY_ALLOCATION, PUB_CORE_DYNAMIC_MEMORY_MANAGEMENT_INTERFACE

   *core-types* shall provide constant-time dynamic memory allocation and deallocation functions through its custom memory allocator implementation, with minimal fragmentation when compared to the OS heap manager.

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222623
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222623

      * Confirm that memory allocation and deallocation operations do not depend on the size of memory requested.
      * Ensure that memory is correctly allocated and deallocated without memory leaks or corruption.
      * Verify that the memory fragmentation will be of the same order of magnitude as, for example, `Implementation of a constant-time dynamic storage allocator`_.
      * Verify that *core-types* offers an API to create and initialize a Control structure for the custom memory allocator.

.. sw_req:: Memory Resource for real-time memory allocation
   :id: SWS_AUTOSAR_CORETYPES_EXT_222423
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_MEMORY_ALLOCATION, PUB_CORE_DYNAMIC_MEMORY_MANAGEMENT_INTERFACE

   *core-types* must utilize the ``ara::core::pmr::memory_resource`` to allocate memory using the realtime memory allocator, serving the following primary use-cases:
   #. Allocating memory regions of user-specified sizes.
   #. Safely managing and initializing memory resources for user memory requirements

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222423
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222423

      * Verify that *core-types* uses ``ara::core::pmr::memory_resource`` for memory allocation.
      * Ensure successful allocation of memory regions with user-specified sizes.
      * Verify the safe management and initialization of memory resources for user memory requirements.
      * The full functionality set provided by injecting a ``safe_memory_resource`` into allocator-aware containers i.e.,
        ``ara::core::Map<Key, T, Compare, ::safe_memory_resource<std::pair<const Key, T>>>``
        and ``ara::core::Vector<T, ::safe_memory_resource<T>>``
        behave functionally equivalent to their instances instantiated with ``std::allocator`` without dynamically
        allocating more memory from the OS.


.. sw_req:: Thread-safe Memory Resource for real-time memory allocation
   :id: SWS_AUTOSAR_CORETYPES_EXT_222203
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_MEMORY_ALLOCATION, PUB_CORE_DYNAMIC_MEMORY_MANAGEMENT_INTERFACE

   In addition to the memory resource for real-time allocation as specified in :need:`SWS_AUTOSAR_CORETYPES_EXT_222423`, *core-types* shall also provide a thread safe-version to support multithreaded use-cases.

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222203
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222203

      * Verify that *core-types* provides a thread-safe memory resource using the real-time allocator
      * Verify that the API of the provided memory resource is identical to that of the ``ara::core::safe_memory_resource`` for interchangeability.
      * Verify that it is possible for users to access the ``thread_safe_memory_resource`` from multiple threads without any concurrency or synchronization issues.
      * The full functionality set provided by injecting a ``thread_safe_memory_resource`` into allocator-aware containers i.e., ``ara::core::Map<Key, T, Compare, ::thread_safe_memory_resource<std::pair<const Key, T>>>``
        and ``ara::core::Vector<T, ::thread_safe_memory_resource<T>>`` behave functionally equivalent to their instances instantiated with ``std::allocator``, without dynamically allocating more memory from the OS.


.. sw_req:: Static Storage real-time Memory Pool
   :id: SWS_AUTOSAR_CORETYPES_EXT_222213
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_MEMORY_ALLOCATION, PUB_CORE_DYNAMIC_MEMORY_MANAGEMENT_INTERFACE

   In order to support process-wide memory allocation use-cases, *core-types* shall offer a static-storage duration memory pool for real-time memory allocation.

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222213
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222213

      * Verify that *core-types* provides a static-storage duration memory pool using the real-time allocator
      * Verify that the offered memory pool is thread-safe.


.. sw_req:: Memory allocation utility functions
   :id: SWS_AUTOSAR_CORETYPES_EXT_222233
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_MEMORY_ALLOCATION, PUB_CORE_DYNAMIC_MEMORY_MANAGEMENT_INTERFACE

   *core-types* shall provide utility functions that aid in calculating the total memory-pool size required and checking whether a new allocation is possible with the current free memory available in the pool.

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222233
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222233

      The following utility APIs offered by *core-types* are verified via tests for their logical & functional correctness:
         
         - ``ara::core::pmr::get_size_of_promise_instance<Type>`` - Calculate necessary free space in a memory pool to allocate a promise of type ``Type``
         - ``ara::core::get_storage_requirement_of_promise<Type, N>`` - Calculate the required memory pool size to allocate ``N`` Promises of type ``Type``
         - ``ara::core::pmr::get_size_of_callable_instance<Type>`` - Calculate necessary free space in a memory pool to allocate a continuation of type ``Type`` using ``Future::then()``
         - ``ara::core::get_storage_requirement_of_callable<Type, N>`` - Calculate the required memory pool size to allocate ``N`` continuations of type ``Type``
         - ``calculate_map_capacity_in_bytes(std::size_t elements)`` - Calculate the required memory pool size to allocate an ``ara::core::Map``  with ``elements`` number of elements
         - ``calculate_vector_capacity_in_bytes(std::size_t elements)`` - Calculate the required memory pool size to allocate an ``ara::core::Vector`` with ``elements`` number of elements


.. sw_req:: Memory allocation error-handling
   :id: SWS_AUTOSAR_CORETYPES_EXT_222023
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_MEMORY_ALLOCATION, PUB_CORE_DYNAMIC_MEMORY_MANAGEMENT_INTERFACE

   In the event of a memory allocation failure by the memory allocator, it shall be treated equivalently to a ``Violation``, as specified in :need:`SWS_CORE_00023`.

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222023
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222023

      * Verify that a memory allocation failure by the memory allocator is treated as a ``Violation`` according to :need:`SWS_CORE_00023`.
      * Verify that ``ara::core::Abort`` is called in case of failed memory allocations originating from any instance of a custom allocator.


.. sw_req:: Enhanced debugging and memory validation
   :id: SWS_AUTOSAR_CORETYPES_EXT_222823
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_ARA_CORE_MEMORY_ALLOCATION, PUB_CORE_DYNAMIC_MEMORY_MANAGEMENT_INTERFACE

   *core-types* must provide additional capabilities, enabling thorough debugging of ``malloc`` and ``free`` operations, allowing detection and investigation of unexpected behavior and fault/error scenarios.
   #. The system shall track the allocation and de-allocation count and validate it upon the destruction of the control structure to prevent memory leaks.
   #. The system shall validate the integrity of both the memory pool and individual memory blocks within the pool.

   .. verify:: VC_SWS_AUTOSAR_CORETYPES_EXT_222823
      :id: VC_SWS_AUTOSAR_CORETYPES_EXT_222823

      * Verify the ability to trace and analyze ``malloc`` and ``free`` operations for anomalies and deviations from expected behavior.
      * Confirm the capability to identify fault/error scenarios related to ``malloc`` and ``free``.
      * Ensure that debugging enhancements are effective in practice through testing and validation.


_`DOC_ISO148822017_3a_N4659`: "N4659: Working Draft, Standard for ProgrammingLanguage C++"; Publisher: Committee, JTC1/SC22/WG21 - The C++ Standards; URL: http://www.open-std.org/jtc1/sc22/wg21/docs/papers/2017/n4659.pdf

.. target-notes::

.. _`TLSF A new dynamic memory allocator for real-time systems`: Masmano, M. & Ripoll, I. & Crespo, Alfons & Real, Jorge. (2004). TLSF: A new dynamic memory allocator for real-time systems. Euromicro Conference on Real-Time Systems. 1.  79- 88. 10.1109/EMRTS.2004.1311009.
.. _`Implementation of a constant-time dynamic storage allocator`: Masmano, Miguel & Ripoll, Ismael & Real, Jorge & Crespo, Alfons & Wellings, Andy. (2008). Implementation of a constant-time dynamic storage allocator. Software: Practice and Experience. 38. 995 - 1026. 10.1002/spe.858.
