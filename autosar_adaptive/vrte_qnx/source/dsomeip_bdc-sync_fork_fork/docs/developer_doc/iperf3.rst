******
Iperf3
******

Iperf3 is an open-source network performance testing tool that allows you to measure the bandwidth and various network parameters between one server and one client.

Iperf3 usedfull options
========================

General options
****************
    * -i : Sets the interval time in seconds between periodic bandwidth, jitter, and loss reports.
    * -l : The length of buffers to read or write.Default is 8 KB for TCP, 1470 bytes for UDP.
    * -p : The server port for the server to listen on and the client to connect to. Default is 5001, the same as Tcp.
    * -u : Use UDP rather than TCP.
    * -s : Run iPerf in server mode.
    * -V : More detailed output than before (verbose).
    * -J : Output in JSON format.
    * --logfile : Send output to a log file.

Client specific options
************************
    * -b : The UDP bandwidth to send at, in bits/sec. This implies the -u option. Default is 1 Mbit/sec.
    * -c : Run iPerf in client mode, connecting to an iPerf server running on host.
    * -n : The number of buffers to transmit.
    * -t : The time in seconds to transmit for. Default is 10 seconds.
    * -w : Sets the socket buffer sizes to the specified value.
    * --get-server-output : Get the output from the server.

Iperf3 socket options for UDP
==============================

* `setsockopt(s, IPPROTO_IP, IP_TOS, &opt, sizeof(opt)) <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/iperf_api.c#L4447C17-L4447C74>`_ : This function is used to set **IP_TOS**, socket option which is the specific option being set, which corresponds to the Type of Service field in the IP header.

* `setsockopt(sp->socket, IPPROTO_IP, IP_MTU_DISCOVER, &opt, sizeof(opt)) <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/iperf_api.c#L4487C13-L4487C88>`_ : This function is used to set **IP_MTU_DISCOVER**, socket option which configure the Maximum Transmission Unit (MTU) discovery behavior for IP packets. The MTU is the largest size of an IP packet that can be transmitted over a network without fragmentation. 

* `setsockopt(s, SOL_SOCKET, SO_RCVBUF, &opt, sizeof(opt)) <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/iperf_udp.c#L303C13-L303C68>`_ : This function is used to set **SO_REVBUF**, socket option is used to set the receive buffer size for a socket. It controls the size of the buffer used by the operating system to temporarily store incoming data before it is read by the application.

* `setsockopt(s, SOL_SOCKET, SO_SNDBUF, &opt, sizeof(opt)) <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/iperf_udp.c#L307C13-L307C73>`_ : This function is used to set **SO_SNDBUF**, socket option is used to set the send buffer size for a socket. It controls the size of the buffer used by the operating system to temporarily store outgoing data before it is transmitted over the network.

* `setsockopt(s, SOL_SOCKET, SO_MAX_PACING_RATE, &fqrate, sizeof(fqrate) <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/iperf_udp.c#L445C10-L445C79>`_ : This function is used to set **SO_MAX_PACING_RATE**, socket option is used to control the maximum rate at which packets are sent from a socket.

* `setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, (struct timeval *)&tv, sizeof(struct timeval)) <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/iperf_udp.c#L583C5-L583C91>`_ : This function is used to set **SO_RCVTIMEO**,  socket option is used to set a receive (read) timeout for a socket. This option is typically used to specify the maximum amount of time the socket will wait to receive data before timing out.

* `setsockopt(s, SOL_SOCKET, SO_BINDTODEVICE, bind_dev, IFNAMSIZ) <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/net.c#L161C12-L162C43>`_ : This function is used to set **SO_BINDTODEVICE**, socket option is used to bind a socket to a specific network interface on the host. When a socket is bound to a network interface using this option, it will only send and receive data on that interface.

* `setsockopt(s, SOL_SOCKET, SO_REUSEADDR, (char *) &opt, sizeof(opt)) <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/net.c#L313C9-L314C32>`_ : This function is used to set **SO_REUSEADDR**, socket option is used to allow multiple sockets to bind to the same local address (IP address and port number) without raising an "Address already in use" error.


Explanation of used functions for relevant files
=================================================

In this section all functions from relevant files for comparing between iperf3 with someip will be taken one by one to be explained to have at least a short overview

