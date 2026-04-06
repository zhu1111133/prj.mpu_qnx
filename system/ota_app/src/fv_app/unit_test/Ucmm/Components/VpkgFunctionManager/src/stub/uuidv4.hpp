#ifndef UCMM_VPKGFUNCTIONMANAGER_UUIDV4_STUB_HPP
#define UCMM_VPKGFUNCTIONMANAGER_UUIDV4_STUB_HPP

#include "aratypes.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace utl
{

class UUIDv4
{
public:
    bosch::bsw::ucmm::ARATypes::TransferIdType getId() const
    {
        bosch::bsw::ucmm::ARATypes::TransferIdType tid{};
        tid[0] = 0xA5U;
        tid[1] = 0x5AU;
        tid[2] = 0x01U;
        return tid;
    }
};

}  // namespace utl
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif
