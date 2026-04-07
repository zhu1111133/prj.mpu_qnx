#ifndef PKGFUNCTIONMANAGER_ZIPUTILITY_STUB_HPP
#define PKGFUNCTIONMANAGER_ZIPUTILITY_STUB_HPP

#include "test_types.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace zip
{
namespace stub_state
{
inline bool decompressResult = true;
inline bool decompressNameResult = true;

inline void reset()
{
    decompressResult = true;
    decompressNameResult = true;
}
}  // namespace stub_state

class DecompressHandler
{
public:
	DecompressHandler(const String&, const String&)
	{
	}

	bool decompress() const
	{
		return stub_state::decompressResult;
	}

	bool decompress(const String&) const
	{
		return stub_state::decompressNameResult;
	}

	String getInfo() const
	{
		return "ok";
	}
};
}  // namespace zip
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif
