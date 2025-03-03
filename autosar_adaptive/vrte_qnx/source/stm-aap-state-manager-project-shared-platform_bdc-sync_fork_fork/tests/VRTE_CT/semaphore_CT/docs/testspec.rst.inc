.. test_spec:: acquire_without_timeout
   :id: TS_COMPONENT_SEMAPHORE_ACQUIRE
   :status: accepted
   :tags: test_req_based, test_equi_class, test_interface
   :tests: SC_STM_Semaphore, 
           SWS_SM_EXT_00080


   **Test Design**

      | This test checks if the test thread can be blocked with the semaphore until a release thread releases it.
      | To check that the test thread is waiting is done by a counter.
      | Expected result: counter is set to 1 when test acquire semaphore finished

   **Test Details**

   .. uml::

        box Semaphore #LightBlue
        participant Test
        participant Semaphore
        participant ReleaseSemaphoreThread
        end box
        participant POSIX

        group Test execution
        activate Test
        Test -> Test : set_counter(0)
        Test -> POSIX: create_thread([1])        
        POSIX-> ReleaseSemaphoreThread
        activate ReleaseSemaphoreThread
        Test -> Semaphore: acquire()
        deactivate Test
        ReleaseSemaphoreThread -> POSIX : msleep(100ms)
        deactivate ReleaseSemaphoreThread        
        POSIX -> ReleaseSemaphoreThread :return from sleep
        activate ReleaseSemaphoreThread
        ReleaseSemaphoreThread -> ReleaseSemaphoreThread : increment_counter()
        ReleaseSemaphoreThread -> Semaphore: release
        deactivate ReleaseSemaphoreThread
        activate Test
        Test -> Test : check_counter(1)

.. test_spec:: acquire_with_timeout
   :id: TS_COMPONENT_SEMAPHORE_ACQUIRE_WITH_TIMEOUT
   :status: accepted
   :tags: test_req_based, test_equi_class, test_interface
   :tests: SC_STM_Semaphore, 
           SWS_SM_EXT_00080

   **Test Design**

      | This test checks if the test thread can be blocked with the semaphore until a release thread releases it.
      | This will be tried two times with a timeout that is too short for the first call, but succeeds for second call.
      | To check that the test thread is waiting is done by a counter.
      | Expected result: counter is set to 0 if acquire runs into timeout and counter is set to 1 when test acquire semaphore finished

   **Test Details**

   .. uml::

        box Semaphore #LightBlue
        participant Test
        participant Semaphore
        participant ReleaseSemaphoreThread
        end box
        participant POSIX

        group Test execution
        activate Test
        Test -> Test : set_counter(0)
        Test -> POSIX: create_thread([1])        
        POSIX-> ReleaseSemaphoreThread
        activate ReleaseSemaphoreThread
        ReleaseSemaphoreThread -> POSIX : msleep(100ms)
        deactivate ReleaseSemaphoreThread        
        Test -> Semaphore: acquire(50ms)
        deactivate Test
        Semaphore -> Test : acquire fails
        activate Test
        Test -> Semaphore: acquire(100ms)        
        deactivate Test
        POSIX -> ReleaseSemaphoreThread :return from sleep
        activate ReleaseSemaphoreThread
        ReleaseSemaphoreThread -> ReleaseSemaphoreThread : increment_counter()
        ReleaseSemaphoreThread -> Semaphore: release
        deactivate ReleaseSemaphoreThread
        Semaphore -> Test : acquire succeeds
        activate Test
        Test -> Test : check_counter(1)

.. test_spec:: acquire_with_timeout_multiple_release_threads
   :id: TS_COMPONENT_SEMAPHORE_ACQUIRE_WITH_MULTIPLE_RELEASE_THREADS
   :status: accepted
   :tags: test_req_based, test_equi_class, test_interface
   :tests: SC_STM_Semaphore, 
           SWS_SM_EXT_00080

   **Test Design**

      | This test checks if the test thread can be blocked five times with the semaphore until five release thread releases it.
      | To check that the test thread is waiting is done by a counter.
      | Expected result: counter is set to 5 when test acquire semaphore finished

   **Test Details**

   .. uml::

        box Semaphore #LightBlue
        participant Test
        participant Semaphore
        participant ReleaseSemaphoreThread
        end box
        participant POSIX

        group Test execution
        activate Test
        Test -> Test : set_counter(0)
        Test -> POSIX: create_thread([5])        
        POSIX -> ReleaseSemaphoreThread : (5 times) 
        activate ReleaseSemaphoreThread
        ReleaseSemaphoreThread -> POSIX : msleep(100ms) (5 times)
        deactivate ReleaseSemaphoreThread    
        Test -> Semaphore: acquire(150ms) (5 times)
        deactivate Test
        POSIX -> ReleaseSemaphoreThread :return from sleep (5 times)
        activate ReleaseSemaphoreThread
        ReleaseSemaphoreThread -> ReleaseSemaphoreThread : increment_counter() (5 times)
        ReleaseSemaphoreThread -> Semaphore: release (5 times)
        deactivate ReleaseSemaphoreThread
        Semaphore -> Test : acquire succeeds (5 times)
        activate Test
        Test -> Test : check_counter(5)


