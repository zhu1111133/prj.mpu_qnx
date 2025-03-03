.. test_spec:: max_timeouts_no_miss
   :id: TS_COMPONENT_TIMEOUT_MAX_TIMEOUTS_NO_MISS
   :status: accepted
   :tags: test_req_based, test_equi_class, test_interface
   :tests: SC_STM_TimeOutSystem


   **Test Design**

      | This test checks behavior of timeout implementation with MAX_TIMEOUTS(=200) timeouts raised and checks if nothing is lost
      | Expected result: MAX_TIMEOUTS timeout callbacks are called

   **Test Details**

   .. uml::

        box Timeout #LightBlue
        participant Test
        participant TimeoutSystem
        participant CallbackCounter
        end box
        participant POSIX

 

        group Test execution
        activate Test 
        Test -> TimeoutSystem: create_timeouts([MAX_TIMEOUTS])
        Test -> POSIX: wait_for_expire_time()
 
        TimeoutSystem ->CallbackCounter: callback()
        CallbackCounter ->Test: increase_counter()
        POSIX -> Test: time_expired()
        Test -> Test : check_counter(MAX_TIMEOUTS)

.. test_spec:: max_timeouts_half_aborted
   :id: TS_COMPONENT_TIMEOUT_MAX_TIMEOUTS_HALF_ABORTED_HALF_NO_MISS
   :status: accepted
   :tags: test_req_based, test_equi_class, test_interface
   :tests: SC_STM_TimeOutSystem


   **Test Design**

      | This test checks behavior of timeout implementation with MAX_TIMEOUTS(=200) timeouts raised
      | one half of MAX_TIMEOUTS(=100) will be aborted
      | test checks if nothing of the other MAX_TIMEOUTS(=100) is lost
      | Expected result: half of MAX_TIMEOUTS timeout callbacks are called

   **Test Details**

   .. uml::

        box Timeout #LightBlue
        participant Test
        participant TimeoutSystem
        participant CallbackCounter
        end box
        participant POSIX

 
        group Test execution
        activate Test 
        Test -> TimeoutSystem: create_timeouts([MAX_TIMEOUTS])

        Test -> TimeoutSystem: abort_timeouts([MAX_TIMEOUTS / 2])
        Test -> POSIX: wait_for_expire_time()
        TimeoutSystem ->CallbackCounter: callback()
        CallbackCounter ->Test: increase_counter()
 
        POSIX -> Test: time_expired()
        Test -> Test : check_counter(MAX_TIMEOUTS / 2)

.. test_spec:: max_half_timeouts_passes_other_max_half
   :id: TS_COMPONENT_TIMEOUT_MAX_TIMEOUTS_HALF_PASSES_OTHER_HALF
   :status: accepted
   :tags: test_req_based, test_equi_class, test_interface
   :tests: SC_STM_TimeOutSystem


   **Test Design**

      | This test checks behavior of timeout implementation with MAX_TIMEOUTS(=200) timeouts raised
      | one half of MAX_TIMEOUTS(=100) will be installed with small timeouts
      | one half of MAX_TIMEOUTS(=100) will be installed with bigger timeouts and each timeout will check if all small were raised before
      | test checks if nothing of both MAX_TIMEOUTS(=200) is lost
      | Expected result: half of MAX_TIMEOUTS(=100) with small timeout and half of MAX_TIMEOUTS(=100) with bigger timeout are raised

   **Test Details**

   .. uml::

        box Timeout #LightBlue
        participant Test
        participant TimeoutSystem
        participant CallbackCounter
        participant CallbackCounterWithCheck
        end box
        participant POSIX

 
        group Test execution
        activate Test 
        Test -> TimeoutSystem: create_timeouts([MAX_TIMEOUTS/2], small_timout, CallbackCounter)
        Test -> TimeoutSystem: create_timeouts([MAX_TIMEOUTS/2], big_timout, CallbackCounterWithCheck)
        Test -> POSIX: wait_for_expire_time()

        TimeoutSystem ->CallbackCounter: callback()
        CallbackCounter ->Test: increase_counter()
        TimeoutSystem ->CallbackCounterWithCheck: callback()
        CallbackCounter ->Test: increase_counter2(if_counter_equal_MAX_TIMEOUTS/2)
 
        POSIX -> Test: time_expired()
        Test -> Test : check_counter(MAX_TIMEOUTS / 2)
        Test -> Test : check_counter2(MAX_TIMEOUTS / 2)

.. test_spec:: timeout_enable_in_callback
   :id: TS_COMPONENT_TIMEOUT_ENABLE_CALLBACK_IN_TIMEOUT
   :status: accepted
   :tags: test_req_based, test_equi_class, test_interface
   :tests: SC_STM_TimeOutSystem


   **Test Design**

      | This test installs a timeout callback that installs a timeout itself
      | Expected result: timeout of the callback installed in timeout is raised

   **Test Details**

   .. uml::

        box Timeout #LightBlue
        participant Test
        participant TimeoutSystem
        participant Callback
        participant CallbackCounter
        end box
        participant POSIX

 
        group Test execution
        activate Test 
        Test -> TimeoutSystem: create_timeout(Callback)
        Test -> POSIX: wait_for_exire_time()
        TimeoutSystem-> Callback: callback()
        Callback -> TimeoutSystem: create_timeout(CallbackCounter)
        TimeoutSystem-> CallbackCounter: callback()
        CallbackCounter ->Test: increase_counter()        
 
        POSIX -> Test: time_expired()
        Test -> Test : check_counter(1)

.. test_spec:: multithread
   :id: TS_COMPONENT_TIMEOUT_MULTITHREAD
   :status: accepted
   :tags: test_req_based, test_equi_class, test_interface
   :tests: SC_STM_TimeOutSystem


   **Test Design**

      | This test checks behavior of timeout implementation with MAX_TIMEOUTS_MULTITHREAD(=1000) timeouts raised 
      | in 10 separated threads that are started at one time
      | Expected result: MAX_TIMEOUTS_MULTITHREAD timeout callbacks are called

   **Test Details**

   .. uml::

        box Timeout #LightBlue
        participant Test
        participant Threads
        participant TimeoutSystem
        participant CallbackCounter
        end box
        participant POSIX

 

        group Test execution
        activate Test
        Test -> POSIX: start_threads(10, inactive)
        POSIX -> Threads: start(10 instances)
        Test -> Threads: activate()
        Test -> POSIX: wait_for_expire_time()
        Threads -> TimeoutSystem: create_timeouts([MAX_TIMEOUTS_MULTITHREAD / 10])
        TimeoutSystem ->CallbackCounter: callback()
        CallbackCounter ->Test: increase_counter()
        POSIX -> Test: time_expired()
        Test -> Test : check_counter(MAX_TIMEOUTS_MULTITHREAD)
