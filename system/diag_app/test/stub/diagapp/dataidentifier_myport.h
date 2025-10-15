#include <string>
#include <initializer_list>

namespace ara {
namespace core {
    class StringView {
    public:
        StringView() = default;
        StringView(const char* str) {}
        StringView(const std::string& str) {}
    };

    class String {
    public:
        String() = default;
        String(const StringView& sv) {}
        String operator+(const std::string& other) const { return String(); }
    };

    class InstanceSpecifier {
    public:
        InstanceSpecifier() = default;
        InstanceSpecifier(const String& path) {}
    };

    template<typename T>
    class Future {
    public:
        Future() = default;
    };

    template<typename T>
    class Promise {
    public:
        Promise() = default;
        Future<T> get_future() { return Future<T>(); }
        void set_value(const T& value) {}
    };
}

namespace diag {
    enum class ReentrancyType {
        kNot
    };

    class MetaInfo {
    public:
        MetaInfo() = default;
    };

    class CancellationHandler {
    public:
        CancellationHandler() = default;
    };
}
}

namespace std {
    struct ignore_t {
        template<typename T>
        const ignore_t& operator=(const T&) const { return *this; }
    };
    static const ignore_t ignore{};
}

class DataIdentifier_MyPort
{
public:
    struct Output {
        int value;
    };
    
    // Add constructor that matches the calling code
    DataIdentifier_MyPort(ara::core::InstanceSpecifier instance, std::initializer_list<ara::diag::ReentrancyType> reentrancy) {}

    virtual ~DataIdentifier_MyPort() = default;
    virtual ara::core::Future<DataIdentifier_MyPort::Output> Read(
        const ara::diag::MetaInfo& meta_info,
        ara::diag::CancellationHandler cancellation_handler) = 0;
};

