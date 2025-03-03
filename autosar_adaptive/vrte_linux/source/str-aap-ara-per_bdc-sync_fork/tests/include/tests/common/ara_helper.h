#ifndef COMMON_ARA_HELPER_H
#define COMMON_ARA_HELPER_H

#include <ara/core/utility.h>

#include <ostream>

std::ostream&
operator<<(std::ostream& os, ara::core::Byte byte)
{
    return os << static_cast<unsigned int>(static_cast<unsigned char>(byte));
}

#endif  // COMMON_ARA_HELPER_H
