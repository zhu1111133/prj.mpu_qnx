#ifndef UCMM_VPKGFUNCTIONMANAGER_VEHICLEPACKAGE_STUB_HPP
#define UCMM_VPKGFUNCTIONMANAGER_VEHICLEPACKAGE_STUB_HPP

#include "componentParameterRef.hpp"
#include "manifestparser.hpp"
#include "pkgmgr.hpp"
#include "stepmgr.hpp"
#include "submgr.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
using ManifestPath = String;

enum class VPkgFormat : std::uint8_t
{
    Unknown = 0,
    Zip = 1,
    Tar = 2,
};

class VPkg
{
public:
    using Ptr = std::unique_ptr<VPkg>;

    enum class Status : std::uint8_t
    {
        NotInitialized,
        Interrupted,
        NoOngoingCampaign,
        FailedWithCompleteFile,
        SucceededWithCompleteFile,
        FailedWithIncompleteFile,
        SucceededWithIncompleteFile,
    };

    VPkg(ComponentParameterRef& paraRef,
         PkgMgr::Ptr& pkgMgr,
         StepMgr& stepMgr,
         SubMgr& subMgr,
         const ARATypes::TransferIdType& transferId,
         UInt64 expectedBytes,
         UInt64 receivedBytes,
         UInt64 expectedBlock);

    virtual ~VPkg() = default;

    virtual Status getResultOfRecovery() const { return m_resultOfRecovery; }
    virtual void reopenVehiclePackage();
    virtual Bool openVehiclePackage();
    virtual void setTransferId(const ARATypes::TransferIdType& transferId) { m_transferId = transferId; }
    virtual void setExpectedBytes(std::uint64_t expectedBytes) { m_expectedBytes = expectedBytes; }
    virtual void setReceivedBytes(std::uint64_t receivedBytes) { m_receivedBytes = receivedBytes; }
    virtual void setExpectedBlock(std::uint64_t expectedBlock) { m_expectedBlock = expectedBlock; }
    virtual void setFileDescriptor(Int32 fileDescriptor) { m_fileDescriptor = fileDescriptor; }

    /* UT-only: production private methods exposed as public in this stub header
       to allow direct testing of extract(Tar/default) and checkAuthentication paths. */
    virtual Bool extract(VPkgFormat format);
    Bool extractTar() const;
    Bool extractZip() const;
    virtual Bool checkAuthentication();
    virtual Bool parseAndLoad();

private:
    ComponentParameterRef& m_paraRef;
    mnf_parser::ManifestParser m_manifestParser;
    ARATypes::TransferIdType m_transferId{};
    std::uint64_t m_expectedBytes{};
    std::uint64_t m_receivedBytes{};
    std::uint64_t m_expectedBlock{};
    Int32 m_fileDescriptor{};
    Status m_resultOfRecovery{Status::NotInitialized};
};

extern bool g_vpkgCheckAuthResult;

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
