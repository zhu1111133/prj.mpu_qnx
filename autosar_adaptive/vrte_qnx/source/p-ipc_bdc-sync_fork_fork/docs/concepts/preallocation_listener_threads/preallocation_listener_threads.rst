Concept: Preallocation of listener threads
******************************************

Introduction
============
In the dynamic case, PIPC creates and starts listener threads for each new communication partner:
 - in PIPC Daemon, whenever a new process connects to it
 - in clients Runtime, whenever a new connection between processes is made

The creation of threads includes a dynamic resource allocation, and it might happen after kRunning. In order to avoid this, the threads can be preallocated at startup.


Preallocation of listener threads in PIPC Daemon
================================================
At the startup of the Daemon, it is possible to start the listener threads for all the entries in the ProcRegistry, because the proc entries are already initialized and the sd sockets are created.
Taking into consideration the big number of threads to be created, in order to save memory, the thread stack size will be set to 16 KB (can be increased later in case is not sufficient).


Preallocation of listener threads in clients Runtime
====================================================
In the Runtime, we don't know from the startup which will be the communication parteners of the process, so a static size thread pool will be needed.
The threads from the pool will be created at startup , and they will wait on a semaphore until they are put to listen to a specific socket. They will contain an internal state, to know which are available and which are busy.

When a new connection is added:
 - an available thread from the pool will be taken
 - the status of that thread will be set to busy
 - the thread will receive the socket to listen on
 - thread will be signaled to start listening

The number of threads to be allocated
=====================================
The number of threads needs to be in sync with the number of supported processes because they are in a one-to-one relationship.

| Number of threads in PIPC Daemon shall be equal with ``PIPC_MAX_DAEMON_NODES``.
| Number of threads in Runtime client shall be equal with ``PIPC_MAX_PROC_CONNECTIONS``.


Toggle mechanism and test strategy
==================================
The toggle mechanism controls the allocation strategy of the threads, to be preallocated or created dynamically.

In PIPC Daemon:
 - in case the preallocation is ON, the listener threads will be started at the startup of the daemon
 - in case the preallocation is OFF, listener threads will be started at new connection requests

In Runtime Client:
 - in case the preallocation is ON, the threads from the pool will be started at runtime startup. From the pool we will get already running threads
 - in case the preallocation is OFF, the threads will start on-demand, when they are taken from the thread pool

The toggle mechanism will be controlled using an environment variable.