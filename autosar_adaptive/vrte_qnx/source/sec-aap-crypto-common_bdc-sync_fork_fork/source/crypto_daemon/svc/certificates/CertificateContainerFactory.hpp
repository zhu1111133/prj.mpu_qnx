//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef CERTIFICATECONTAINERFACTORY_HPP
#define CERTIFICATECONTAINERFACTORY_HPP

#include <map>
#include <memory>
#include <vector>

#include "CertificateContainer.hpp"
#include "ICertificateContainer.hpp"
#include "IpcCommonTypes.hpp"
#include "ara/core/instance_specifier.h"
#include "ara/core/result.h"
#include "certlib/ICertLib.hpp"

namespace svc
{
namespace crypto
{
namespace certstore
{
class CertificateContainerFactory
{
public:
    static CertificateContainerFactory& GetInstance();
    bool init(const std::string&);

    ara::core::Result<std::reference_wrapper<ICertificateContainer>>
    Get(ara::crypto::ipc::crypto_providers::CryptoProviderId cryptoProviderHandle) const;

    // delete copy and move constructors and assign operators
    CertificateContainerFactory(CertificateContainerFactory const&) = delete;
    CertificateContainerFactory(CertificateContainerFactory&&) = delete;
    CertificateContainerFactory& operator=(CertificateContainerFactory const&) = delete;
    CertificateContainerFactory& operator=(CertificateContainerFactory&&) = delete;

    // handle manipulation utils
    const ICertificateIOIHandleIdUtils& GetHandleUtils() const
    {
        return *mHandleUtils;
    };

protected:
    CertificateContainerFactory();

    ~CertificateContainerFactory() = default;

private:
    std::vector<std::unique_ptr<ICertificateContainer>> mCertContainer;
    std::map<ara::crypto::ipc::crypto_providers::CryptoProviderId, ICertificateContainer&>
        mCertContainerByCryptoProviderHandle;

    // non-static data members are initialized in the order they were declared in the class
    // definition
    ICertLib::Sptr mCertLib;
    ICertManagerConfig& mConfig;
    std::shared_ptr<certstore::IMemoryManager> mMemoryManager;
    std::shared_ptr<IRamCertContainer> mRamCertContainer;
    std::shared_ptr<ICertSlotManager> mCertSlotManager;
    std::shared_ptr<ICertificateIOIHandleIdUtils> mHandleUtils;
};

} // namespace certstore
} // namespace crypto
} // namespace svc

#endif /* CERTIFICATECONTAINERFACTORY_HPP */
