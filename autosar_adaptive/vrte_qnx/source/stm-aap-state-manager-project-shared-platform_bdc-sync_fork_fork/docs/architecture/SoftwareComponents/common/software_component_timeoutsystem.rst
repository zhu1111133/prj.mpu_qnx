**************
TimeOutSystem
**************

.. sw_comp:: TimeOutSystem
    :id: SC_STM_TimeOutSystem
    :status: accepted
    
    This component is used to handle timeouts using only one **timeout thread**. 
    
    | Registering new timer(s) with callback functions, aborting unvalid timers and sorting them into their elapsing time(s) is also managed by this component. 

.. des_dec:: Timeout implementation
    :id: DD_TIMEOUT
    :status: accepted
    :relates_to:  SC_STM_TimeOutSystem

        Timeouts are used to install callbacks if a certain time expires.
        
        **Alternative timeout strategies**

            **one thread per timeout**
            
                For each timeout a thread is established that waits interruptable for the given timeout.
                If it is not interrupted by aborting the timeout, the timeout callback is called.
                In both cases the thread will be terminated.

                .. uml::

                    participant Posix
                    actor Application1
                    actor Application2
                    Application1 -> Timeout : create timeout
                    Timeout -> Posix : create thread
                    Posix -> TimeoutThread1 : create
                    Application1 -> Timeout : create timeout
                    Timeout -> Posix : create thread
                    Posix -> TimeoutThread2 : create
                    TimeoutThread1 -> Application1 : call callback
                    TimeoutThread2 -> Application2 : call callback
                
            **one global timeout thread**
            
                The global timeout thread is started at the beginning of the process.
                Each timeout that is established will be inserted into a global list of timeout callbacks that is handled by the global thread.

                .. uml::

                    participant Posix
                    actor Application1
                    actor Application2
                    participant TimeoutThread
                    Posix -> TimeoutThread : create
                    Application1 -> TimeoutThread : add timeout callback
                    Application2 -> TimeoutThread : add timeout callback
                    TimeoutThread -> Application1 : call callback
                    TimeoutThread -> Application2 : call callback

                
            **Decision**
            
                one global timeout thread
            
            **Reason for the decision**
            
                The **one thread per timeout** approach has two disadvantages.

                The first disadvantage is that for each timeout a thread will be created. That makes a complete upper limits of used threads in the application impossible.

                The second disadvantage is that each creation of a thread does imply allocation of memory of the heap which is forbidden because of ASIL constrains. This allocation cannot be mapped to a safe memory allocator.
                
                The **one global timeout thread** solution used also a small memory for each timeout registration. But this can be handled by a safe memory allocator.
