#####################
TSYNC End-to-End Test
#####################

.. contents:: Contents

********************
Install dependencies
********************

.. code-block:: bash
    :linenos:

    conan install -u "system_variant_profiles/[^2.0.0]@vrte-ci/stable"
    # QNX
    conan install conanfile-e2e-test.py -u -pr:b=default -pr:h _sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality
    # LINUX
    conan install conanfile-e2e-test.py -u -pr:b=default -pr:h _sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux.quality

*************
Build and Run
*************

.. code-block:: bash
    :linenos:

    conan build conanfile-e2e-test.py

    pip3 install -r requirements-e2e.txt

    python3 e2e-test/e2e_test.py [config Name]

.. note::
    Adapt the ``requirements()`` function in ``conanfile-e2e-test.py`` if a specific version of a dependency is required.

**************
Configurations
**************

.. note::
    If no configuration is passed to the script(s), the default configuration (AUTOSARconfig1) will be used.

-----------------------
With AUTOSAR extensions
-----------------------

.. list-table::
   :widths: 20 60 
   :header-rows: 1

   * - Configuration Name	
     - Description
   * - AUTOSARconfig1 (default)
     - CRC functionality is disabled completely, user data sub-TLVs are supported
   * - AUTOSARconfig2
     - CRC functionality is enabled for user data for both master and slave
   * - AUTOSARconfig3
     - CRC functionality is enabled for user data for master, not expected by slave (-> no synchronization happens)
   * - AUTOSARconfig4
     - CRC functionality is disabled for user data for master, but expected by slave (-> no synchronization happens)

--------------------------
Without AUTOSAR extensions
--------------------------

- TBD


**************
Manual Testing
**************

Create test images
==================

.. code-block:: bash
    :linenos:

    python3 e2e-test/testImageCreationUtilities.py [config Name]

.. note::
    Adapt the ``requirements()`` function in ``conanfile-e2e-test.py`` if a specific version of a dependency is required.

Step 1: Start VMS & configure network
=====================================

Provider VM
-----------

- Start the VM

.. code-block:: bash
    :linenos:

    # For old versions of the QNX BSP, used with pytatoo versions <= 3.3.x
    qemu-system-x86_64 -m 512 -smp 1 -kernel _test_image_provider/qnx-x86_64-qemu.elf -drive if=none,file=_test_image_provider/qemu-disk.qcow2,id=hda,format=qcow2 -device ide-hd,bus=ide.0,drive=hda -netdev user,id=net0,net=192.168.116.0/24,hostfwd=tcp::2210-192.168.116.100:22,hostfwd=tcp::8010-192.168.116.100:8000,hostfwd=tcp::3490-192.168.116.100:3490,hostfwd=tcp::13410-192.168.116.100:13400, -device virtio-net,mac=52:54:00:12:34:72,netdev=net0 -netdev socket,id=net1,mcast=230.0.0.1:5432 -device virtio-net,mac=52:54:00:12:34:73,netdev=net1  -nographic

    # For newer versions of the QNX BSP, used with pytatoo versions >= 3.4.x
    qemu-system-x86_64 -m 512 -smp 1 -kernel _test_image_provider/qnx-x86_64-qemu.elf -drive if=none,file=_test_image_provider/qemu-disk.qcow2,id=hda,format=qcow2 -device virtio-blk-pci,drive=hda,id=virtblk0 -netdev user,id=net0,net=192.168.116.0/24,hostfwd=tcp::2210-192.168.116.100:22,hostfwd=tcp::8010-192.168.116.100:8000,hostfwd=tcp::3490-192.168.116.100:3490,hostfwd=tcp::13410-192.168.116.100:13400, -device virtio-net,mac=52:54:00:12:34:72,netdev=net0 -netdev socket,id=net1,mcast=230.0.0.1:5432 -device virtio-net,mac=52:54:00:12:34:73,netdev=net1  -nographic

- Execute the following commands on VM (Network Settings):

.. code-block:: bash
    :linenos:

    ifconfig vt0 192.168.116.100
    ifconfig vt1 192.168.115.20

Consumer VM
-----------

- Start the VM

