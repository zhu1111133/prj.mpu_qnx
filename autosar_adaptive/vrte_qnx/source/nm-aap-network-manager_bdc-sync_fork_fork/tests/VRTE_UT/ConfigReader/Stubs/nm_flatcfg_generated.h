#ifndef FLATBUFFERS_GENERATED_NMFLATCFG_NMFLATBUFFER_H_
#define FLATBUFFERS_GENERATED_NMFLATCFG_NMFLATBUFFER_H_

#include "gmock/gmock.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "ara/core/result.h"
#include "flatcfg/flatcfg_error.h"

namespace flatbuffers {

// for flatbuffers::String
typedef ara::core::String String;

namespace vrte {

struct NM {
    NM(){

    }
};
}  // namespace vrte
}  // namespace flatbuffers

////////////////////////////////////////////////////////////
// Stub for flatcfg.h
// FlatCfg(const flatbuffers::vrte::NM&)
// Since the argument is no longer a template, it needs to be defined in the middle
namespace flatcfg
{
namespace testing
{
class Stub_Flatcfg
{
public:
    MOCK_METHOD0(getSwClusterList, ara::core::Result<ara::core::Vector<ara::core::String>>());

    MOCK_METHOD1(load, ara::core::Result<std::shared_ptr<void>>(const ara::core::String& SwClusterName));
};

} // namespace testing

class FlatCfg
{
public:
    FlatCfg(const flatbuffers::vrte::NM&)
    {
    }
    ara::core::Result<ara::core::Vector<ara::core::String>> getSwClusterList()
    {
        return m_Flatcfg->getSwClusterList();
    }
    ara::core::Result<std::shared_ptr<void>> load(const ara::core::String& SwClusterName)
    {
        return m_Flatcfg->load(SwClusterName);
    }

    static testing::Stub_Flatcfg* m_Flatcfg;
};

} // namespace flatcfg
// Stub for flatcfg.h
////////////////////////////////////////////////////////////

namespace NMFlatBuffer
{
class NMEcuCfg
{
public:
    NMEcuCfg(){}
};

inline const NMFlatBuffer::NMEcuCfg *GetNMEcuCfg(const void *buf) {
    return (const NMEcuCfg*)buf;
}

}  // namespace NMFlatBuffer


#endif  // FLATBUFFERS_GENERATED_NMFLATCFG_NMFLATBUFFER_H_