iperf3_udp.c
*************

`iperf_udp_recv <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/iperf_udp.c#L69C5-L69C5>`_
-----------------------------------------------------------------------------------------------------------------------------

* Purpose

    #. This function is responsible for receiving UDP data.

* Parameters

    #. **struct iperf_stream *sp**: A pointer to an iperf_stream structure representing the stream.

* Description

    #. It reads UDP data from the socket into the **sp->buffer**.
    #. It checks for errors in the read operation or if nothing was read due to EAGAIN.
    #. If the test is in the running state, it processes the received data, including packet sequencing, loss detection, and jitter measurement.
    #. If it's the first packet received, it marks it as such.
    #. It updates counters for received bytes and detects out-of-order packets.
    #. It computes jitter based on the difference in packet transit times.
    #. It returns the number of bytes read.

`iperf_udp_send <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/iperf_udp.c#L213>`_
----------------------------------------------------------------------------------------------------------------------

* Purpose

    #. This function is responsible for sending UDP data.

* Parameters

    #. **struct iperf_stream *sp**: A pointer to an iperf_stream structure representing the stream.

* Description

    #. It constructs and sends a UDP packet containing a timestamp and a packet count.
    #. It updates counters for the bytes sent and the packet count.
    #. It returns the number of bytes sent.

`iperf_udp_buffercheck <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/iperf_udp.c#L290C1-L290C22>`_
---------------------------------------------------------------------------------------------------------------------------------------

* Purpose

    #. This function checks and sets socket buffer sizes for UDP.

* Parameters

    #. **struct iperf_test *test**: A pointer to the struct iperf_test object, representing the test configuration.
    #. **int s**:  Integer used as socket descriptor

* Description

    #. It checks if the socket buffer size is appropriate, and if not, it may set it to a larger value.
    #. It verifies that the buffer sizes are not smaller than the data block size.
    #. It returns 0 if there is no error, -1 if there is an error, and 1 if the socket buffers may be too small.

`iperf_udp_accept <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/iperf_udp.c#L383>`_
------------------------------------------------------------------------------------------------------------------------

* Purpose

    #. This function simulates accepting a new UDP "connection" (UDP is connectionless).

* Parameters

    #. **struct iperf_test *test**: A pointer to the struct iperf_test object, representing the test configuration.

* Description

    #. It accepts a new UDP connection by receiving a packet from the client.
    #. It establishes a new socket to handle data transfers.
    #. It also checks and sets socket buffer sizes.
    #. Create a new "listening" socket to replace if needed the one we were using before.
    #. It returns the new socket or an error code if there's an issue.

`iperf_udp_listen <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/iperf_udp.c#L491>`_
------------------------------------------------------------------------------------------------------------------------

* Purpose

    #. This function starts a listener for UDP stream connections.

* Parameters

    #. **struct iperf_test *test**: A pointer to the struct iperf_test object, representing the test configuration.

* Description

    #. It creates a socket for listening to incoming UDP connections.
    #. It returns the listening socket, which can be used to accept UDP connections.

`iperf_udp_connect <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/iperf_udp.c#L513>`_
-------------------------------------------------------------------------------------------------------------------------

* Purpose

    #. This function simulates "connecting" to a UDP stream listener.

* Parameters

    #. **struct iperf_test *test**: A pointer to the struct iperf_test object, representing the test configuration.

* Description

    #. It creates and binds a local socket.
    #. It checks and sets socket buffer sizes.
    #. It writes a UDP datagram to the server to establish a connection.
    #. It waits for the server to reply with an "accept" response.
    #. It returns the connected socket or an error code if there's an issue.

`iperf_udp_init <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/iperf_udp.c#L632C6-L632C6>`_
-------------------------------------------------------------------------------------------------------------------------------

* Purpose

    #. This function initializes UDP streams during the **TEST_START** phase.

* Parameters

    #. **struct iperf_test *test**: A pointer to the struct iperf_test object, representing the test configuration.

* Description

    #. This is intended to initialize UDP streams for testing, and it may perform additional configuration or setup.
    #. In the code provided, it doesn't contain specific functionality but is part of the iperf framework.


iperf3_client_api.c
********************

