########################################################################
Comparison of dsomeip, iperf3 and vsomeip for UDP TP messages  on Yocto
########################################################################


Measurements
*************

General settings for dsomeip:
    - VERSION, see `commit <https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT10.0.5>`_
    - udp_maximum_receive_buffer_size: 1000MB
    - separation time between segmented packets: 1ms(0.001s), this can be set in the service interface deployment using ``<SEPARATION-TIME>0.001</SEPARATION-TIME>``

General settings for vsomeip:
    - VERSION, see `commit <https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/vsomeip.git/commit/8a440c294579b16094b244ecf2800151273af594?refName=refs/heads/master>`_
    - based on our observation, vsomeip sets it's own SO\_RCVBUF, there was no need to adjust it (default is ~1700000)
    - for the big 44MB message separation time was configured similar to dsomeip to 1ms(0.001s) based on undocumented parameter found in the source code only
    - for many messages there is no separation time set, only a sleep of 16ms between whole messages

Test cases:
    - single core, single message: 1 SOMEIP/TP with 44544000 bytes payload
    - single core, multiple messages: 800 SOMEIP/TP with 55680 bytes payload
    - two cores, single message: 1 SOMEIP/TP with 44544000 bytes payload
    - two cores, multiple messages: 800 SOMEIP/TP with 55680 bytes payload

Baseline measurements without any daemons/applications started are:

 +--------------+-------------------------------+
 | **CPU LOAD** | 100% idle                     |
 +--------------+-------------------------------+
 | **MEMORY**   | 103.16MB used, 3480.39MB free |
 +--------------+-------------------------------+


{% for cores, values_one in cpu_load.items() %}
{% for no_messages, message in values_one.items() %}
{% if 'iperf' not in no_messages %}

Testcase: {{ cores }} \- {{ no_messages }} \=\> {% if 'single_message' in no_messages %} 1 x 44MB {% else %} 800 x 55KB {% endif %}
=====================================================================================================================================

**For this run {{ values_one.iperf.SENDER.loss }} for iperf v3.7**

**DISCLAIMER:**
{% if 'single_message' in no_messages %}
    - **By default, one single big message with 44MB payload for vsomeip was not working, as such following source files were modified, see** `commit <https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/vsomeip.git/commit/96a090d2d994cbf13a9056146a0fe58ddfa8be7b?refName=refs/heads/feature/AZB-58329-create-tp-apps-on-vsomeip&path=/implementation/endpoints/src/tp_reassembler.cpp>`_
    - **There is no guarantee that the modification is optimal, it is just enabling us to transfer the big message without packet loss and have a fair comparison between dsomeip and vsomeip**
{% else %}
    - **For many messages, there is no modification in the vsomeip source code and there is also no separation time set**
    - **There is a small sleep between whole messages to not lose packets, it is set to 16ms**
{% endif %}

