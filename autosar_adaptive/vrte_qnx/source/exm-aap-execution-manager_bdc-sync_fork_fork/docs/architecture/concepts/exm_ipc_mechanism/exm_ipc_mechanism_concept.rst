#################################################################
Inter process communication inside Execution Manager
#################################################################

**********
Overview
**********

Our communication architecture is divided in to the following layers
    * Ipc channel abstractions
    * Communication abstraction

Following picture represents relationship between the two layers:

.. figure:: ./images/ipc_overview.png

    IPC Overview.

In short an communication end point can have 1 to n channels on which it will send / receive data. Please note that each channel is unidirectional.

****************************
Ipc channel abstraction
****************************

The role of this layer is to abstract different ipc mechanisms available in POSIX standard (and not only), from the communication model we will use in our implementation. This is achieved by providing an ipc channel concept. The channel mentioned here is an abstract construct that is used to express the fact that the following properties shall be available in all communication primitives:
    * communication shall be unidirectional
    * communication shall be message oriented
    * each end of the channel has it's own purpose (i.e. we have sender and receiver ends)
    * each channel has an ID which is copyable and serializable

The channel ID concept is of special importance, as it will allow us to deploy a communication model where you can easily create endpoints for the same channel across thread / process boundary. Bellow you can find class hierarchy for the mentioned layer:

.. figure:: ./images/class_hierarchy_ipc_channel_abstraction.png

    IPC Channel Abstraction.

The current class hierarchy have two separate types of the endpoints: transmitter and receiver. This will help to enforce the unidirectional nature of the channel and protect us from accidental misuse of it. Please note that specialization of this two classes can be achieved by implementation of a single class which will reduce maintenance effort. Example implementation can be found here:

.. code:: c++

    #include <iostream>

    class IpcChannel
    {
    public:
        virtual void getIpcChannelID() = 0;
    protected:
        /* e.g. PipeChannel shall use following functions to close unused ends
        * why: https://linux.die.net/man/7/pipe
        * If all file descriptors referring to the write end of a pipe have been closed, 
        * then an attempt to read(2) from the pipe will see end-of-file (read(2) will return 0).
        * If all file descriptors referring to the read end of a pipe have been closed,
        * then a write(2) will cause a SIGPIPE signal to be generated for the calling process.
        * If the calling process is ignoring this signal, then write(2) fails with the error EPIPE.
        * An application that uses pipe(2) and fork(2) should use suitable close(2) calls
        * to close unnecessary duplicate file descriptors;
        * this ensures that end-of-file and SIGPIPE/EPIPE are delivered when appropriate.
        */
        virtual void makeReceiver() = 0;
        virtual void makeTransmitter() = 0;
    };

    class TxChannel: public virtual IpcChannel
    {
    public:
        TxChannel(): IpcChannel()
        {
            //makeTransmitter(); --> this is a very bad idea and should be solved by factory pattern.
        }
        virtual void send() = 0;
    };

    class RxChannel: public virtual IpcChannel
    {
    public:
        RxChannel(): IpcChannel()
        {
            //makeReceiver(); --> this is a very bad idea and should be solved by factory pattern.
        }
        virtual void receive() = 0;
    };

    class PipeChannel: public TxChannel, public RxChannel
    {
    public:
        void getIpcChannelID()
        {
            std::cout << "Class:PipeChannel --> getIpcChannelID()\n";
        }

        void send()
        {
            std::cout << "Class:PipeChannel --> send()\n";
        }

        void receive()
        {
            std::cout << "Class:PipeChannel --> receive()\n";
        }
    protected:
        void makeReceiver()
        {
            std::cout << "Class:PipeChannel --> makeReceiver()\n";
        }
        void makeTransmitter()
        {
            std::cout << "Class:PipeChannel --> makeTransmitter()\n";
        }
    };


    int main(int argc, char *argv[])
    {
        PipeChannel aaaa = PipeChannel();
        TxChannel &transmitter = aaaa;
        RxChannel &receiver = aaaa;

        std::cout << "TxChannel &transmitter reference:\n";
        transmitter.getIpcChannelID();
        transmitter.send();
        //transmitter.receive();  --> good: "error: 'class SenderChannel' has no member named 'receive'"

        std::cout << "RxChannel &receiver reference:\n";
        receiver.getIpcChannelID();
        //receiver.send();  --> good: "error: 'class RxChannel' has no member named 'send'"
        receiver.receive();

        return 0;
    }

..

Communication channels will be created by the factory class and assigned to the communication endpoints, which will use them through the Tx and Rx interfaces.

*******************************
Communication abstraction
*******************************

Our communication is abstracted using client server model and the factory pattern. Factory class will encapsulate knowledge about communication endpoint creation, it will also encapsulate information about which channel specializations are available. Users will ask to create server or client endpoint and factory will return instance of this class. Each endpoint will include serializable ID that can be extracted and copied across thread / process boundary. This ID can be later pass to the factory to create a matching client.

.. figure:: ./images/communication_abstraction_overview.png

    Communication Abstraction Overview.

Below there is class hierarchy draft:

.. figure:: ./images/class_hierarchy_communication_layer.png

    Class Hierarchy Communication Layer.