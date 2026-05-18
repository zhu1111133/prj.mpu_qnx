#ifndef UCMM_VPKGFUNCTIONMANAGER_TARWRAPPER_STUB_HPP
#define UCMM_VPKGFUNCTIONMANAGER_TARWRAPPER_STUB_HPP

#include "typesdefine.hpp"
#include <stdexcept>

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace arc
{

inline int& g_tarExtractCallCount() { static int v = 0; return v; }
inline int& g_tarExtractThrowOnCall() { static int v = 0; return v; }

class TarWrapper
{
public:
    static void extractGlob(const String&, const String&, const String&)
    {
        g_tarExtractCallCount()++;
        if (g_tarExtractThrowOnCall() > 0 && g_tarExtractCallCount() == g_tarExtractThrowOnCall()) {
            throw std::runtime_error("tar extract failure");
        }
    }
};
}  // namespace arc
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif
