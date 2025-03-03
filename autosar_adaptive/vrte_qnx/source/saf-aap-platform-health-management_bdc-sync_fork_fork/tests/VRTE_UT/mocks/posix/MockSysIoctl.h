//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef MOCKSYSIOCTL_H_INCLUDED
#define MOCKSYSIOCTL_H_INCLUDED

#include <stdarg.h>
#include <unistd.h>

static int s_mockIoctlfd = -1;
static unsigned long s_mockIoctlRequest = 0;
static int* s_mockIoctlPayload = nullptr;
static int s_mockIoctlReturnValue = 0;

extern "C"
{
    int ioctl(int fd, unsigned long request, ...)
    {
        s_mockIoctlfd = fd;
        s_mockIoctlRequest = request;

        va_list args;
        va_start(args, request);
        s_mockIoctlPayload = va_arg(args, int*);
        va_end(args);

        return s_mockIoctlReturnValue;
    }
}
#endif
