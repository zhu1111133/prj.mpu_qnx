# DLT QNX Timer

Back to [README.md](../../README.md)

## Executive Summary

The DLT Daemon is a central component. It has to check the incoming events every
specified period of time using the poll() mechanism. To do so, the timer file
descriptor is used to generate the interval time. The Linux system has a
timerfd_create function for this purpose. However, QNX based system does not
support the timer file descriptor. In order to support this kind of timer in
QNX, the new threads are proposed and implemented. These procedures can be
enabled/disabled to operate in QNX/Linux at the compiling stage.

## Scope

This document is written to explain the design and can be found under ADIT server.

## Design Considerations

The following points are considered for the design of DLT QNX timer:

**Reusability**

The existing implementation of the DLT shall be reused with minor modification
and adaptation of the existing DLT design.

## Design

![DLT QNX timer](images/qnx_timer/dlt_qnx_timer.png "DLT QNX timer")

The main idea is that using a thread to trigger one end of the pipe at a
specified period, while the other end will be polled via poll() function to
detect the incoming event. To be more specific, the following explains the design:

- In the create_timer_fd() function, a named pipe is created via pipe() call,
returning two file descriptors referring to the ends of the pipe.
- A struct to store the specified timer is proposed.
- A new thread is created which acts as a timer. Its role is waiting for a
specified interval before accessing to the main loop. In this loop, the data
will be written to the write end of the pipe, then waiting for the next cycle
by the specified period.
- Register the read end file descriptor and associated timer ID of the pipe to
DLT daemon.

In the DLT daemon main loop, it waits for events on the
incoming named pipes, via poll() call to the read-end of the registered named pipes.

## Using

To create a new timer in DLT daemon, the create_timer_fd() function should be
called with the proper input parameters, before entering to the main loop.

This function can be called multiple times to create many independent events.