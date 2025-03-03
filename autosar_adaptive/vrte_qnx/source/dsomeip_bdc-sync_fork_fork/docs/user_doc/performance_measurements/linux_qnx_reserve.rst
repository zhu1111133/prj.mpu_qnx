######################################################
Comparison timings of linux and qnx for reserve 1000MB
######################################################

Context
*******

- *udp_maximum_receive_buffer_size* is an AdminData parameter that reserves the value set in MB in the memory before receiving TP messages.
- To have a better comparison the chosen value of udp_maximum_receive_buffer_size was 1000MB.
- For every TP message that will be received in *libsomeip/communicator/src/tp_handler.cpp*, inside *tp_handler::init_rx_buffer()*, in the memory will be measured the time to reserve 1000MB in milliseconds.

Measurements
************

 +--------------+----------------------+---------------------+
 | **ATTEMPT**  | **TIMING FOR LINUX** |  **TIMING FOR QNX** |
 +--------------+----------------------+---------------------+
 | 1st ATTEMPT  |     0.154174ms       |      6181.99ms      |
 +--------------+----------------------+---------------------+
 | 2nd ATTEMPT  |     0.169144ms       |      6412.07ms      |
 +--------------+----------------------+---------------------+
 | 3rd ATTEMPT  |     0.206314ms       |      5458.51ms      |
 +--------------+----------------------+---------------------+
 | 4th ATTEMPT  |     0.329991ms       |      5510.98ms      |
 +--------------+----------------------+---------------------+
 | 5th ATTEMPT  |     0.308687ms       |      5718.83ms      |
 +--------------+----------------------+---------------------+
 | 6th ATTEMPT  |     0.216194ms       |      5398.35ms      |
 +--------------+----------------------+---------------------+
 | 7th ATTEMPT  |     0.162853ms       |      6819.02ms      |
 +--------------+----------------------+---------------------+
 | 8th ATTEMPT  |     0.142785ms       |      5907.12ms      |
 +--------------+----------------------+---------------------+
 | 9th ATTEMPT  |     0.190754ms       |      7806.92ms      |
 +--------------+----------------------+---------------------+
 | 10th ATTEMPT |     0.233225ms       |      7075.8ms       |
 +--------------+----------------------+---------------------+
 | **AVERAGE**  |     0.203482ms       |      6228.959ms     |
 +--------------+----------------------+---------------------+