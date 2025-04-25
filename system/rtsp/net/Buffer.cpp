#include "Buffer.h"
#include "SocketsOps.h"

#include <unistd.h>

const int   Buffer::initialSize = 1024;
const char* Buffer::kCRLF       = "\r\n";

int Buffer::read(int fd)
{
    char         extra_buf[65536];
    struct iovec vec[2];
    const int    writable = writableBytes();
    vec[0].iov_base       = begin() + mWriteIndex;
    vec[0].iov_len        = writable;
    vec[1].iov_base       = extra_buf;
    vec[1].iov_len        = sizeof(extra_buf);
    // when there is enough space in this buffer, don't read into extra_buf.
    // when extra_buf is used, we read 128k-1 bytes at most.
    const int iov_cnt = (writable < sizeof(extra_buf)) ? 2 : 1;
    const int n       = sockets::readv(fd, vec, iov_cnt);
    if (n < 0)
    {
        return -1;
    }
    else if (n <= writable)
    {
        mWriteIndex += n;
    }
    else
    {
        mWriteIndex = mBufferSize;
        append(extra_buf, n - writable);
    }

    return n;
}

int Buffer::write(int fd)
{
    return sockets::write(fd, peek(), readableBytes());
}
