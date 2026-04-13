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

namespace stub_state
{
inline bool parseNull = false;
inline bool extractNull = false;
inline bool getObjectNull = false;
inline bool getArrayNull = false;
inline std::vector<Poco::JSON::Object::Ptr> arrayItems{};
inline std::map<String, String> getMap{};
inline std::map<String, UInt64> getUInt64Map{};
inline std::function<bool()> extractNullFunc{};
inline std::function<bool()> getArrayNullFunc{};

inline void reset()
{
    parseNull = false;
    extractNull = false;
    getObjectNull = false;
    getArrayNull = false;
    arrayItems.clear();
    getMap.clear();
    getUInt64Map.clear();
    extractNullFunc = nullptr;
    getArrayNullFunc = nullptr;
}
}  // namespace stub_state

inline Poco::JSON::Object::Ptr parse(std::istream&)
{
	if (stub_state::parseNull) { return {}; }
	return Poco::JSON::Object::Ptr(std::make_shared<Poco::JSON::Object>());
}

template <typename T>
inline Poco::JSON::Object::Ptr extract(const T&)
{
	if (stub_state::extractNull) { return {}; }
	if (stub_state::extractNullFunc && stub_state::extractNullFunc()) { return {}; }
	return Poco::JSON::Object::Ptr(std::make_shared<Poco::JSON::Object>());
}

inline Poco::JSON::Object::Ptr getObject(const Poco::JSON::Object::Ptr&, const String&)
{
	if (stub_state::getObjectNull) { return {}; }
	return Poco::JSON::Object::Ptr(std::make_shared<Poco::JSON::Object>());
}

inline Poco::JSON::Array::Ptr getArray(const Poco::JSON::Object::Ptr&, const String&)
{
	if (stub_state::getArrayNull) { return {}; }
	if (stub_state::getArrayNullFunc && stub_state::getArrayNullFunc()) { return {}; }
	auto arr = std::make_shared<Poco::JSON::Array>();
	for (const auto& item : stub_state::arrayItems) {
		arr->m_items.push_back(item);
	}
	return Poco::JSON::Array::Ptr(arr);
}

inline UInt64 getUInt64(const Poco::JSON::Object::Ptr&, const String& key)
{
	auto it = stub_state::getUInt64Map.find(key);
	return it != stub_state::getUInt64Map.end() ? it->second : 0U;
}

inline String get(const Poco::JSON::Object::Ptr&, const String& key)
{
	auto it = stub_state::getMap.find(key);
	return it != stub_state::getMap.end() ? it->second : String{};
}
}  // namespace json
}  // namespace util
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif
