//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#define private public
#define protected public
#include "pipc/shmem/MappedPtr.hpp"
#undef private
#undef protected

using namespace pipc;
using namespace shmem;

using User_MappedPtr = shmem::MappedPtr<int>;
class UserMappedPtr
{
public:
    User_MappedPtr mappedPtr;
    mode_t mode;
    size_t size;
    int oflag;

    void user_init(const utils::StringView& name)
    {
        mappedPtr.init(name);
    }

    void user_createNameFlag()
    {
        mappedPtr.create(mode, 0);
    }

    void user_createNameFlagSize()
    {
        mappedPtr.create(mode, 0);
    }

    void user_open()
    {
        mappedPtr.open();
    }

    void user_getConst() const
    {
        mappedPtr.get();
    }

    void user_getNonConst()
    {
        mappedPtr.get();
    }

    int user_operatorStarConst() const
    {
        return *mappedPtr;
    }

    int user_operatorStarNonConst()
    {
        return *mappedPtr;
    }

    void user_operatorArrowConst() const
    {
        mappedPtr.operator->();
    }

    void user_operatorArrowNonConst()
    {
        mappedPtr.operator->();
    }

    int user_getFdConst() const
    {
        return mappedPtr.getFd();
    }

    int user_getFdNonConst()
    {
        return mappedPtr.getFd();
    }
};
