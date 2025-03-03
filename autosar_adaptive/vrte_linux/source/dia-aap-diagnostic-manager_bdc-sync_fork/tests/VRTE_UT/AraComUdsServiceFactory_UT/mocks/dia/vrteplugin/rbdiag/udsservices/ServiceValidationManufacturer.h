/*!
 * \file
 *
 * \brief      ServiceValidationManufacturer class header.
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    tests/VRTE_UT
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SERVICEVALIDATIONMANUFACTURER_H_
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SERVICEVALIDATIONMANUFACTURER_H_

#include <dia/vrteplugin/rbdiag/udsservices/IActivatable.h>
#include <dia/vrteplugin/rbdiag/udsservices/IUdsServiceHandlerWrapper.h>
#include <ara/core/string.h>

namespace dia {
namespace vrteplugin {
namespace rbdiag {
namespace udsservices {

class ServiceValidationManufacturer
    : public IActivatable
{
public:
    ServiceValidationManufacturer(std::shared_ptr<IUdsServiceHandlerWrapper>, ara::core::String) {};
    virtual ~ServiceValidationManufacturer() {};

    virtual dia::tDiaResult activate() { return DIA_SUCCESS; }
    virtual dia::tDiaResult deactivate() { return DIA_SUCCESS; }

private:
    std::shared_ptr<IUdsServiceHandlerWrapper> m_processProxy;
    ara::core::String                          m_araDiagInstanceSpecifier;
    uint8_t                                    m_requestType;
};

} // namespace udsservices
} // namespace rbdiag
} // namespace vrteplugin
} // namespace dia

#endif // include protection
