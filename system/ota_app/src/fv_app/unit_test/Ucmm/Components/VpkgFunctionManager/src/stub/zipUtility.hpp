#ifndef UCMM_VPKGFUNCTIONMANAGER_ZIPUTILITY_STUB_HPP
#define UCMM_VPKGFUNCTIONMANAGER_ZIPUTILITY_STUB_HPP

#include "typesdefine.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace zip
{
inline bool& decompressResultStorage()
{
    static bool value = true;
    return value;
}

inline String& decompressInfoStorage()
{
    static String value = "ok";
    return value;
}

static bool& g_decompressResult = decompressResultStorage();
static String& g_decompressInfo = decompressInfoStorage();

inline int& decompressCallCountStorage()
{
    static int value = 0;
    return value;
}

inline int& decompressFailOnCallStorage()
{
    static int value = 0;
    return value;
}

static int& g_decompressCallCount = decompressCallCountStorage();
static int& g_decompressFailOnCall = decompressFailOnCallStorage();

class DecompressHandler
{
public:
    DecompressHandler(const String&, const String&) {}
    bool decompress() const
    {
        ++g_decompressCallCount;
        if (g_decompressFailOnCall > 0 && g_decompressCallCount == g_decompressFailOnCall) {
            return false;
        }
        return g_decompressResult;
    }
    bool decompress(const String&) const { return decompress(); }
    String getInfo() const { return g_decompressInfo; }
};

}  // namespace zip
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif
