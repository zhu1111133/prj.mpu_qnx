#################
Known Limitations
#################

.. _known_lims_instspec:

Usage of pcap library
=====================

- xAAP Time Synchronization functionality requires ``libpcap`` for transmiting messages over raw ethernet.
- Without ``libpcap``, the exchange of messages happens via UDP, on either IPv4 or IPv6, based on the option chosen
  while running ``ptpd``.

.. note::
   **Please note** that the UDP based use-case is currently not tested and its use is solely at the discretion of users.

QNX Address Translation Issue
=============================

- When executing ``ptpd`` on a QNX v7.1 based target, it is observed that the application crashes due to ``SIGTERM``.
  This occurs because of 64-bit address translation issues in the QNX microkernel.
- A workaround is to execute the ``rb-aptpd2`` binary with prefix ``on -ad`` followed by the usual command.
