*********************
NM Build Packages
*********************
.. package:: nm-network-manager
    :id: BP_NM_NETWORK_MANAGER
    :status: accepted
    :includes: SB_EXE_RB_NM

        ``nm-network-manager`` Conan Package.

        Here are the provided binaries:

        .. needflow::
            :filter: ('BP_NM_NETWORK_MANAGER' in id) or ('BP_NM_NETWORK_MANAGER' in includes_back)
            :link_types: includes
            :show_link_names:
            :scale: 70%

******************
NM Binaries
******************

Dependencies
---------------------

Dependencies to binaries provided by other VRTE function clusters and external libraries.

.. uml:: dependencies.puml

.. sw_bin:: rb-nm
    :id: SB_EXE_RB_NM
    :status: accepted
    :includes: SC_NM_LOGGING, SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES, SC_NM_MESSAGE, SC_NM_UDP,
               PUB_NM_NETWORK_CURRENT_STATE, PUB_NM_NETWORK_REQUESTED_STATE
    :bin_type: executable
    :safety_level: QM

    Network Management. It works independently of the communication stack used.
    Its main purpose is to coordinate the transition between normal operation and bus-sleep mode of the underlying networks (physical and partial networks).

******************
NM Components
******************

The Adaptive Network Management (NM) is intended to work independent of the communication stack used. Its main purpose is to coordinate the transition between normal operation and bus-sleep mode of the underlying networks (physical and partial networks).

.. uml:: /docs/architecture/big_picture.plantuml

.. sw_comp:: logging
    :id: SC_NM_LOGGING
    :status: accepted

    Perform log output related.

    **Provided Interface**:

            .. uml::

                class CLogManager {
                    +void init()
                    +ara::log::Logger* getLogger()
                    +ara::core::String getBaseFilename(const ara::core::String& f_fullpath)
                    +void Sync()
                }

.. sw_comp:: network_management
    :id: SC_NM_NETWORK_MANAGEMENT
    :status: accepted

    Performs processing such as creating Skelton and reading Config files.

    **Provided Interface**:

            .. uml::

                class CConfigManager {
                    +CConfigManager()
                    +~CConfigManager()
                    +bool loadConfigFile(const ara::core::String& f_filePath)
                    +CMachineDesignConfig getMachineDesiginConfig()
                    +ara::core::Vector<CNmInstantiationConfig> getNmInstantiation()
                    +ara::core::Vector<CUdpNmClusterConfig> getUdpNmCluster()
                    +CSystemConfig getSystemConfig()
                    +ara::core::Vector<CPncMappingConfig> getPncMapping()
                }

                class CNmConfig {
                    +CNmConfig()
                    +~CNmConfig()
                }

                class CNmMain {
                    +CNmMain()
                    +~CNmMain()
                    +void mainLoop()
                }

.. sw_comp:: states
    :id: SC_NM_STATES
    :status: accepted

    Main code of channel operation mode.

    **Provided Interface**:

            .. uml::

                class CNetworkModeState {
                    +CNetworkModeState(const CNmChannelConfig& f_config, CNmMessage& f_message)
                    +~CNetworkModeState()
                    +void initialize()
                    +void terminate()
                    +ENetworkMode onEntry(const bool)
                    +ENetworkMode process(const bool f_networkRequested, const bool f_messageAppears)
                    +void onNmMessageSent()
                    +void onNmPnRequestedStateUpdate(const bool f_requestedState)
                }

                class CPrepareSleepModeState {
                    +{explicit} CPrepareSleepModeState(const double f_period)
                    +~CPrepareSleepModeState()
                    +void initialize()
                    +void terminate()
                    +ENetworkMode onEntry(const bool)
                    +ENetworkMode process(const bool f_networkRequested, const bool f_messageAppears)
                    +void onNmMessageSent()
                    +void onNmPnRequestedStateUpdate(const bool)
                    +void onWaitBusExpiry()
                }

                class CSleepModeState {
                    +CSleepModeState()
                    +~CSleepModeState()
                    +void initialize()
                    +void terminate()
                    +ENetworkMode onEntry(const bool)
                    +ENetworkMode process(const bool f_networkRequested, const bool f_messageAppears)
                    +void onNmMessageSent()
                    +void onNmPnRequestedStateUpdate(const bool)
                }

                class CNmTimer {
                    +CNmTimer()
                    +~CNmTimer()
                    +void initialize()
                    +void terminate()
                    +bool startTimer(uint16_t f_id)
                    +bool restartTimer(uint16_t f_id)
                    +void stopTimer(uint16_t f_id)
                    +uint16_t registerTimer(const ara::core::String& f_name, const NmTimerDuration f_interval, const std::function<void(void)>& f_callback, const bool f_isPeriodic = false)
                    +bool isValidId(uint16_t f_id)
                    +bool isRunning(uint16_t f_id)
                }