`iperf_create_streams <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/iperf_client_api.c#L55>`_
----------------------------------------------------------------------------------------------------------------------------------

* Purpose

    #. This function is responsible for creating data streams for the client in an iperf test. It establishes socket connections to the server to facilitate data transmission.

* Parameters

    #. **struct iperf_stream *sp**: A pointer to an iperf_stream structure representing the stream.
    #. **int sender**: An integer flag to identify whether the client is the sender.

* Description

    #. Loops over the desired number of streams, typically set by the user.
    #. For each stream, it creates a new socket connection with the server.
    #. Handles port binding for each stream, allowing multiple streams to have different source ports.
    #. Manages congestion control settings if TCP is being used.
    #. Sets up read and write file descriptor sets for socket polling to manage data transmission.
    #. Calls a callback function when a new stream is created.

Timer Callback Functions (`test_timer_proc <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/iperf_client_api.c#L137C1-L137C1>`_, `client_stats_timer_proc <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/iperf_client_api.c#L146C1-L146C1>`_, `client_reporter_timer_proc <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/iperf_client_api.c#L157>`_)
------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

* Purpose

    #. These timer callback functions are used to manage different aspects of the Iperf test.

* Parameters

    #. **TimerClientData client_data**: TimerClientData structure, which holds a pointer to the struct iperf_test object (test).
    #. **struct iperf_time *nowP**: A pointer to a **struct iperf_time** object representing the current time.

* Description

    #. **test_timer_proc** is called when the test timer (for controlling the test duration) expires. It sets the test state to done.
    #. **client_stats_timer_proc** is called periodically to gather and report statistics.
    #. **client_reporter_timer_proc** is called periodically for reporting results.
    #. These functions use *the timer library* to manage timers within the test.

Timer Management Functions (`create_client_timers <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/iperf_client_api.c#L168>`_ and `create_client_omit_timer <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/iperf_client_api.c#L229>`_)
-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

* Purpose

    #. These functions are responsible for creating and initializing timers for various aspects of the test.

* Parameters

    #. **struct iperf_test *test**: A pointer to the struct iperf_test object, representing the test configuration.

* Description

    #. **create_client_timers** sets up the test timer, statistics timer, and reporter timer for controlling test duration and reporting results at specified intervals.
    #. **create_client_omit_timer** sets up the omit timer if the client is configured to omit initial results. This is used to reset statistics after an initial period.

`iperf_handle_message_client <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/iperf_client_api.c#L259>`_
------------------------------------------------------------------------------------------------------------------------------------------

* Purpose

    #. This function handles messages from the server during the test. It controls the state of the test and reacts to messages received from the server.

* Parameters

    #. **struct iperf_test *test**: A pointer to the struct iperf_test object, representing the test configuration.

* Description

    #. Reads control messages from the server over the control connection.
    #. Updates the test state based on the received messages, including the start, progress, and completion of the test.
    #. Sets error status if issues occur during message handling.

`iperf_connect <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/iperf_client_api.c#L363>`_
----------------------------------------------------------------------------------------------------------------------------

* Purpose

    #. This function establishes the control connection with the server, initializes socket options, and sends a control message to the server.

* Parameters

    #. **struct iperf_test *test**: A pointer to the struct iperf_test object, representing the test configuration.

* Description

    #. Creates and connects the control channel with the server.
    #. Sets various socket options like TCP_NODELAY for control messages to minimize latency..
    #. Optionally sets TCP_USER_TIMEOUT if supported.
    #. Sends a control message to the server with a cookie.
    #. Manages file descriptor sets for socket polling.

`iperf_client_end <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/iperf_client_api.c#L479>`_
-------------------------------------------------------------------------------------------------------------------------------

* Purpose

    #. This function is responsible for cleaning up resources at the end of the client-side Iperf test.

* Parameters

    #. **struct iperf_test *test**: A pointer to the struct iperf_test object, representing the test configuration.

* Description

    #. Closes all open stream sockets used for data transmission.
    #. Reports final statistics, which may include bandwidth, jitter, and packet loss.
    #. Closes the control socket used for communication with the server.


`iperf_run_client <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/iperf_client_api.c#L511>`_
-------------------------------------------------------------------------------------------------------------------------------

* Purpose

    #. The main function that runs the client-side portion of the Iperf test. It manages the entire test lifecycle.

* Parameters

    #. **struct iperf_test *test**: A pointer to the struct iperf_test object, representing the test configuration.

* Description

    #. Manages the test lifecycle, including setting up connections, running data streams, collecting statistics, and ending the test.
    #. Handles test initialization, data transmission, statistics collection, and termination.
    #. Uses non-blocking sockets for some tests and manages timeouts, stream setup, and test state transitions.

iperf_server_api.c
********************

`iperf_server_listen <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/iperf_server_api.c#L70>`_
---------------------------------------------------------------------------------------------------------------------------------

* Purpose

    #. Sets up the server socket for incoming client connections.
    #. Prepares for listening and communication with clients.

* Parameters

    #. **struct iperf_test *test**: A pointer to the struct iperf_test object, representing the test configuration.

* Description

    #. Creates a server socket.
    #. Binds it to a specific address and port.
    #. Starts listening for incoming client connections.


`iperf_accept <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/iperf_server_api.c#L110>`_
---------------------------------------------------------------------------------------------------------------------------

* Purpose

    #. Handles incoming client connection requests and either accepts or denies them.

* Parameters

    #. **struct iperf_test *test**: A pointer to the struct iperf_test object, representing the test configuration.

* Description

    #. Accepts incoming client connections if the server is ready.
    #. Optionally sets TCP_USER_TIMEOUT if supported.
    #. Denies connections with an "ACCESS_DENIED" message if the server is not ready or during an ongoing test.

`iperf_handle_message_server <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/iperf_server_api.c#L187>`_
------------------------------------------------------------------------------------------------------------------------------------------

* Purpose

    #. Processes control messages received from the client during the test.

* Parameters

    #. **struct iperf_test *test**: A pointer to the struct iperf_test object, representing the test configuration.

* Description

    #. Handles messages related to test start, end, and other control messages from the client.

`server_timer_proc <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/iperf_server_api.c#L258C6-L258C6>`_
-----------------------------------------------------------------------------------------------------------------------------------------

* Purpose

    #. Callback executed when the test timer expires.

* Parameters

    #. **TimerClientData client_data**: TimerClientData structure, which holds a pointer to the struct iperf_test object (test).
    #. **struct iperf_time *nowP**: A pointer to a **struct iperf_time** object representing the current time.

* Description

    #. Called when the test timer expires, indicating the end of the test.
    #. Responsible for freeing resources, closing sockets, and cleaning up the server state.

`server_stats_timer_proc <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/iperf_server_api.c#L279C1-L279C24>`_
------------------------------------------------------------------------------------------------------------------------------------------------

* Purpose

    #. Callback executed when the stats timer expires.

* Parameters

    #. **TimerClientData client_data**: TimerClientData structure, which holds a pointer to the struct iperf_test object (test).
    #. **struct iperf_time *nowP**: A pointer to a **struct iperf_time** object representing the current time.

* Description

    #. Called periodically to collect and report test statistics during the test.

`server_reporter_timer_proc <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/iperf_server_api.c#L290>`_
-----------------------------------------------------------------------------------------------------------------------------------------

* Purpose

    #. Callback executed when the reporter timer expires.

* Parameters

    #. **TimerClientData client_data**: TimerClientData structure, which holds a pointer to the struct iperf_test object (test).
    #. **struct iperf_time *nowP**: A pointer to a **struct iperf_time** object representing the current time.

* Description

    #. Called periodically to report test results to the user or store them in a log file.


`create_server_timers <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/iperf_server_api.c#L301>`_
-----------------------------------------------------------------------------------------------------------------------------------

* Purpose

    #. Creates various timers used for controlling test execution on the server.

* Parameters

    #. **struct iperf_test *test**: A pointer to the struct iperf_test object, representing the test configuration.

* Description

    #. Sets up timers for managing test duration and other time-related tasks.

`server_omit_timer_proc <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/iperf_server_api.c#L343>`_
-------------------------------------------------------------------------------------------------------------------------------------

* Purpose

    #. Manages the timing of omit intervals during an iperf server test, ensuring that the server waits for the specified omit interval duration before the actual test.

