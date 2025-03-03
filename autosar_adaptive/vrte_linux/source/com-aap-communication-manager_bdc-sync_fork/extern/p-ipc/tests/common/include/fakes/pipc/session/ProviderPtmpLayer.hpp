#define ProviderPtmpLayer ProviderPtmpLayer_Real
#include "pipc/session/ProviderPtmpLayer.hpp"
#undef ProviderPtmpLayer

namespace pipc
{
namespace session
{
class ProviderPtmpLayer : public ProviderPtmpLayer_Real
{
public:
    template<size_t NLayer,
             typename TMsg,
             size_t NEndpoints,
             typename T0,
             typename T1,
             typename T2,
             typename T3,
             typename T4,
             typename T5,
             typename T6,
             typename T7>
    inline ReturnCode receive(protocol::PtmpEndpoint<NEndpoints, T0, T1, T2, T3, T4, T5, T6, T7>&, TMsg&, Socket&)
    {
        return ReturnCode::kOk;
    }
};
} // namespace session
} // namespace pipc
