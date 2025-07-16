************************
Using CPU Load Framework
************************

CPU load is an internal framework created by the team that serves the measurement of the CPU usage at a certain moment.
It can be used to measure the CPU Usage at a given time (established by the user) or periodically (with a delay between
captures, established by the developer).

For debugging purposes and for clarity, it also allows to set a name to the event that is happening while measurements
are performed.

**Important**. Please note that the framework is OS-independent, meaning that it is compatible with both Linux and QNX.

Usage of the framework
======================

First of all, it is good to know that the framework can be used within all programming languages, despite the fact that
it is written mainly in bash and Python (which offers an uniform interface and provides the functionalities as an API).

Usage in Python
***************

Before doing anything, you need to use the CPULoad class from the cpu_load_utils.py file.
You can create an object and then use it further. Let's have a preview of how this works.

1. Assume it is used in a BT/RT test (for which a part of it is developed in Python).

It is good to know that in conftest.py, at BT/RT level, the 2 common fixtures are defined (one for fusion and
one for radar), since they are used (or will be used) in many tests.

.. code:: python

    @pytest.fixture(name="cpu_load_radar", scope="module")
    def fixture_cpu_load_radar():
        c = utils.CPULoadClient(hostname=network_settings.RADAR_IP,
                                username='root',
                                password='root')
        yield c.cpu_load # already created object with ssh client connected
        
    @pytest.fixture(name="cpu_load_fusion", scope="module")
    def fixture_cpu_load_fusion():
        c = utils.CPULoadClient(hostname=network_settings.FUSION_IP,
                                username='root',
                                password='root')
        yield c.cpu_load # already created object with ssh client connected


Now, assume that a periodic measurement is wanted. It is introduced in the following order of the test. 
It is wanted to measure the CPU load when sending a subscribe to an eventgroup, and receiving the confirmation
back from the server.

.. code:: python

    from utils import cpu_load_utils # import the module

    def test_send_subscribe(unicast_sd_sock, unicast_tcp_fusion_sock,cpu_load_radar):
    '''
    Test Design
    -----------

    Sends Subscribe to Event Group with zero-payload event, waits for Subscribe ACK
    '''
    event_group = 12
    test_step = 'Send Subscribe eventgroup 12'
    cpu_load_radar.start(event_name='ORDER-3', delay=0.1) # start a periodic metering every 0.1 seconds
    # ... perform the desired operations!
    utils.verify_subscribeAck(data, event_group, settings, major_ver=2)
    cpu_load_radar.stop() # stop the periodic metering

And if metering is wanted at a precise moment, the following can be used:

.. code:: python

    def test_notify(unicast_tcp_fusion_sock, control_channel,cpu_load_radar):
    # perform desired operations...
    # capture CPU usage for verifying the notification message
    cpu_load_radar.snapshot(event_name='VERIFY_NOTIFICATION_MESSAGE')

Usage in Bash
*************

In Bash, there are 3 main scripts defined.

They can be found under `tests/COMMON_BT/scripts` (depending on the operating system that is used; however,
for RTs/CTs the path slightly differs because of their locations).

Examples of locations
=====================

* For Linux, CPU load snapshot script: `tests/COMMON_BT/scripts/prp_class1_linux_qemu_x86/VRTEonLinux/cpu_load_snap.sh`
* For QNX, CPU load snapshot script: `tests/COMMON_BT/scripts/prp_class1_qnx_qemu_x86/VRTEonQNX/cpu_load_snap.sh`

Following above example, all scripts (snapshot, periodic, load monitor) are located in the same folder.

*The first script* is the simplest one (cpu_load_snap.sh), that performs a snapshot and saves it, among with the event
name, to the desired target file.

Usage:

.. code:: bash

    sh cpu_load_snap.sh <event_name:NONAME_EVENT> <file:/tmp/cpu_load.dat>

*The second script* is an improvement of the first script, that uses the cpu_load_snap in order to perform snapshots
periodically with a desired delay, for the required event.
The following code sumarrizes the functionalities of this script.

.. code:: bash

    while true; do # loop can be interrupted by signals (i.e. SIGTERM)
        # run cpu_load_snap.sh and append output to file
        sleep $delay
    done

Usage:

.. code:: bash

    sh run_periodic.sh <event_name:NO_EVENT> <delay:1> <file:/tmp/cpu_load.dat>

*The third script* is more complex, offering more control over the first two scripts, from the command line
by using signals.