.. list-table:: {{ cores }} \- {{ no_messages }}
    :widths: auto
    :header-rows: 1

    * - 
      - **DSOMEIP**
      - **VSOMEIP**
      - **IPERF V3.7**
    * - **SENDER**
      -
      -
      -
    * - **MEAN CPU USR**
      - {{ message.dsomeip.SENDER.usr }}
      - {{ message.vsomeip.SENDER.usr }}
      - {{ values_one.iperf.SENDER.usr }}
    * - **MEAN CPU SYS**
      - {{ message.dsomeip.SENDER.sys }}
      - {{ message.vsomeip.SENDER.sys }}
      - {{ values_one.iperf.SENDER.sys }}
    * - **MEAN CPU IDLE**
      - {{ message.dsomeip.SENDER.idle }}
      - {{ message.vsomeip.SENDER.idle }}
      - {{ values_one.iperf.SENDER.idle }}
    * - **TOTAL CPU**
      - {{ message.dsomeip.SENDER.total }}
      - {{ message.vsomeip.SENDER.total }}
      - {{ values_one.iperf.SENDER.total }}
    * - **MEAN MEM USED**
      - {{ message.dsomeip.SENDER.used }}
      - {{ message.vsomeip.SENDER.used }}
      - {{ values_one.iperf.SENDER.used }}
    * - **MEAN MEM FREE**
      - {{ message.dsomeip.SENDER.free }}
      - {{ message.vsomeip.SENDER.free }}
      - {{ values_one.iperf.SENDER.free }}
    * - **EXEC TIME**
      - {{ message.dsomeip.SENDER.time }}
      - {{ message.vsomeip.SENDER.time }}
      - {{ values_one.iperf.SENDER.time }}
    * - **RECEIVER**
      -
      -
      -
    * - **MEAN CPU USR**
      - {{ message.dsomeip.RECEIVER.usr }}
      - {{ message.vsomeip.RECEIVER.usr }}
      - {{ values_one.iperf.RECEIVER.usr }}
    * - **MEAN CPU SYS**
      - {{ message.dsomeip.RECEIVER.sys }}
      - {{ message.vsomeip.RECEIVER.sys }}
      - {{ values_one.iperf.RECEIVER.sys }}
    * - **MEAN CPU IDLE**
      - {{ message.dsomeip.RECEIVER.idle }}
      - {{ message.vsomeip.RECEIVER.idle }}
      - {{ values_one.iperf.RECEIVER.idle }}
    * - **TOTAL CPU**
      - {{ message.dsomeip.RECEIVER.total }}
      - {{ message.vsomeip.RECEIVER.total }}
      - {{ values_one.iperf.RECEIVER.total }}
    * - **MEAN MEM USED**
      - {{ message.dsomeip.RECEIVER.used }}
      - {{ message.vsomeip.RECEIVER.used }}
      - {{ values_one.iperf.RECEIVER.used }}
    * - **MEAN MEM FREE**
      - {{ message.dsomeip.RECEIVER.free }}
      - {{ message.vsomeip.RECEIVER.free }}
      - {{ values_one.iperf.RECEIVER.free }}
    * - **EXEC TIME**
      - {{ message.dsomeip.RECEIVER.time }}
      - {{ message.vsomeip.RECEIVER.time }}
      - {{ values_one.iperf.RECEIVER.time }}

{% endif %}
{% endfor%}
{% endfor %}

Arguments for iperf3 version 3.7 
*********************************

Disclaimer:
    - **Iperf3 is single threaded by design, this is documented in their repository**
    - **Iperf3 also does not make segmentation and reassembly of UDP packets**
    - **We ran with 7.5Mbit/sec bitrate but the packet loss was considerably higher**

Build method used:
    - Copy iperf version 3.7 locally
    - Run ``./configure --host=x86_64-pc-linux-gnu --without-openssl``
    - Run make command
    - Copy libiperf*.so and iperf3 to /tmp/iperf on QEMU machine

Arguments used:
    - Server side:
        - ``./iperf3 -s -V -4 -1 -i 0.1``
        - \-s server mode
        - \-V verbose logs
        - \-4 only use IPv4
        - \-1 handle one client then exit
        - \-i interval of snapshots, 0.1 seconds here to be same as our performance measurement script
    - Client side:
        - ``./iperf3 -c 192.168.111.10 --udp -n 44544000 -l 1392 -w 1500 -4 -b 1M -V -i 0.1 --get-server-output --logfile out_client.txt``
        - \-c client mode
        - \-\-udp transmit using UDP
        - \-n number of bytes to send
        - \-l length of the buffer to write
        - \-w sets window\/socket size, 1500 was chosen here because in dsomeip, MTU is hardcoded to be 1500
        - \-4 only use IPv4
        - \-b sets bitrate, the default is 1Mbit/sec for UDP, the max setting to have 0 packets lost is 1Mbit/sec
        - \-V verbose logging
        - \-i interval of snapshots, 0.1 seconds here to be same as our performance measurement script

