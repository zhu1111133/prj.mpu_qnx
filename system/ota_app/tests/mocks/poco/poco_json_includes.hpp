#pragma once
#include <string>
#include <memory>

namespace Poco {

namespace Dynamic {
class Var {
public:
    Var() = default;
    Var(const char*) {}
    Var(const std::string&) {}
    template<typename T> Var(const T&) {}
    std::string toString() const { return {}; }
    bool isEmpty() const { return true; }
};
class DynamicStruct {
public:
    bool empty() const { return true; }
};
} // namespace Dynamic


namespace JSON {

class Array {
public:
    using Ptr = std::shared_ptr<Array>;
    Array() = default;
    void add(int) {}
};

class JSON {
public:
    static std::string stringify(const Dynamic::Var&) { return {}; }
};

class ParseHandler {
public:
    virtual ~ParseHandler() = default;
    virtual void reset() {}
};

class Parser {
public:
    Parser() = default;
    void reset() {}
    Dynamic::Var parse(const std::string&) { return {}; }
};

class Query {
public:
    explicit Query(const Dynamic::Var&) {}
    Dynamic::Var find(const std::string&) const { return {}; }
};

} // namespace JSON
} // namespace Poco