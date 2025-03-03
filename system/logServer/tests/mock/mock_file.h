#ifndef INCLUDED_MOCK_FILE_H
#define INCLUDED_MOCK_FILE_H

#if defined(__LOG_SERVER_UT__)

bool MY_S_ISREG(uint32_t mode)
{
    printf(":%s:%d,mock_MY_S_ISREG:%d\n", __func__, __LINE__, mock_MY_S_ISREG);
    if (mock_MY_S_ISREG == 1)
    {
        mock_MY_S_ISREG = 0;
        return false;
    }
    return true;
}

#undef S_ISREG
#define S_ISREG MY_S_ISREG

bool MY_S_ISDIR(uint32_t mode)
{
    printf(":%s:%d,mock_MY_S_ISDIR:%d\n", __func__, __LINE__, mock_MY_S_ISDIR);
    if (mock_MY_S_ISDIR == 1)
    {
        mock_MY_S_ISDIR = 0;
        return false;
    }
    return true;
}

#undef S_ISDIR
#define S_ISDIR MY_S_ISDIR

#endif  // __LOG_SERVER_UT__

#endif  // INCLUDED_MOCK_FILE_H
