#ifndef UDS_SERVER_HPP
#define UDS_SERVER_HPP

#include <atomic>
#include <errno.h>
#include <iostream>
#include <mqueue.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/un.h>
#include <unistd.h>

class MessageQueue
{
public:
    MessageQueue(const char* name, long max_msgsize, long max_messages)
    {
        server(name, max_msgsize, max_messages);
    }

    MessageQueue(const char* name)
    {
        client(name);
    }

    /** @brief Create a queue and act as server. */
    void server(const char* name, long max_msgsize, long max_messages)
    {
        if (mq_unlink(name) == 0)
            fprintf(stdout, "Message queue %s removed from system.\n", name);

        std::cout << "What the hell " << name << std::endl;

        max_msgsize_ = max_msgsize;

        struct mq_attr attr;
        attr.mq_flags   = 0;
        attr.mq_maxmsg  = max_messages;
        attr.mq_msgsize = max_msgsize;
        attr.mq_curmsgs = 0;

        if ((mqd_ = mq_open(name, O_RDONLY | O_CREAT, 0666, &attr)) == -1)
        {
            perror("Server: mq_open");
            std::abort();
        }
    }

    /** @brief Connect to a queue and act as client. */
    void client(const char* name)
    {
        if ((mqd_ = mq_open(name, O_WRONLY)) == -1)
        {
            perror("Client: mq_open");
            std::abort();
        }
    }

    template<size_t NBytes>
    void receive()
    {
        char buf[NBytes + 50];
        auto bytes_rec = mq_receive(mqd_, buf, max_msgsize_ + 50, NULL);
        if (bytes_rec == -1)
        {
            perror("mq_receive");
        }
    }

    template<size_t NBytes>
    void send()
    {
        char buf[NBytes];
        auto rc = mq_send(mqd_, buf, NBytes, 0);
        if (rc == -1)
        {
            perror("mq_send");
        }
        else
        {
        }
    }

    ~MessageQueue()
    {
        mq_close(mqd_);
    }

private:
    mqd_t mqd_;
    long max_msgsize_;
};

#endif // UDS_SERVER_HPP
