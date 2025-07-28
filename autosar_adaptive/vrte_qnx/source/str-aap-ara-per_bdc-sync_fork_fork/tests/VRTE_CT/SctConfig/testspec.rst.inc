.. test_spec:: SctConfig
   :id: TS_COMPONENT_CONFIG
   :status: accepted
   :tests: SC_PER_CONFIG, DD_CFG_LAYOUT_MIRRORS_AUTOSAR, DD_CFG_READ_ONLY
   :satisfied_by: TR_COMPONENT_CONFIG
   :tags: test_interface, test_equi_class, test_fault_inj

   **Test Scope**

      This component test focuses on the ``config`` software component. It tests any design decisions directly related
      to the component.

   **Test Design**

      The ``config`` software component is used without modification.

      The following elements of code are mocked with gmock to verify the behaviour of ``config``:

      - ``utils`` (internal software component)
      - ``flatcfg`` (external dependency)
      - ``flatbuffers`` (external dependency with internal generated header)
      - ``ara::log`` (external dependency)

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: Check that ``config`` types have the relation described in ``DD_CFG_LAYOUT_MIRRORS_AUTOSAR``
      - Scenario 2: Check that all public member functions of ``config`` types are ``const`` qualified
      - Scenario 10a: Check that URI strings without scheme are treated as if they had the scheme file:// - file storages
      - Scenario 10b: Check that URI strings without scheme are treated as if they had the scheme file:// - key/value storages
      - Scenario 11a: Check that URI strings with a scheme are considered valid only if they have the scheme file:// - file storages
      - Scenario 11b: Check that URI strings with a scheme are considered valid only if they have the scheme file:// - key/value storages
      - Scenario 12a: Check that URI strings are considered valid only if they are not containing invalid substrings - file storages
      - Scenario 12b: Check that URI strings are considered valid only if they are not containing invalid substrings - key/value storages
      - Scenario 13a: Check that URI strings are considered valid only if the path starts with the '/' character - file storages
      - Scenario 13b: Check that URI strings are considered valid only if the path starts with the '/' character - key/value storages

      Used methods to determine the test content

      - Interface test

   **Test Details**

      - Scenario 1: Check that ``config`` types have the relation described in ``DD_CFG_LAYOUT_MIRRORS_AUTOSAR``

      The intention of this test is to verify that the relation between types in ``config`` closely follows the relation
      described by AUTOSAR in the TPS Manifest.
      This test scenario covers the design decision ``DD_CFG_LAYOUT_MIRRORS_AUTOSAR``.

        #. Check that ``FileStorage`` is obtainable from ``Config``

           **Description**

              Check that the function ``Config::fileStorage(StringView)`` returns ``Optional<FileStorage>``.

           **Expected Result**

              Check is successful.

        #. Check that ``KeyValueStorage`` is obtainable from ``Config``

           **Description**

              Check that the function ``Config::keyValueStorage(StringView)`` returns ``Optional<KeyValueStorage>``.

           **Expected Result**

              Check is successful.

        #. Check that ``FileElement`` is obtainable from ``FileStorage``

           **Description**

              Check that the function ``FileStorage::fileElement(StringView)`` returns ``Optional<FileElement>``.

           **Expected Result**

              Check is successful.

        #. Check that ``DataElement`` is obtainable from ``KeyValueStorage``

           **Description**

              Check that the function ``KeyValueStorage::dataElement(StringView)`` returns ``Optional<DataElement>``.

           **Expected Result**

              Check is successful.

        #. Check that ``FileStorage`` and ``KeyValueStorage`` share an abstract base class ``Storage``

           **Description**

              Call ``std::is_abstract<Storage>``, ``std::is_base_of<Storage, FileStorage>``, and ``std::is_base_of<Storage, KeyValueStorage>``

           **Expected Result**

              All trait types' ``::value`` member is ``true``.


      - Scenario 2: Check that all public member functions of ``config`` types are ``const`` qualified

      The intention of this is to verify that a user cannot mutate the state of ``config`` objects.
      This test scenario covers the design decision ``DD_CFG_READ_ONLY``.

        #. Check that all named public member functions are ``const`` qualified

           **Description**

              Check that all named public member functions in the following classes are ``const`` qualified:

              - ``Config``
              - ``Storage``, ``FileStorage``, ``KeyValueStorage``
              - ``FileElement``, ``DataElement``
              - ``RedundancyHandling``, ``RedundancyHandling{MOutOfN, Checksum, Crc, Hash}``

              If a member function is inherited, only check it in the least derived class. Currently this means that no
              public member functions need to be checked for the following classes because they derive all of them:

              - ``RedundancyHandlingCrc``

           **Expected Result**

              All checks are successful.


      - Scenario 10a: Check that URI strings without scheme are treated as if they had the scheme file:// - file storages

      The intention of this is to verify that URI strings without scheme are treated as if they had the scheme file://.
      This test scenario covers the design decision ``DD_CFG_URI_SCHEME_DEFAULTS_TO_FILE`` for file storages.

        #. Parse the deployment URI for a FileStorage

           **Description**

              Call ``config::_detail::FileStorageParser::parseDeploymentUris`` with an URI string without a scheme

           **Expected Result**

              Operation is successful, URI is valid


      - Scenario 10b: Check that URI strings without scheme are treated as if they had the scheme file:// - key/value storages

      The intention of this is to verify that URI strings without scheme are treated as if they had the scheme file://.
      This test scenario covers the design decision ``DD_CFG_URI_SCHEME_DEFAULTS_TO_FILE`` for key/value storages.

        #. Parse the deployment URI for a KeyValueStorage

           **Description**

              Call ``config::_detail::KeyValueStorageParser::parseDeploymentUris`` with an URI string without a scheme

           **Expected Result**

              Operation is successful, URI is valid


      - Scenario 11a: Check that URI strings with a scheme are considered valid only if they have the scheme file:// - file storages

      The intention of this is to verify that URI strings with a scheme are considered valid only if they have the scheme file://.
      This test scenario covers the design decision ``DD_CFG_URI_SCHEME_ONLY_FILE_VALID`` for file storages.

        #. Parse the deployment URI for a FileStorage

           **Description**

              Call ``config::_detail::FileStorageParser::parseDeploymentUris`` with an URI string with a scheme different from file://

           **Expected Result**

              Operation is successful, URI is invalid

        #. Parse the deployment URI for a FileStorage

           **Description**

              Call ``config::_detail::FileStorageParser::parseDeploymentUris`` with an URI string with a scheme file://

           **Expected Result**

              Operation is successful, URI is valid


      - Scenario 11b: Check that URI strings with a scheme are considered valid only if they have the scheme file:// - key/value storages

      The intention of this is to verify that URI strings with a scheme are considered valid only if they have the scheme file://.
      This test scenario covers the design decision ``DD_CFG_URI_SCHEME_ONLY_FILE_VALID`` for key/value storages.

        #. Parse the deployment URI for a KeyValueStorage

           **Description**

              Call ``config::_detail::KeyValueStorageParser::parseDeploymentUris`` with an URI string with a scheme different from file://

           **Expected Result**

              Operation is successful, URI is invalid

        #. Parse the deployment URI for a KeyValueStorage

           **Description**

              Call ``config::_detail::KeyValueStorageParser::parseDeploymentUris`` with an URI string with a scheme file://

           **Expected Result**

              Operation is successful, URI is valid


      - Scenario 12a: Check that URI strings are considered valid only if they are not containing invalid substrings - file storages

      The intention of this is to verify that URI strings are considered valid only if they are not containing invalid substrings.
      This test scenario covers the design decision ``DD_CFG_URI_PATH_REJECTED_SUBSTRINGS`` for file storages.

        #. Parse the deployment URI for a FileStorage

           **Description**

              Call ``config::_detail::FileStorageParser::parseDeploymentUris`` with an URI string containing the substring ","

           **Expected Result**

              Operation is successful, URI is invalid

        #. Parse the deployment URI for a FileStorage

           **Description**

              Call ``config::_detail::FileStorageParser::parseDeploymentUris`` with an URI string containing the substring ";"

           **Expected Result**

              Operation is successful, URI is invalid

        #. Parse the deployment URI for a FileStorage

           **Description**

              Call ``config::_detail::FileStorageParser::parseDeploymentUris`` with an URI string containing the substring "\0"

           **Expected Result**

              Operation is successful, URI is invalid

        #. Parse the deployment URI for a FileStorage

           **Description**

              Call ``config::_detail::FileStorageParser::parseDeploymentUris`` with an URI string containing the substring "./"

           **Expected Result**

              Operation is successful, URI is invalid

        #. Parse the deployment URI for a FileStorage

           **Description**

              Call ``config::_detail::FileStorageParser::parseDeploymentUris`` with an URI string containing the substring "../"

           **Expected Result**

              Operation is successful, URI is invalid

        #. Parse the deployment URI for a FileStorage

           **Description**

              Call ``config::_detail::FileStorageParser::parseDeploymentUris`` with an URI string containing the substring "/."

           **Expected Result**

              Operation is successful, URI is invalid

        #. Parse the deployment URI for a FileStorage

           **Description**

              Call ``config::_detail::FileStorageParser::parseDeploymentUris`` with an URI string containing the substring "/.."

           **Expected Result**

              Operation is successful, URI is invalid


      - Scenario 12b: Check that URI strings are considered valid only if they are not containing invalid substrings - key/value storages

      The intention of this is to verify that URI strings are considered valid only if they are not containing invalid substrings.
      This test scenario covers the design decision ``DD_CFG_URI_PATH_REJECTED_SUBSTRINGS`` for key/value storages.

        #. Parse the deployment URI for a KeyValueStorage

           **Description**

              Call ``config::_detail::KeyValueStorageParser::parseDeploymentUris`` with an URI string containing the substring ","

           **Expected Result**

              Operation is successful, URI is invalid

        #. Parse the deployment URI for a KeyValueStorage

           **Description**

              Call ``config::_detail::KeyValueStorageParser::parseDeploymentUris`` with an URI string containing the substring ";"

           **Expected Result**

              Operation is successful, URI is invalid

        #. Parse the deployment URI for a KeyValueStorage

           **Description**

              Call ``config::_detail::KeyValueStorageParser::parseDeploymentUris`` with an URI string containing the substring "\0"

           **Expected Result**

              Operation is successful, URI is invalid

        #. Parse the deployment URI for a KeyValueStorage

           **Description**

              Call ``config::_detail::KeyValueStorageParser::parseDeploymentUris`` with an URI string containing the substring "./"

           **Expected Result**

              Operation is successful, URI is invalid

        #. Parse the deployment URI for a KeyValueStorage

           **Description**

              Call ``config::_detail::KeyValueStorageParser::parseDeploymentUris`` with an URI string containing the substring "../"

           **Expected Result**

              Operation is successful, URI is invalid

        #. Parse the deployment URI for a KeyValueStorage

           **Description**

              Call ``config::_detail::KeyValueStorageParser::parseDeploymentUris`` with an URI string containing the substring "/."

           **Expected Result**

              Operation is successful, URI is invalid

        #. Parse the deployment URI for a KeyValueStorage

           **Description**

              Call ``config::_detail::KeyValueStorageParser::parseDeploymentUris`` with an URI string containing the substring "/.."

           **Expected Result**

              Operation is successful, URI is invalid


      - Scenario 13a: Check that URI strings are considered valid only if the path starts with the '/' character - file storages

      The intention of this is to verify that URI strings are considered valid only if the path starts with the '/' character.
      This test scenario covers the design decision ``DD_CFG_URI_PATH_LEADING_SLASH`` for file storages.

        #. Parse the deployment URI for a FileStorage

           **Description**

              Call ``config::_detail::FileStorageParser::parseDeploymentUris`` with an URI string where path doesn't start with the '/' character

           **Expected Result**

              Operation is successful, URI is invalid

        #. Parse the deployment URI for a FileStorage

           **Description**

              Call ``config::_detail::FileStorageParser::parseDeploymentUris`` with an URI string where path starts with the '/' character

           **Expected Result**

              Operation is successful, URI is valid


      - Scenario 13b: Check that URI strings are considered valid only if the path starts with the '/' character - key/value storages

      The intention of this is to verify that URI strings are considered valid only if the path starts with the '/' character.
      This test scenario covers the design decision ``DD_CFG_URI_PATH_LEADING_SLASH`` for key/value storages.

        #. Parse the deployment URI for a KeyValueStorage

           **Description**

              Call ``config::_detail::KeyValueStorageParser::parseDeploymentUris`` with an URI string where path doesn't start with the '/' character

           **Expected Result**

              Operation is successful, URI is invalid

        #. Parse the deployment URI for a KeyValueStorage

           **Description**

              Call ``config::_detail::KeyValueStorageParser::parseDeploymentUris`` with an URI string where path starts with the '/' character

           **Expected Result**

              Operation is successful, URI is valid


   **Test Execution**

      #. **Description**

            Prepare the environment for running the test.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

         Change into the test folder ``/opt/vrte/VRTE_CT/SctConfig`` and execute the binary ``SctConfig``.

         **Expected Result**

            - Output: ``Execution of the binary './SctConfig' with filter '*' was successful``
            - File ``SctConfig.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``SctConfig_stdout.log`` was created and contains the line ``[  PASSED  ] 10 tests.``


