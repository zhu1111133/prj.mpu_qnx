**************
Semaphore
**************

.. sw_comp:: Semaphore
    :id: SC_STM_Semaphore
    :status: accepted

    This component is used to implement semaphores that are needed for inter thread communication.

.. des_dec:: Semaphore implementation
    :id: DD_SEMAPHORE
    :status: accepted
    :relates_to:  SC_STM_Semaphore

        **Alternative timeout strategies**

            **synchronization using std::mutex**
                Use std::mutex to establish synchronization

                .. uml::

                    participant Std_Mutex
                    actor Application1
                    actor Application2
                    activate Application1
                    activate Application2
                    Application1 -> Std_Mutex : lock
                    deactivate Application1
                    Application2 -> Std_Mutex : unlock
                    Std_Mutex -> Application1 : continue
                    activate Application1

            **synchronization using std::conditional**
                Use std::conditional to establish synchronization

                .. uml::

                    participant Std_Conditional
                    actor Application1
                    actor Application2
                    activate Application1
                    activate Application2
                    Application1 -> Std_Conditional : wait
                    deactivate Application1
                    Application2 -> Std_Conditional : notify
                    Std_Conditional -> Application1 : continue
                    activate Application1


            **synchronization using semaphore**
                Use new implemented semaphore to establish synchronization

                .. uml::

                    actor Application1
                    actor Application2
                    participant Semaphore
                    participant Std_Conditional
                    participant Std_Mutex
                    activate Application1
                    activate Application2
                    Application1 -> Semaphore : acquire
                    Semaphore -> Std_Mutex : lock
                    Semaphore -> Std_Conditional : wait(Std_Mutex) (unlocks Std_Mutex)
                    deactivate Application1
                    Application2 -> Std_Mutex : lock
                    Semaphore -> Std_Conditional : notify
                    activate Application1
                    Std_Conditional -> Application1 : wake up
                    Application1 -> Std_Mutex : unlock
                    Semaphore -> Std_Mutex : lock
                    Semaphore -> Semaphore : check semaphore taken
                    Semaphore -> Std_Mutex : unlock
                    Semaphore -> Application1 : continue

            **Decision**

                synchronization using semaphore

            **Reason for the decision**

                    **synchronization using std::mutex** does not work because mutex unlock from different thread has an undefined behavior.

                    **synchronization using std::conditional** a mutex must be added like described in **synchronization using semaphore**.
                    This is not reusable and is more difficult to test because it is not in separated context.
