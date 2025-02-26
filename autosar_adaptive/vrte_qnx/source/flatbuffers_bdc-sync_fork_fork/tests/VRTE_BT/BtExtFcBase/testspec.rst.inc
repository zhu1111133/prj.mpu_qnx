.. test_spec:: Check that FcBase<T> is correctly implemented
   :id: TS_BINARY_EXT_FC_BASE
   :status: accepted
   :tests: SWS_FLATBUFFERS_EXT_00013
   :satisfied_by: TR_BINARY_EXT_FC_BASE

   **Test Design**

      This test checks that the ``FcBase<T>`` base class is correctly defined with the
      expected API and semantics.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: Check that FcBase<T> exposes the required API.
      - Scenario 2: Check that FcBase<T>'s exposed API is noexcept.
      - Scenario 3: Check that FcBase<T>'s exposed API is constexpr.
      - Scenario 4: Check that FcBase<T> defers to T for its return values.

      Used methods to determine the test content:

      - Requirement based testing
      - Interface testing
      - Scenario testing


   **Test Details**

      - Test Preparation: Define derived class for ``T`` in ``FcBase<T>``

        This "scenario" handles the preparation that is identical for all other scenarios.

        #. Preparation

           **Description**

              Define the following class in the global namespace:

              .. code-block:: cpp

                 struct Example
                 {
                       static constexpr std::int32_t _versionMajor() noexcept {
                          return 5;
                       }
                       static constexpr std::int32_t _versionMinor() noexcept {
                          return 8;
                       }
                       static constexpr const char * _name() noexcept {
                          return "Some Name";
                       }
                 };
              

              Use the class to instantiate ``FcBase<T>`` as so:

              .. code-block:: cpp

                 using FcExample = flatbuffers::vrte::FcBase<Example>;

           **Expected Result**

              Type ``FcExample`` exists with no compilation error, and can be referenced in all other scenarios.


      - Scenario 1: Check that FcBase<T> exposes the required API.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation" if not already executed.

           **Expected Result**

              Scenario was executed successfully.

        #. Check APIs exist

           **Description**

              Check that ``FcExample`` has the following static member functions:

              - ``std::int32_t versionMajor()``
              - ``std::int32_t versionMinor()``
              - ``const char * name()``

           **Expected Result**

              ``FcExample`` has defined all 3 static member functions.


      - Scenario 2: Check that ``FcBase<T>``'s exposed API is noexcept.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation" if not already executed.

           **Expected Result**

              Scenario was executed successfully.

        #. Check APIs are noexcept

           **Description**

              Check that the following static member functions in ``FcExample`` are ``noexcept``:

              - ``versionMajor()``
              - ``versionMinor()``
              - ``name()``

           **Expected Result**

              All 3 static member functions are ``noexcept``.


      - Scenario 3: Check that FcBase<T>'s exposed API is constexpr.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation" if not already executed.

           **Expected Result**

              Scenario was executed successfully.

        #. Check APIs are constexpr

           **Description**

              Check that the following static member functions in ``FcExample`` are ``constexpr``:

              - ``versionMajor()``
              - ``versionMinor()``
              - ``name()``

           **Expected Result**

              All 3 static member functions are ``constexpr``.


      - Scenario 4: Check that ``FcBase<T>`` defers to ``T`` for its return values.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation" if not already executed.

           **Expected Result**

              Scenario was executed successfully.

        #. Check APIs return same value

           **Description**

              The following values match:

              - ``FcExample::versionMajor()`` matches ``Example::_versionMajor()``
              - ``FcExample::versionMinor()`` matches ``Example::_versionMinor()``
              - ``FcExample::name()`` matches ``Example::_name()``

           **Expected Result**

              All 3 sets of functions return matching values.


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.

      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtExtFcBase`` and execute ``run.sh``.

         **Expected Result**

            - Output ``Execution of binary './BtExtFcBase' with filter '*' was successful``
            - File ``BtExtFcBase.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtExtFcBase_stdout.log`` was created and contains the lines ``[  PASSED  ] 4 tests.``
