#ifndef PKGFUNCTIONMANAGER_JSONHELPER_STUB_HPP
#define PKGFUNCTIONMANAGER_JSONHELPER_STUB_HPP

#include "test_types.hpp"

namespace Poco
{
namespace JSON
{
template <typename T>
class Ptr
{
public:
	Ptr() = default;
	explicit Ptr(std::shared_ptr<T> impl)
		: m_impl(std::move(impl))
	{
	}

	bool isNull() const { return !m_impl; }
	T* operator->() const { return m_impl.get(); }
	T& operator*() const { return *m_impl; }

private:
	std::shared_ptr<T> m_impl{};
};

class Object
{
public:
	using Ptr = JSON::Ptr<Object>;
};

class Array
{
public:
	using Ptr = JSON::Ptr<Array>;
	using Container = std::vector<Object::Ptr>;

	Container::iterator begin() { return m_items.begin(); }
	Container::iterator end() { return m_items.end(); }
	Container::const_iterator begin() const { return m_items.begin(); }
	Container::const_iterator end() const { return m_items.end(); }

private:
	Container m_items;
};
}  // namespace JSON
}  // namespace Poco

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace util
{
namespace json
{
using Array = Poco::JSON::Array;

inline Poco::JSON::Object::Ptr parse(std::istream&)
{
	return Poco::JSON::Object::Ptr(std::make_shared<Poco::JSON::Object>());
}

template <typename T>
inline Poco::JSON::Object::Ptr extract(const T&)
{
	return Poco::JSON::Object::Ptr(std::make_shared<Poco::JSON::Object>());
}

inline Poco::JSON::Object::Ptr getObject(const Poco::JSON::Object::Ptr&, const String&)
{
	return Poco::JSON::Object::Ptr(std::make_shared<Poco::JSON::Object>());
}

inline Poco::JSON::Array::Ptr getArray(const Poco::JSON::Object::Ptr&, const String&)
{
	return Poco::JSON::Array::Ptr(std::make_shared<Poco::JSON::Array>());
}

inline UInt64 getUInt64(const Poco::JSON::Object::Ptr&, const String&)
{
	return 0U;
}

inline String get(const Poco::JSON::Object::Ptr&, const String&)
{
	return "";
}
}  // namespace json
}  // namespace util
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif
