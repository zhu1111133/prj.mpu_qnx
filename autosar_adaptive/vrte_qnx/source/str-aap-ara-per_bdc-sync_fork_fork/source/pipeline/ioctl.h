/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef PIPELINE_IOCTL_H
#define PIPELINE_IOCTL_H

namespace pipeline
{

enum class PipeIoctl
{
    SYNC,
    REOPEN,
    RESET,
    CLOSE,
    ILLEGAL  // for default in tests
};

}  // namespace pipeline

#endif  // PIPELINE_IOCTL_H