.. code-block:: bash
    :linenos:

    # For old versions of the QNX BSP, used with pytatoo versions <= 3.3.x
    qemu-system-x86_64 -m 512 -smp 1 -kernel _test_image_consumer/qnx-x86_64-qemu.elf -drive if=none,file=_test_image_consumer/qemu-disk.qcow2,id=hda,format=qcow2 -device ide-hd,bus=ide.0,drive=hda -netdev user,id=net0,net=192.168.116.0/24,hostfwd=tcp::2211-192.168.116.101:22,hostfwd=tcp::8011-192.168.116.101:8000,hostfwd=tcp::3491-192.168.116.101:3490,hostfwd=tcp::13411-192.168.116.101:13400, -device virtio-net,mac=52:54:00:12:34:74,netdev=net0 -netdev socket,id=net1,mcast=230.0.0.1:5432 -device virtio-net,mac=52:54:00:12:34:75,netdev=net1  -nographic

    # For newer versions of the QNX BSP, used with pytatoo versions >= 3.4.x
    qemu-system-x86_64 -m 512 -smp 1 -kernel _test_image_consumer/qnx-x86_64-qemu.elf -drive if=none,file=_test_image_consumer/qemu-disk.qcow2,id=hda,format=qcow2 -device virtio-blk-pci,drive=hda,id=virtblk0 -netdev user,id=net0,net=192.168.116.0/24,hostfwd=tcp::2211-192.168.116.101:22,hostfwd=tcp::8011-192.168.116.101:8000,hostfwd=tcp::3491-192.168.116.101:3490,hostfwd=tcp::13411-192.168.116.101:13400, -device virtio-net,mac=52:54:00:12:34:74,netdev=net0 -netdev socket,id=net1,mcast=230.0.0.1:5432 -device virtio-net,mac=52:54:00:12:34:75,netdev=net1  -nographic

- Execute the following commands on VM (Network Settings):

.. code-block:: bash
    :linenos:

    ifconfig vt0 192.168.116.101
    ifconfig vt1 192.168.115.21


Step 2: Start Daemons
=====================

Provider VM
-----------

.. code-block:: bash
    :linenos:

    export LD_LIBRARY_PATH=/opt/vrte/lib/
    export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/etc
    /opt/vrte/bin/rb-tsyncd –d  &
    /bin/on -ad /opt/vrte/bin/rb-aptpd2 -i vt1 -d 1 -M --global:foreground=Y --ptpengine:transport=ethernet --ptpengine:delay_mechanism=DELAY_DISABLED --ptpengine:disable_bmca=y --bosch:globaltimepropagationdelay=0.0 -L ptpengine:dot1as=1 &

Consumer VM
-----------

.. code-block:: bash
    :linenos:

    export LD_LIBRARY_PATH=/opt/vrte/lib/
    export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/etc
    /opt/vrte/bin/rb-tsyncd –d  &
    /bin/on -ad /opt/vrte/bin/rb-aptpd2 -i vt1 -d 1 -S --global:foreground=Y --ptpengine:transport=ethernet --ptpengine:delay_mechanism=DELAY_DISABLED --ptpengine:disable_bmca=y --bosch:globaltimepropagationdelay=0.0 -L ptpengine:dot1as=1 &


Step 3: Start Applications
==========================

Provider VM
-----------

.. code-block:: bash
    :linenos:

    /opt/vrte/bin/tsync-e2e_test -o provider -t sysclock -i –d &

Consumer VM
-----------

.. code-block:: bash
    :linenos:

    /opt/vrte/bin/tsync-e2e_test -o consumer -t sysclock -i –d &


Step 4: Slay the Daemons and Applications
=========================================

- Slay the Provider and Consumer VMs respectively:

.. code-block:: bash
    :linenos:

    slay tsync-e2e_test
    slay rb-tsyncd
    slay rb-aptpd2


Connect via ssh
===============

- The password for the ssh session login is ``root``.

Provider VM
-----------

.. code-block:: bash
    :linenos:

    ssh -p 2210 root@127.0.0.1

Consumer VM
-----------

.. code-block:: bash
    :linenos:

    ssh -p 2211 root@127.0.0.1
