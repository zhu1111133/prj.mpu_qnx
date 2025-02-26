**Thread**
=====================================================

Thread Multiplicity
-----------------------------------------------------
The table below shows the multiplicity of threads in NM process.

  +----------------------+---------------------------+------------------+---------------------------------------------------------------------+-----------------------------------------------------------------------------------------+
  | **Module**           | **Class**                 | **Multiplicity** | **Usage**                                                           | **Remarks**                                                                             |
  +======================+===========================+==================+=====================================================================+=========================================================================================+
  | ara::com             | N/A                       | N                |                                                                     | | N depends on the number of NM handles.                                                |
  |                      |                           |                  |                                                                     | | NM uses the same number of Service Skeletons (for NetworkState) as NM handles.        |
  |                      |                           |                  |                                                                     | | This Service Skeleton is created with kEvent mode.                                    |
  |                      |                           |                  |                                                                     | | How many threads Service Skeleton uses depends on the implementation of ara::com.     |
  +----------------------+---------------------------+------------------+---------------------------------------------------------------------+-----------------------------------------------------------------------------------------+
  | main                 | N/A                       | 1                | Main thread of NM.                                                  |                                                                                         |
  +----------------------+---------------------------+------------------+---------------------------------------------------------------------+-----------------------------------------------------------------------------------------+
  | udp                  | CUdpServer                | 1                | Used for receiving NM Messages.                                     | | One thread is created for each receive socket.                                        |
  |                      |                           |                  |                                                                     | | As the number of channels increases, the number of threads increases one by one.      |
  |                      +---------------------------+------------------+---------------------------------------------------------------------+-----------------------------------------------------------------------------------------+
  |                      | CUdpClient                | 1                | Used for sending NM Messages.                                       | | One thread is created for each send socket.                                           |
  |                      |                           |                  |                                                                     | | As the number of channels increases, the number of threads increases one by one.      |
  +----------------------+---------------------------+------------------+---------------------------------------------------------------------+-----------------------------------------------------------------------------------------+
  | network_management   | CNmMain                   | 1                | Main loop thread of NM.                                             |                                                                                         |
  |                      +---------------------------+------------------+---------------------------------------------------------------------+-----------------------------------------------------------------------------------------+
  |                      | CNmTimer                  | 1                | Used for executing timer and invoking timer callbacks.              |                                                                                         |
  |                      +---------------------------+------------------+---------------------------------------------------------------------+-----------------------------------------------------------------------------------------+
  |                      | CImmediateNmMessageSender | 0 or 1           | Used for sending immediate NM message.                              | | One thread is created for each channel with nmImmediateNmTransmissions > 0.           |
  |                      |                           |                  |                                                                     | | As the number of channels with nmImmediateNmTransmissions > 0 increases,              |
  |                      |                           |                  |                                                                     | | the number of threads increases one by one.                                           |
  +----------------------+---------------------------+------------------+---------------------------------------------------------------------+-----------------------------------------------------------------------------------------+
  | logging              | CLogManager               | 2                | Used for log output.                                                |                                                                                         |
  +----------------------+---------------------------+------------------+---------------------------------------------------------------------+-----------------------------------------------------------------------------------------+

Exclusive Control
--------------------------------
Exclusive control between threads is done using mutexes.

Mutex Objects
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

+----------------------------+-------------------------------+-------------------------------------------------------------------------------------------------------------------------------------+
| Mutex object scope         | Mutex object                  | Description                                                                                                                         |
+----------------------------+-------------------------------+-------------------------------------------------------------------------------------------------------------------------------------+
| Grobal                     | s_serviceInterfaceUpdateMutex | | Used to provide exclusive access to state machines between ara::com thread (get or set NetworkRequestedState/NetworkCurrentState) |
|                            |                               | | and CNmMain thread (return or apply NetworkRequestedState/NetworkCurrentState).                                                   |
+----------------------------+-------------------------------+-------------------------------------------------------------------------------------------------------------------------------------+
| Grobal                     | s_sentCallbackMutex           | | Used to provide exclusive access to state machines between CUdpClient thread (set NM message sent flag of state machines)         |
|                            |                               | | and CNmMain thread (apply NM message sent flag to state machines).                                                                |
+----------------------------+-------------------------------+-------------------------------------------------------------------------------------------------------------------------------------+
| Grobal                     | s_receivedCallbackMutex       | | Used to provide exclusive access to state machines between CUdpServer thread (set NM message received flag of state machines)     |
|                            |                               | | and CNmMain thread (apply NM message received flag to state machines).                                                            |
+----------------------------+-------------------------------+-------------------------------------------------------------------------------------------------------------------------------------+
| Grobal                     | s_sendBufferMutex             | | Used to provide exclusive access to NM message buffer between CUdpClient thread (read from the buffer)                            |
|                            |                               | | and CNmMain thread (write to the buffer).                                                                                         |
+----------------------------+-------------------------------+-------------------------------------------------------------------------------------------------------------------------------------+
| Grobal                     | s_timerUpdateMutex            | | Used to provide exclusive access to CNmTimer between CNmMain thread (start and stop the timer)                                    |
|                            |                               | | and CNmTimer thread (call the timeout callback)                                                                                   |
+----------------------------+-------------------------------+-------------------------------------------------------------------------------------------------------------------------------------+
| CImmediateNmMessageSender  | m_requestMutex                | | Used to provide exclusive access to CImmediateNmMessageSender between CNmMain thread (request to send immediate NM messages)      |
|                            |                               | | and CImmediateNmMessageSender thread (detect requests to send immediate NM messages and execute send process via CUdpClient))     |
+----------------------------+-------------------------------+-------------------------------------------------------------------------------------------------------------------------------------+
| CUdpClient                 | m_requestMutex                | | Used to provide exclusive access to CUdpClient between CNmMain thread (request to send NM messages)                               |
|                            |                               | | and CImmediateNmMessageSender thread (request to send immediate NM messages)                                                      |
|                            |                               | | and CUdpClient thread (detect requests to send NM messages and execute send process)                                              |
+----------------------------+-------------------------------+-------------------------------------------------------------------------------------------------------------------------------------+

