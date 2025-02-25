#ifndef INCLUDED_MOCK_FILE_H
#define INCLUDED_MOCK_FILE_H

#if defined(__VARIANT_SERVICE_UT__)

ssize_t FileOperation_My_Read(int fd, void *buf, size_t count)
{
    if (mock_FileOperation_read == 1)
    {
        mock_FileOperation_read = 0;
        return -1;
    }
    return 0;
}

#undef read
#define read FileOperation_My_Read

bool FileOperation_MY_S_ISREG(uint32_t mode)
{
    return mock_FileOperation_MY_S_ISREG == 0;
}

#undef S_ISREG
#define S_ISREG FileOperation_MY_S_ISREG

#endif  // __VARIANT_SERVICE_UT__

#endif  // INCLUDED_MOCK_FILE_H