* Parameters

    #. **struct iperf_test *test**: A pointer to the struct iperf_test object, representing the test configuration.

* Description

    #. Initializes a timer to track the start of the omit interval.
    #. Sets the timer interval to the specified omit interval duration.
    #. Waits for the omit interval to expire before starting the actual test.
    #. Ensures precise timing for measuring network performance by excluding setup and connection time impact on results.

`create_server_omit_timer <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/iperf_server_api.c#L361>`_
---------------------------------------------------------------------------------------------------------------------------------------

* Purpose

    #. Creates a timer for handling the "omit" time at the start of the test

* Parameters

    #. **struct iperf_test *test**: A pointer to the struct iperf_test object, representing the test configuration.

* Description

    #. Sets up a timer for the initial "omit" period, during which data is not collected.
    #. It uses *server_omit_timer_proc* function

`cleanup_server <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/iperf_server_api.c#L387>`_
-----------------------------------------------------------------------------------------------------------------------------

* Purpose

    #. Responsible for cleaning up and closing all resources and timers after the test.

* Parameters

    #. **struct iperf_test *test**: A pointer to the struct iperf_test object, representing the test configuration.

* Description

    #. Closes open sockets, cancels timers, and releases resources used by the server.


`iperf_run_server <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/iperf_server_api.c#L440>`_
-------------------------------------------------------------------------------------------------------------------------------

* Purpose

    #. Main function for running the server, handling client connections, and executing the test.

* Parameters

    #. **struct iperf_test *test**: A pointer to the struct iperf_test object, representing the test configuration.

* Description

    #. It Creates a socket using the specified protocol (e.g., TCP or UDP) and binds it to the server's address and port.
    #. It sets the server socket into listening mode to accept incoming connections from iperf clients.
    #. In a loop, the server accepts incoming connections from clients. When a connection is accepted, a new thread or process is typically created to handle that specific client's test.
    #. The server manages concurrent test sessions from multiple clients, tracking test results, and handling client disconnections.
    #. Periodically checks the status of active test threads, monitors test progress, and calculates performance metrics, such as throughput and jitter.
    #. After the specified test duration or when the user stops the server (e.g., by pressing Ctrl+C), the server gracefully terminates all test threads and releases allocated resources.
    #. Generates and reports test results, which can include metrics like bandwidth, packet loss, and latency. These results are typically displayed in the server's console output.
    #. Returns 0 on successful completion or an error code in case of failure.

net.c
******

`timeout_connect <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/net.c#L83>`_
----------------------------------------------------------------------------------------------------------------

* Purpose

    #. This function attempts to make a non-blocking connection to a remote server with a specified timeout.

* Parameters

    #. **int s**: The socket descriptor to connect.
    #. **const struct sockaddr *name**: The server's address to connect to.
    #. **socklen_t namelen**: The length of the server's address structure.
    #. **int timeout**: The timeout value for the connection attempt.

* Description

    #. This function sets the socket to non-blocking mode, initiates a connection to the server, and then waits for the connection to complete or timeout.


`create_socket <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/net.c#L127>`_
---------------------------------------------------------------------------------------------------------------

* Purpose

    #. Handles incoming client connection requests and either accepts or denies them.

* Parameters

    #. **int domain**: The socket domain (e.g., AF_INET or AF_INET6).
    #. **int proto**: The socket protocol (e.g., SOCK_STREAM or SOCK_DGRAM).
    #. **const char *local**:  Local address to bind (optional, can be NULL).
    #. **const char *bind_dev**: Network device for binding (optional, can be NULL).
    #. **int local_port**: Local port to bind (optional, 0 if not binding).
    #. **const char *server**: Server address to connect/bind.
    #. **int port**: Server port to connect/bind.
    #. **struct addrinfo \*\*server_res_out**: A pointer to store the server's address info.

* Description

    #. This function creates a socket, binds it to a local address (if specified), and stores the server's address information in **server_res_out**.

`netdial <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/net.c#L236>`_
---------------------------------------------------------------------------------------------------------

* Purpose

    #. Establishes a network connection to a remote server.