.. test_spec:: multiple_threads_acquire_one_release
   :id: TS_COMPONENT_SEMAPHORE_RELEASE_WITH_MULTIPLE_ACQUIRE_THREADS
   :status: accepted
   :tags: test_req_based, test_equi_class, test_interface
   :tests: SC_STM_Semaphore, 
           SWS_SM_EXT_00080

   **Test Design**

      | This test checks if the test thread can block five threads that try to acquire a semaphore.
      | To check that the test thread is waiting is done by a counter.
      | Expected result: counter is set to 5 when test acquire semaphore finished

   **Test Details**

   .. uml::

        box Semaphore #LightBlue
        participant Test
        participant Semaphore
        participant AcquireSemaphoreThread
        end box
        participant POSIX

        group Test execution
        activate Test
        Test -> Test : set_counter(0)
        Test -> POSIX: create_thread([5])        
        POSIX -> AcquireSemaphoreThread : (5 times) 
        activate AcquireSemaphoreThread
        AcquireSemaphoreThread -> Semaphore : acquire (5 times)
        deactivate AcquireSemaphoreThread    
        Test -> Semaphore: release() (5 times)
        Semaphore -> AcquireSemaphoreThread :return from acquire (5 times)
        activate AcquireSemaphoreThread
        AcquireSemaphoreThread -> AcquireSemaphoreThread : increment_counter() (5 times)
        deactivate AcquireSemaphoreThread
        Test -> ReleaseSemaphoreThread : join
        Test -> Test : check_counter(5)

.. test_spec:: acquire_with_timeout_multiple_release_threads_with_disturber
   :id: TS_COMPONENT_SEMAPHORE_ACQUIRE_WITH_MULTIPLE_RELEASE_THREADS_WITH_DISTURBER
   :status: accepted
   :tags: test_req_based, test_equi_class, test_interface
   :tests: SC_STM_Semaphore, 
           SWS_SM_EXT_00080

   **Test Design**

      | This test checks if the test thread can be blocked five times with the semaphore until five release thread releases it.
      | To check that the test thread is waiting is done by a counter.
      | The timeout value for acquire must be bigger than the sleep in the release threads because of disturbing.
      | Additionally all threads are disturbed by a disturber thread.
      | Expected result: counter is set to 5 when test acquire semaphore finished

   **Test Details**

   .. uml::

        box Semaphore #LightBlue
        participant Test
        participant Semaphore
        participant ReleaseSemaphoreThread
        participant disturber
        end box
        participant POSIX

        group Test execution
        activate Test
        Test -> Test : set_counter(0)
        Test -> POSIX: create_thread([5])        
        POSIX -> ReleaseSemaphoreThread : (5 times) 
        activate ReleaseSemaphoreThread
        Test -> POSIX: create_thread()
        POSIX -> disturber
        activate disturber
        disturber -> Semaphore : notify_all(conditional of Semaphore) (endless)        
        ReleaseSemaphoreThread -> POSIX : msleep(100ms) (5 times)
        deactivate ReleaseSemaphoreThread    
        Test -> Semaphore: acquire(150ms) (5 times)
        deactivate Test
        POSIX -> ReleaseSemaphoreThread :return from sleep (5 times)
        activate ReleaseSemaphoreThread
        ReleaseSemaphoreThread -> ReleaseSemaphoreThread : increment_counter() (5 times)
        ReleaseSemaphoreThread -> Semaphore: release (5 times)
        deactivate ReleaseSemaphoreThread
        Semaphore -> Test : acquire succeeds (5 times)
        activate Test
        Test -> Test : check_counter(5)

.. test_spec:: multiple_threads_acquire_one_release_with_disturber
   :id: TS_COMPONENT_SEMAPHORE_RELEASE_WITH_MULTIPLE_ACQUIRE_THREADS_WITH_DISTURBER
   :status: accepted
   :tags: test_req_based, test_equi_class, test_interface
   :tests: SC_STM_Semaphore, 
           SWS_SM_EXT_00080

   **Test Design**

      | This test checks if the test thread can block five threads that try to acquire a semaphore.
      | To check that the test thread is waiting is done by a counter.
      | Additionally all threads are disturbed by a disturber thread.
      | Expected result: counter is set to 5 when test acquire semaphore finished

   **Test Details**

   .. uml::

        box Semaphore #LightBlue
        participant Test
        participant Semaphore
        participant AcquireSemaphoreThread
        participant disturber
        end box
        participant POSIX

        group Test execution
        activate Test
        Test -> Test : set_counter(0)
        Test -> POSIX: create_thread([5])        
        POSIX -> AcquireSemaphoreThread : (5 times) 
        activate AcquireSemaphoreThread
        Test -> POSIX: create_thread()
        POSIX -> disturber
        activate disturber
        disturber -> Semaphore : notify_all(conditional of Semaphore) (endless)        
        Test -> POSIX : msleep(50ms)
        deactivate Test    
        POSIX -> Test :return from sleep
        activate Test
        Test -> Test : check_counter(0)
        AcquireSemaphoreThread -> Semaphore : acquire (5 times)
        deactivate AcquireSemaphoreThread    
        Test -> Semaphore: release() (5 times)
        Semaphore -> AcquireSemaphoreThread :return from acquire (5 times)
        activate AcquireSemaphoreThread
        AcquireSemaphoreThread -> AcquireSemaphoreThread : increment_counter() (5 times)
        deactivate AcquireSemaphoreThread
        Test -> ReleaseSemaphoreThread : join
        Test -> Test : check_counter(5)
