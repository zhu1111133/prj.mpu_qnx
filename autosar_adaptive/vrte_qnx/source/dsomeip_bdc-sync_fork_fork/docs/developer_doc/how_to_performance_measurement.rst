*******************************************************************
How to measure performance for dsomeip, vsomeip and iperf v3.7
*******************************************************************


DSOMEIP
========

Main test used to measure is BT_API_Custom_GW_Performance_TP but other tests can be also used
For dsomeip we have a separate launcher that runs custom gateway tests. The launcher is ``tests/COMMON_BT/scapy/py_tests/test_custom_gw_server_client.py``.
For a more comprehensive performance measurement following need to be done:
    - comment out ``cpu_load_fs1.snapshot(event_name = "BASELINE")`` and ``cpu_load_fs2.snapshot(event_name = "BASELINE")`` from the launcher
    - adjust ``create_custom_gw_daemon()`` function to have more messages and different payload size, there are already three available setups with ``nmmesages`` and ``size``
    - by default in the test, the client subscribes to two eventgroups and the server only sends the second event that is TP
    - run the test multiple times in the run container and move the files to a common directory to have an accurate mean generated
    - after the runs have been collected modify ``docs/user_doc/performance_measurements/cpu_load.py`` to suit your needs and run it, this script will output the results in a json format


VSOMEIP
========

Building:
    - build one test in dsomeip to have ``activate.sh`` available
    - create a separate directory and clone following `workspace <https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/vsomeip-workspace>`_
    - modify ``dev/settings.sh`` to point to ``activate.sh`` from the already built dsomeip directory
    - run ``dev/build.sh``, this will generate and copy vsomeip artifacts to the dsomeip directory of which ``dev/settings.sh`` points to

Running:
    - switch to dsomeip repo and enter the run bt container
    - for vsomeip, a separate launcher can be found here ``tests/COMMON_BT/scapy/py_tests/vsomeip_tests/test_vsomeip.py``
    - simmilar to dsomeip, run the tests multiple times, multiple options are available in ``test_types`` array, simmilar to dsomeip
    - a script that runs these tests multiple times can be found in ``docs/user_doc/performance_measurements/multiple_runs.py``
    - after collecting the results, modify ``docs/user_doc/performance_measurements/cpu_load.py`` to suit your needs and run it, this script will output the results in a json format


IPERF v3.7
===========

Building:
    - build a test in dsomeip repo to have ``activate.sh`` available
    - copy iperf v3.7 in the dsomeip directory
    - enter build container and run ``source activate.sh`` after commenting following line ``source "/home/${USER}/repos/normal/dsomeip/dev/bt/build"/container_settings.sh``
    - enter iperf v3.7 directory and run ``./configure --host=x86_64-pc-linux-gnu --without-openssl``
    - run make command

Running:
    - for running iperf v3.7 in the qemu on Yocto we have a separate launcher located in ``tests/COMMON_BT/scapy/py_tests/iperf3_metrics.py``
    - modify the ``args[]`` array in ``create_server_app`` and ``create_client_app`` to better suit your needs
    - enter running container and and run the test from the launcher multiple times
    - after collecting the results, modify ``docs/user_doc/performance_measurements/cpu_load.py`` to suit your needs and run it, this script will output the results in a json format