.. sw_comp:: nm_message
    :id: SC_NM_MESSAGE
    :status: accepted

    Perform message-related tasks such as creating NMMessages and filtering actions.

    **Provided Interface**:

            .. uml::

                class CNmMessage {
                    +CNmMessage(const CNmChannelConfig& f_channelConfig)
                    +~CNmMessage()
                    +void requestSendNmMessage()
                    +void setPnBit(uint32_t f_pncIdentifier, bool f_value)
                    +uint32_t getLength()
                    +uint8_t* getBuffer()
                    +void onMessageSent()
                    +void addNmMessageSentHandler(std::shared_ptr<CNmMessageSentHandler> f_handler)
                    +void removeNmMessageSentHandler(std::shared_ptr<CNmMessageSentHandler> f_handler)
                    +void onMessageReceived(const ara::core::Array<uint8_t, UDPNM_PDU_LENGTH_MAX>& f_message, uint32_t f_messageLength)
                    +void addNmMessageReceivedHandler(std::shared_ptr<CNmMessageReceivedHandler> f_handler)
                    +void removeNmMessageReceivedHandler(std::shared_ptr<CNmMessageReceivedHandler> f_handler)
                    +void registerNmMessageSendRequestHandler(const std::function<void(void)>& f_handler)
                    +void unregisterNmMessageSendRequestHandler()
                }

                interface CNmMessageReceivedHandler {
                    +CNmMessageReceivedHandler()
                    +{virtual} ~CNmMessageReceivedHandler()
                    +{virtual} void onNotified(const CNmMessageData& f_message)
                }

                interface CNmMessageSentHandler {
                    +CNmMessageSentHandler()
                    +{virtual} ~CNmMessageSentHandler()
                    +{virtual} void onNotified(const CNmMessageData& f_message)
                }


.. sw_comp:: udp
    :id: SC_NM_UDP
    :status: accepted

    Sends and receives UDP communication.

    **Provided Interface**:

            .. uml::

                class CUdpClient {
                    +CUdpClient(const CNmChannelConfig& f_config, CNmMessage& f_message)
                    +~CUdpClient()
                    +bool initialize(const CNmChannelConfig& f_config)
                    +void startSendingThread()
                    +void stopSendingThread()
                    +void onSendRequestReceived()
                }

                class CUdpServer {
                    +CUdpServer(const CNmChannelConfig& f_config, CNmMessage& f_message)
                    +~CUdpServer()
                    +bool initialize(const CNmChannelConfig& f_config)
                    +void startReceivingThread()
                    +void stopReceivingThread()
                }

*******************
NM Design Decisions
*******************
.. des_dec:: Output logs using ara::log
    :id: DD_NM_LOGGING
    :status: accepted
    :relates_to: SC_NM_LOGGING

    Hold the instance of the ara::log::Logger class as a static member variable and wrap it so that it can be used from anywhere in the rb-nm.

.. des_dec:: Reading Config files and managing network state
    :id: DD_NM_NETWORK_MANAGEMENT
    :status: accepted
    :relates_to: SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES, PUB_NM_NETWORK_CURRENT_STATE, PUB_NM_NETWORK_REQUESTED_STATE

    The network_management component contains three major functions.
    The first is to use the flatcfg library to load the configuration file. It converts the loaded information into the format used by the rb-nm and provides it.
    The second is to create a skeleton. Create the ara::com Field provided by ara::com at the beginning of the mainLoop method.
    The third is to process collectively the state management mechanism in the mainLoop method. The network_management component contains the states component and calls the states component's interface periodically rather than on demand to make the design simpler.

.. des_dec:: Implementation of channel operation modes(states)
    :id: DD_NM_STATES
    :status: accepted
    :relates_to: SC_NM_STATES

    The states component creates a class with a common interface for each state and they are collectively managed by the network_management component.

.. des_dec:: Processing of NM message
    :id: DD_NM_MESSAGE
    :status: accepted
    :relates_to: SC_NM_MESSAGE

    The nm_message component performs all processing related to NM message.
    The main class creates and saves NM message for sending based on configuration information.
    And create three sub-classes for sub-functions in addition to the main class.
    The first sub-class is for holding configuration information. Get configuration information from the network_management component and save it.
    The second sub-class parses sent and received NM messages based on saved configuration information.
    The third sub-class filters incoming NM messages based on saved configuration information.

