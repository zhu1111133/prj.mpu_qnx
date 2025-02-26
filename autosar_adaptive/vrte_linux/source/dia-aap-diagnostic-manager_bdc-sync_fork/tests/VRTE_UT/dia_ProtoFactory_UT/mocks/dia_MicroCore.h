/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_VRTE_UT
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_DIA_MICROCORE_H_INCLUDED
#define DIA_UCORE_DIA_MICROCORE_H_INCLUDED

#include "gmock/gmock.h"

#include <dia_types.h>
#include <dia_EventHandler.h>
#include <dia_Factory.h>

namespace dia {
namespace ukernel {

class MicroCore
{
public:
    static MicroCore* getInstance() {
        if (mpInstance == nullptr)
        {
            mpInstance = new MicroCore();
        }
        return mpInstance;
    }
    static void setExternalEventHandler(EventHandler*) {}
    tDiaResult postEvent(std::shared_ptr<Event>&) { return dia::DIA_SUCCESS; }
    static MicroCore* mpInstance;

    MOCK_CONST_METHOD0( getFactory, Factory*() );
};

MicroCore* getInstanceOfMicroCore();

} // namespace ukernel
} // namespace dia

#endif // DIA_UCORE_DIA_MICROCORE_H_INCLUDED