By sending some signals, certain operations can be triggered.

* By sending SIGUSR1 to the script, run periodic is started (for the desired event and delay, provided at the beggining).
* By sending SIGUSR2 to the script, run periodic is stopped.
* By sending SIGHUP to the script, a snapshot is performed (for the desired event).

Output is reported to the provided log file.

Usage:

.. code:: bash

    sh load_monitor.sh <file:/tmp/cpu_load.dat> <delay:1> <event:NONAME_EVENT> # start monitor
    kill -HUP <pid_load_monitor> # snapshot
    kill -USR1 <pid_load_monitor> # start periodic
    kill -USR2 <pid_load_monitor> # stop periodic
    kill -TERM <pid_load_monitor> # stop monitor


To get a better overview of the relation between the 3 scripts above, please see below diagram.

.. uml:: cpu_load_relations.puml


Usage in C++
************

There is no direct implementation for the framework in C++. However, there are at least 2 different approaches
in terms of usage.

*Important*. Please note that all approaches in this section are both Yocto (Linux) and QNX compatible, since during
the build stage the scripts are automatically located (by the OS and variants that are used) in the repo 
(`prp_class1_linux_qemu_x86/VRTEonLinux` for Linux and `prp_class1_qnx_qemu_x86/VRTEonQNX` for QNX).
So, when starting the QEMU image using a certain OS, scripts are automatically copied and injected into the image.

*First approach*. Call the scripts directly in C++.

Following helper functions can be defined in the application from the test.

.. code:: C++

    // include <signal.h> in the header file

    // other functions and includes
    
    pid_t child;
    
    void start_monitor()
    {
        Logger::GetInstance().LogDebug() << "START MONITOR";
        switch((child = fork()))
        {
            case 0:
                execlp("/bin/sh", "sh", "/opt/vrte/etc/load_monitor.sh", "SEND 50 messages", (char*) NULL);
                break;
            default:
                break;
        }
    }
    void start_periodic()
    {
        Logger::GetInstance().LogDebug() << "START PERIODIC";
        kill(child, SIGUSR1);
    }
    void pause_periodic()
    {
        Logger::GetInstance().LogDebug() << "PAUSE PERIODIC";
        kill(child, SIGUSR2);
    }
    void snap()
    {
        Logger::GetInstance().LogDebug() << "SNAPSHOT";
        kill(child, SIGHUP);
    }
    void stop_monitor()
    {
        Logger::GetInstance().LogDebug() << "STOP MONITOR";
        kill(child, SIGTERM);
    }

Please note that these are only examples; in a real scenario, define the functions so they fulfill your needs.

*Second approach*. Use control_channel in scapy, running on a sepparate machine, that receives commands from the
application, which trigger and define the operations that are performed in python using CPULoad. Simply use it as is
then, in python. Also, this approach is OS-independent.

Downloading the log files
=========================

The download of the log files is configured and is happening automatically in the launchers, it detects the machine port that is being used,
test name, test type (BT/CT/RT) and OS that is being used.

.. code:: python

    download_and_validate_cpu_meter_files(source_file='/tmp/cpu_load.dat', test_name=test_name, port=2211, os_name=os_name_fs2)

File is validated within following criteria:

* Log file should not contain any blank lines
* Log file should not be blank itself

Other remarks and important notes
=================================

Please be aware that on QNX, while running the scripts, there might be a delay in producing the output.
That is because `top` command (on which the scripts rely) is slower on QNX than on Yocto.

*Recommendation*. Do NOT perform multiple measurements at the same time, because this might potentially
lead to unwanted results (weak accuracy) and even to disfunctionalities (eg. the test in which metering
is performed might fail because of this, since CPU would not offer the performance that is needed at that
point); that is because CPU itself is used also when performing the load metering.

*Multiple measurements are needed*. If this case is applicable to the context, you might consider using
some short-period sleeps between operations to avoid overloading the CPU as this, as mentioned before,
might lead to issues.
For example, in the case of TP messages:

.. code:: python

        for i in range(20): # say you want to receive and process 20 TP messages
            # receive TP message
            cpu_load_fusion.snapshot(event_name=f'TP_frag_{i}') # perform measurement for event
            time.sleep(0.5) # sleep for a bit, eg. 0.5 seconds would be enough to give time to
                            # CPU to finish operating
            

It would be useful to also consult the docstring from the python scripts.