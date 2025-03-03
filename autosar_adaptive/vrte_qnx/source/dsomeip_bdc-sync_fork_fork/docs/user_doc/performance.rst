####################################
Performance measurements of DSOMEIP
####################################

.. toctree::
   :maxdepth: 1
   :caption: Performance measurements

   performance_measurements/index.rst
   performance_measurements/linux_qnx_reserve.rst



Local setup
************

These measurements were taken on local machine with following specifications
    - CPU: AMD Ryzen 7 PRO 4750U 64bit
    - RAM: 32.0GB
    - OS: Windows 10

On this machine we are running a virtualbox client with following specifications
    - CPU cores: 8
    - RAM: 23.25GB
    - Video memory: 64MB
    - KVM enabled
    - OS: Ubuntu 20.04

In the virtualbox client, the applications were run in a docker container that has 2 QEMU devices with following specifications
    - CPU cores: 1/2 (separate measurements with 1 core and 2 cores)
    - RAM: 3500MB
    - OS: Yocto