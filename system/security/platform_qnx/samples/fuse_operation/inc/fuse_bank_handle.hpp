/************************************************************************
 * FILE         : life_cycle_handle.hpp
 * SW-COMPONENT : Security Manager
 * DESCRIPTION  : Implementation of get life cycle of ECU
 * AUTHOR       : hu.zhang5@cn.bosch.com
 *
 * COPYRIGHT    : (c)2024 Robert Bosch GmbH, Hildesheim
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 ***********************************************************************/

#ifndef __FUSE_BLANK_HANDLE__
#define __FUSE_BLANK_HANDLE__

#include <cstdint>
#include <functional>
#include <sstream>
#include <iomanip>

namespace samepletest {
class FuseBankHandle {
 private:

 public:
    FuseBankHandle(/* args */);
    ~FuseBankHandle() = default;
    uint32_t fuseread(uint32_t bank_index, uint32_t *bank_value, bool autosense);
    uint32_t fuse_get_permissions(const uint32_t bank, uint32_t *permission);
    uint32_t fuse_get_lock_status(const uint32_t bank, uint32_t *status);
    uint32_t read_unique_id(bool autosense);
    uint32_t read_chip_id(bool autosense);

};
} // namespace samepletest
#endif // __FUSE_BLANK_HANDLE__