* Parameters

    #. **int domain**: The socket domain (e.g., AF_INET or AF_INET6).
    #. **int proto**: The socket protocol (e.g., SOCK_STREAM or SOCK_DGRAM).
    #. **const char *local**:  Local address to bind (optional, can be NULL).
    #. **const char *bind_dev**: Network device for binding (optional, can be NULL).
    #. **int local_port**: Local port to bind (optional, 0 if not binding).
    #. **const char *server**: Server address to connect/bind.
    #. **int port**: Server port to connect/bind.
    #. **int timeout**: Connection timeout value.

* Description

    #. This function creates a socket, binds it to a local address (if specified), initiates a non-blocking connection to the server, and waits for the connection to complete or timeout.

`netannounce <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/net.c#L261>`_
-------------------------------------------------------------------------------------------------------------

* Purpose

    #. Binds a socket to a local address for listening.

* Parameters

    #. **int domain**: The socket domain (e.g., AF_INET or AF_INET6).
    #. **int proto**: The socket protocol (e.g., SOCK_STREAM or SOCK_DGRAM).
    #. **const char *local**:  Local address to bind (optional, can be NULL).
    #. **const char *bind_dev**: Network device for binding (optional, can be NULL).
    #. **int local_port**: Local port to bind (optional, 0 if not binding).

* Description

    #. This function creates a socket, binds it to a local address, and sets it up for listening on the specified port.

`Nread <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/net.c#L374>`_
-------------------------------------------------------------------------------------------------------

* Purpose

    #. Reads a specified number of bytes from a socket with timeout support.

* Parameters

    #. **int fd**: The socket descriptor to read from.
    #. **char *buf**: The buffer to store the read data.
    #. **size_t count**: The number of bytes to read.
    #. **int prot**: Not explicitly used in the function.

* Description

    #. This function reads data from the socket **fd** into the buffer **buf**.
    #. It includes a timeout mechanism and may return fewer bytes if the timeout is reached.

`Nwrite <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/net.c#L460>`_
--------------------------------------------------------------------------------------------------------

* Purpose

    #. Writes a specified number of bytes to a socket.

* Parameters

    #. **int fd**: The socket descriptor to write to.
    #. **char *buf**: The buffer containing the data to write.
    #. **size_t count**: The number of bytes to write.
    #. **int prot**: Not explicitly used in the function.

* Description

    #. This function writes data from the buffer **buf** to the socket **fd** until the specified number of bytes (**count**) is written.


`has_sendfile <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/net.c#L492>`_
--------------------------------------------------------------------------------------------------------------

* Purpose

    #. Checks if the system supports the sendfile function.

* Parameters

    #. none

* Description

    #. This function checks if the **sendfile** function is available on the system. It returns 1 if supported, otherwise 0.

`Nsendfile <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/net.c#L508>`_ 
-----------------------------------------------------------------------------------------------------------

* Purpose

    #. Sends a file over a socket using the sendfile system call (if available).

* Parameters

    #. **int fromfd**: The file descriptor of the source file.
    #. **int tofd**: The socket descriptor to send the file to.
    #. **const char *buf**: Not explicitly used.
    #. **size_t count**: The number of bytes to send.

* Description

    #. This function sends a file (specified by **fromfd**) to a socket (**tofd**) using the **sendfile** system call. This is only supported if **sendfile** is available on the system.

`setnonblocking <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/net.c#L571>`_
----------------------------------------------------------------------------------------------------------------

* Purpose

    #. Sets or clears the non-blocking flag on a socket.

* Parameters

    #. **int fd**: The socket descriptor to modify.
    #. **int nonblocking**:1 to set non-blocking, 0 to clear non-blocking.

* Description

    #. This function sets or clears the non-blocking flag on a socket (**fd**) based on the value of **nonblocking**.
    #. It uses *server_omit_timer_proc* function

`getsockdomain <https://github.com/esnet/iperf/blob/ca7c87571dcd7991a263867fc345c0315339027b/src/net.c#L595>`_
---------------------------------------------------------------------------------------------------------------

* Purpose

    #. Retrieves the socket domain (address family) of a socket.

* Parameters

    #. **int sock**: The socket descriptor to query.

* Description

    #. This function determines the socket's domain (address family) by examining the socket's local address, and it returns the domain (e.g., AF_INET or AF_INET6). If the retrieval fails, it returns -1.
