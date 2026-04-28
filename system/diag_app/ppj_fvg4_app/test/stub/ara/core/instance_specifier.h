#ifndef ARA_CORE_INSTANCE_SPECIFIER_H_
#define ARA_CORE_INSTANCE_SPECIFIER_H_

#include <string>

namespace ara {
namespace core {


class StringView {
public:
    StringView() = default;
    StringView(const char* str) : str_(str) {}
    StringView(const std::string& str) : str_(str.c_str()) {}
private:
    const char* str_;
};


class String {
public:
    String() = default;
    String(const String&) = default;
    String& operator=(const String&) = default;
    String(const StringView& sv) {}
    String(const char* s) {}
    String(const std::string& s) {}
    String operator+(const std::string& other) const { return String(); }
    String operator+(const char* other) const { return String(); }
};

class InstanceSpecifier {
public:
    InstanceSpecifier() = default;
    InstanceSpecifier(const String& path) {}
    InstanceSpecifier(const char* path) {}
};

}  // namespace core
}  // namespace ara

#endif // ARA_CORE_INSTANCE_SPECIFIER_H_
