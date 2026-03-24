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
class DecompressHandler
{
public:
	DecompressHandler(const String&, const String&)
	{
	}

	bool decompress() const
	{
		return true;
	}

	bool decompress(const String&) const
	{
		return true;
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
