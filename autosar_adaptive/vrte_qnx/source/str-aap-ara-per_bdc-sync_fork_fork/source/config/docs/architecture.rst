######
Config
######

.. sw_comp:: SW component Config
   :id: SC_PER_CONFIG
   :status: accepted

   Contains the functionality to read the configuration from FlatCfg library and expose it in a simplified way to clients.
   Configuration for persistency is aligned to the quite complex Autosar meta-model. In order to provide easy and efficient access to all configuration elements, 
   an abstraction level was implemented in SW Component Config. The abstraction layer mirrors the Autosar meta-model as much
   as possible while removing complexities such as the separation of design and deployment configurations.

   **Detailed Design**: :doc:`detailed_design`

*****************
Design  Decisions
*****************

.. des_dec:: Load the configuration during initialization.
   :id: DD_CFG_LOAD_DURING_INIT
   :status: accepted
   :relates_to: SC_PER_CONFIG

   Adaptive application is initializing all related modules with call of ara::core::Initialize(). Reading of configuration is done in this stage.
   For each configured storage (Port linked to the process) separate configuration element is created. This element is accessible through the port shortname.
   
   .. uml::
        
      participant AdaptiveApplication
      participant Persistency
      participant "Config" as Configuration #99FF99
      participant "FlatCfg Library" as FlatCfgLib

      AdaptiveApplication -> Persistency: ara::core::Initialize()
      Persistency -> Configuration: config::getConfig()
      Configuration -> FlatCfgLib: extract all data from FlatCfg
      FlatCfgLib --> Configuration: done
      Configuration -> Configuration: build configuration data model


.. des_dec:: The configuration structure shall mirror the Autosar metamodel as closely as possible.
   :id: DD_CFG_LAYOUT_MIRRORS_AUTOSAR
   :status: accepted
   :relates_to: SC_PER_CONFIG

   The following diagram depicts the class structure of the Autosar metamodel, showing how it is split into interface
   and design, with interface having an additional RequiredComSpec metaclass.

   .. uml::

      abstract "PersistencyInterface" as ifacePer
      class "PersistencyFileStorageInterface" as ifaceFs
      class "PersistencyKeyValueStorageInterface" as ifaceKvs
      abstract "PersistencyInterfaceElement" as ifacePerElem
      class "PersistencyFileElement" as ifaceFsElem
      class "PersistencyDataElement" as ifaceKvsElem
      metaclass "PersistencyDataRequiredComSpec" as rcsKvs

      ifacePer <-- ifaceFs
      ifacePer <-- ifaceKvs
      ifacePerElem <-- ifaceFsElem
      ifacePerElem <-- ifaceKvsElem
      ifaceFs .. ifaceFsElem
      ifaceKvs .. ifaceKvsElem
      rcsKvs .. ifaceKvsElem

      abstract "PersistencyDeployment" as depPer
      class "PersistencyFileStorage" as depFs
      class "PersistencyKeyValueStorage" as depKvs
      abstract "PersistencyDeploymentElement" as depPerElem
      class "PersistencyFile" as depFsElem
      class "PersistencyKeyValuePair" as depKvsElem

      depPer <-- depFs
      depPer <-- depKvs
      depPerElem <-- depFsElem
      depPerElem <-- depKvsElem
      depFs .. depFsElem
      depKvs .. depKvsElem

   The following diagram depicts how we can most closely model this in C++. There is no longer a distinction between
   interface (design) and deployment configuration, and these are combined before being exposed to the consumer.
   Note that while it might seem ideal to have an ``Element`` abstract base class as a counterpart to ``Storage``, there
   is no functional need for it, so it was omitted for simplicity.

   .. uml::

      class "config::Config" as config
      abstract "config::Storage" as storage
      class "config::FileStorage" as fs
      class "config::KeyValueStorage" as kvs
      class "config::FileElement" as fsElem
      class "config::DataElement" as kvsElem

      config .. fs
      config .. kvs
      storage <-- fs
      storage <-- kvs
      fs .. fsElem
      kvs .. kvsElem


.. des_dec:: The configuration shall be read-only.
   :id: DD_CFG_READ_ONLY
   :status: accepted
   :relates_to: SC_PER_CONFIG

   The configuration does not change at runtime, so there is no reason that any member functions should mutate any
   internal state. All public member functions and all public data members should be marked ``const``.


.. des_dec:: The configuration shall be cached once it is loaded and validated.
   :id: DD_CFG_CACHE_ON_LOAD
   :status: accepted
   :relates_to: SC_PER_CONFIG

   The free function ``config::getConfig()`` is used to load the configuration. This is an expensive operation, and since
   the configuration does not change at runtime, its value shall be cached to avoid repeating the same operation with
   no benefit.


.. des_dec:: No public member function shall return a ``Result<T>`` to the user.
   :id: DD_CFG_NO_ERROR
   :status: accepted
   :relates_to: SC_PER_CONFIG

   Since the configuration does not change after it is loaded, we can completely validate it during the loading stage.
   The function ``config::getConfig()`` must be called to load the configuration, and this free function may return a
   ``Result<T>`` type, propagating any validation error.
   If this succeeds, then there is no reason any further call to another function that is part of this component should
   fail, and so there is no reason to return ``Result<T>``.
   This reduces the overhead of having to perform checks at runtime by the consumers of this component, as well as
   minimizing surface area where errors can occur.


.. des_dec:: Only the top-level configuration class shall be directly constructible by the user.
   :id: DD_CFG_NO_PUBLIC_CTOR
   :status: accepted
   :relates_to: SC_PER_CONFIG

   In order to provide the guarantee that all instances of ``config`` classes are valid and uphold the invariants expected
   of these types, the user cannot be allowed to construct any of these types directly.
   We want to provide this guarantee to reduce required runtime checks by the consumers of this component.
   The class ``config::Config`` shall have a constructor which the user can access, but ``config::FileStorage`` and
   ``config::KeyValueStorage`` instances are only available through ``config::Config``'s member functions, and
   ``config::FileElement`` and ``config::DataElement`` instances are only available through their respective storage
   instances' member functions.


.. des_dec:: No dynamic memory allocation shall happen after the configuration is loaded.
   :id: DD_CFG_NO_ALLOC_AFTER_LOAD
   :status: accepted
   :relates_to: SC_PER_CONFIG

   Since the configuration does not change after it is loaded, there should be no dynamic allocations happening when
   using this component.


.. des_dec:: Member functions shall not return a copy of any non-trivially copyable types which are external to this component.
   :id: DD_CFG_NO_COPIES
   :status: accepted
   :relates_to: SC_PER_CONFIG

   In order to minimize dynamic memory allocations, we want to avoid using types such as containers or ``InstanceSpecifier``.
   The simplest way to achieve this is to ban member functions from returning copies of such types. Where possible, we
   shall use view equivalents (e.g. ``StringView`` and ``Span<T>``), otherwise we shall return ``const T&``.
   This does not need to be explicitly checked for types in the ``config::`` namespace since they will already be as
   efficient as possibly, but will likely not be trivially copyable.


.. des_dec:: All ``StringView``s returned by this component shall be null-terminated.
   :id: DD_CFG_STRINGS_ARE_NULL_TERMINATED
   :status: accepted
   :relates_to: SC_PER_CONFIG

   This lets us pass paths obtained from this component directly to OS APIs that expect a null-terminated C string
   without needing to construct a ``String`` object.


.. des_dec:: All directory paths shall be terminated with a path separator.
   :id: DD_CFG_DIR_PATHS_END_WITH_SEPARATOR
   :status: accepted
   :relates_to: SC_PER_CONFIG

   This is a safety feature so that even if we forget to put append a separator when extending a directory path, our code
   will still work correctly.


.. des_dec:: ``UriString``s without a scheme shall be treated as if their scheme is ``file://``.
   :id: DD_CFG_URI_SCHEME_DEFAULTS_TO_FILE
   :status: accepted
   :relates_to: SC_PER_CONFIG

   This is backwards compatible with current existing behaviour, and is likely what users expect to happen if they try
   to pass a direct path rather than a full URI.


.. des_dec:: ``UriString``s with a scheme other than ``file://`` shall be treated as invalid and cause an error.
   :id: DD_CFG_URI_SCHEME_ONLY_FILE_VALID
   :status: accepted
   :relates_to: SC_PER_CONFIG

   In the future Autosar may decide to add support for network backed storages, which may use a different scheme. In order
   to ensure that we don't face issues down the line, we shall be strict with the schemes we accept.
   We shall only accept ``file://`` as a scheme since we only support file backed storages, and all other schemes shall
   be rejected.


.. des_dec:: ``UriString``s path can't contain certain substrings, if they do, they should be rejected during validation.
   :id: DD_CFG_URI_PATH_REJECTED_SUBSTRINGS
   :status: accepted
   :relates_to: SC_PER_CONFIG

   The following substrings are forbidden in the path section of URI strings : ",", ";", "\0", "./", "../".
   This also guarantees that there will be no relative paths in URI strings.


.. des_dec:: ``UriString``s path must start with '/', if they don't, they should be rejected during validation.
   :id: DD_CFG_URI_PATH_LEADING_SLASH
   :status: accepted
   :relates_to: SC_PER_CONFIG

   The path in URI strings must always start with the '/' character.


.. des_dec:: Configured storage elements shall be retrievable using both their port shortname and their instance specifier.
   :id: DD_CFG_GET_STORAGE_WITH_SHORTNAME_AND_SPECIFIER
   :status: accepted
   :relates_to: SC_PER_CONFIG

   We need storage elements to be retrievable using their instance specifier because that is what the user will provide
   us through our public API. However instance specifiers are expensive to create when not being provided by the user,
   so storage elements should also be retrievable by their port shortname, which is cheaper to construct.


**********************
Satisfies Requirements
**********************

.. needtable::
   :filter: type == "sw_req" and "SC_PER_CONFIG" in satisfied_by
   :style: table
   :columns: id;status,title


***************
Tested by (SCT)
***************

.. needtable::
   :filter: type == "test_spec" and "SC_PER_CONFIG" in tests
   :style: table
   :columns: id;status