.. des_dec:: Sending and receiving by UDP communication
    :id: DD_NM_UDP
    :status: accepted
    :relates_to: SC_NM_UDP, SC_NM_MESSAGE

    Manage sending and receiving udp sockets in separate classes. Create a thread in each class and send and receive asynchronously.
    Create a set of send and receive threads for each channel.
    The timing of sending NM message is specified by the external public method.
    When NM message is received, notify the external public callback method of the message component.

.. des_dec:: Exclusive control between threads mainLoop and ara::com
    :id: DD_NM_EXCLUSION_CTRL_COM
    :status: accepted
    :relates_to: SC_NM_NETWORK_MANAGEMENT

    Mutual exclusion control to protect "NetworkRequestedState" and "NetworkCurrentState" between threads main and ara::com(s).

            .. uml::

                participant "main\nthread" as MAIN
                participant "ara::com1~N\nthread" as COM
                entity NetworkRequestedState as REQ
                entity NetworkCurrentState as CUR
                participant "<<Mutex>>\ns_serviceInterfaceUpdateMutex" as MUTEX #LightGreen
                par updateState
                    MAIN -> MAIN : updateState
                    MAIN -> MUTEX : Lock
                    MAIN <-- MUTEX : Lock successfully
                    activate MUTEX #gold
                    note right of MUTEX : Locked
                    opt change internal requested state
                        MAIN -[#red]> REQ : <font color=red><b>Set
                    end
                    opt change internal current state
                        MAIN -[#red]> CUR : <font color=red><b>Set
                    end
                    MAIN -> MUTEX : UnLock
                    deactivate MUTEX
                else Set or Get NetworkRequestedState from proxy(StM)
                    COM -> MUTEX : Lock
                    COM <-- MUTEX : Lock successfully
                    activate MUTEX #gold
                    note right of MUTEX : Locked
                    COM -[#red]> REQ : <font color=red><b>Set,Get
                    COM --> MUTEX : UnLock
                    deactivate MUTEX
                else Get NetworkCurrentState from proxy(StM)
                    COM -> MUTEX : Lock
                    COM <-- MUTEX : Lock successfully
                    activate MUTEX #gold
                    note right of MUTEX : Locked
                    COM -[#red]> CUR : <font color=red><b>Get
                    COM -> MUTEX : UnLock
                    deactivate MUTEX
                end

.. des_dec:: Exclusive control between threads mainLoop and timer
    :id: DD_NM_EXCLUSION_CTRL_TIMER
    :status: accepted
    :relates_to: SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES

    Mutual exclusion control to protect various information of running timer between threads main and timer.

            .. uml::

                participant "main\nthread" as MAIN
                participant "wait(Timer)\nthread" as WAIT
                entity "various information\nof running timer" as TIM
                participant "<<Mutex>>\ns_timerUpdateMutex" as MUTEX #LightGreen
                par start/restart/stop timer
                    MAIN -> MAIN : updateState
                    MAIN -> MUTEX : Lock
                    note right of MUTEX : Processing does not return\nuntil the wait thread sleeps
                    MAIN <-- MUTEX : Lock successfully
                    activate MUTEX #gold
                    note right of MUTEX : Locked
                    alt start timer
                        MAIN -[#red]> TIM : <font color=red><b>Add
                        MAIN ->> WAIT : notify_one
                    else restart timer
                        MAIN -[#red]> TIM : <font color=red><b>Get,Delete,Add
                    else stop timer
                        MAIN -[#red]> TIM : <font color=red><b>Get,Delete
                    end
                    MAIN -> MUTEX : UnLock
                    deactivate MUTEX
                else wait timer expiring
                    loop timer is alive
                        WAIT -> MUTEX : Lock
                        WAIT <-- MUTEX : Lock successfully
                        activate MUTEX #gold
                        note right of MUTEX : Locked
                        WAIT -[#red]> TIM : <font color=red><b>Get
                        alt running timer is not existing
                            WAIT -> MUTEX : UnLock by condition_variable::wait
                            note right : Waiting notify_one
                            deactivate MUTEX
                            ... Waiting notify_one ...
                            MAIN ->> WAIT : notify_one
                            WAIT -> MUTEX : Lock by condition_variable::wait waking up
                            WAIT <-- MUTEX : Lock successfully
                            activate MUTEX #gold
                            note right of MUTEX : Locked
                        else running timer is existing
                            loop
                                WAIT -[#red]> TIM : <font color=red><b>Get
                                break running timer expired
                                end
                                WAIT -> MUTEX : UnLock
                                deactivate MUTEX
                                WAIT -> WAIT : sleep
                                note right : main thread executes processing during sleep
                                WAIT -> MUTEX : Lock
                                WAIT <-- MUTEX : Lock successfully
                                activate MUTEX #gold
                                note right of MUTEX : Locked
                            end
                            WAIT -[#red]> TIM : <font color=red><b>Get,Delete
                            opt running  timer is periodic
                                WAIT -[#red]> TIM : <font color=red><b>Get,Add
                            end
                            WAIT -> MUTEX : UnLock
                            deactivate MUTEX
                        end
                    end
                end

.. des_dec:: Exclusive control between threads mainLoop and udp
    :id: DD_NM_EXCLUSION_CTRL_UDP
    :status: accepted
    :relates_to: SC_NM_NETWORK_MANAGEMENT, SC_NM_UDP

    Mutual exclusion control to protect NM message send buffer, received buffer/flag and sent flag between threads main, send and receive.

    * Sending NM message

            .. uml::

                participant "main\nthread" as MAIN
                participant "send\nthread" as SND
                entity "NM message\nsend buffer" as SBUF
                entity "NM message\nsent flag" as SNT
                participant "<<Mutex>>\ns_sendBufferMutex" as MUTEX1 #LightGreen
                participant "<<Mutex>>\ns_sentCallbackMutex" as MUTEX2 #LightGreen
                par updateState
                    MAIN -> MAIN : updateState
                    MAIN --> MUTEX2 : Lock
                    MAIN <-- MUTEX2 : Lock successfully
                    activate MUTEX2 #gold
                    note right of MUTEX2 : Locked
                    MAIN -[#red]> SNT : <font color=red><b>Get
                    MAIN -> MUTEX2 : UnLock
                    deactivate MUTEX2
                    opt need to change in NM message send buffer
                        MAIN -> MUTEX1 : Lock
                        MAIN <-- MUTEX1 : Lock successfully
                        activate MUTEX1 #gold
                        note right of MUTEX1 : Locked
                        MAIN -[#red]> SBUF : <font color=red><b>Set
                        MAIN -> MUTEX1 : UnLock
                        deactivate MUTEX1
                    end
                else timing to send NM message
                    [->> SND : onSendRequestReceived
                    SND -> MUTEX1 : Lock
                    SND <-- MUTEX1 : Lock successfully
                    activate MUTEX1 #gold
                    note right of MUTEX1 : Locked
                    SND -[#red]> SBUF : <font color=red><b>Get
                    SND -> SND : send NM message
                    alt send successfully
                        SND -> MUTEX2 : Lock
                        SND <-- MUTEX2 : Lock successfully
                        activate MUTEX2 #gold
                        note right of MUTEX2 : Locked
                        SND -[#red]> SNT : <font color=red><b>Set
                        SND -> MUTEX2 : UnLock
                        deactivate MUTEX2
                    end
                    SND -> MUTEX1 : UnLock
                    deactivate MUTEX1
                end

    * receiving NM message

            .. uml::

                participant "main\nthread" as MAIN
                participant "receive\nthread" as RCV
                entity "NM message\nreceived buffer/flag" as RBUF
                participant "<<Mutex>>\ns_receivedCallbackMutex" as MUTEX #LightGreen
                par updateState
                    MAIN -> MAIN : updateState
                    MAIN -> MUTEX : Lock
                    MAIN <-- MUTEX : Lock successfully
                    activate MUTEX #gold
                    note right of MUTEX : Locked
                    MAIN -[#red]> RBUF : <font color=red><b>Get
                    MAIN -> MUTEX : UnLock
                    deactivate MUTEX
                else Receive NM message
                    [->>RCV : Receive NM message successfully
                    RCV -> MUTEX : Lock
                    RCV <-- MUTEX : Lock successfully
                    activate MUTEX #gold
                    note right of MUTEX : Locked
                    RCV -[#red]> RBUF : <font color=red><b>Set
                    RCV --> MUTEX : UnLock
                    deactivate MUTEX
                end

********************
NM Public Interfaces
********************
.. pub_if:: NetworkCurrentState
    :id: PUB_NM_NETWORK_CURRENT_STATE
    :status: accepted
    :realized_by: SC_NM_NETWORK_MANAGEMENT

        ara::com field provided by Network Management for State Management. State Management can get current NetworkState per handle. And State Management can receive notification when current NetworkState changes per handle.

.. pub_if:: NetworkRequestedState
    :id: PUB_NM_NETWORK_REQUESTED_STATE
    :status: accepted
    :realized_by: SC_NM_NETWORK_MANAGEMENT

        ara::com field provided by Network Management for State Management. State Management can get and set requested NetworkState per handle. And State Management can receive notification when requested NetworkState changes per handle.
