#ifndef STUB_DATAIDENTIFIER_ETASPORT_H_
#define STUB_DATAIDENTIFIER_ETASPORT_H_

#include <string>
#include <initializer_list>
#include <tuple>
#include <memory>
#include <vector>

namespace ara {
namespace core {
    class StringView {
    public:
        StringView() = default;
        StringView(const char* str) : data_(str) {}
        StringView(const std::string& str) : data_(str) {}
        
        const char* data() const { return data_.c_str(); }
        size_t size() const { return data_.size(); }
        bool empty() const { return data_.empty(); }
        
    private:
        std::string data_;
    };

    class String {
    public:
        String() = default;
        String(const StringView& sv) : data_(sv.data()) {}
        String(const char* str) : data_(str) {}
        String(const std::string& str) : data_(str) {}
        
        String operator+(const std::string& other) const { 
            return String(data_ + other); 
        }
        
        const char* c_str() const { return data_.c_str(); }
        size_t size() const { return data_.size(); }
        bool empty() const { return data_.empty(); }
        
    private:
        std::string data_;
    };

    class InstanceSpecifier {
    public:
        InstanceSpecifier() = default;
        InstanceSpecifier(const String& path) : path_(path) {}
        
        const String& GetPath() const { return path_; }
        
    private:
        String path_;
    };

    template<typename T>
    class Future {
    public:
        Future() : value_() {}
        Future(const T& value) : value_(value) {}
        
        T get() const { return value_; }
        bool valid() const { return true; }
        void wait() const {}
        
    private:
        T value_;
    };

    template<typename T>
    class Promise {
    public:
        Promise() : value_() {}
        
        Future<T> get_future() { 
            return Future<T>(value_); 
        }
        
        void set_value(const T& value) {
            value_ = value;
        }
        
    private:
        T value_;
    };
} // namespace core

namespace diag {
    enum class ReentrancyType {
        kNot,
        kFull,
        kPartial
    };

    class MetaInfo {
    public:
        MetaInfo() = default;
        
        void SetValue(const std::string& key, const std::string& value) {
            // Stub implementation
        }
        
        std::string GetValue(const std::string& key) const {
            return ""; // Stub implementation
        }
    };

    class CancellationHandler {
    public:
        CancellationHandler() = default;
        
        bool IsCanceled() const {
            return false; // Stub implementation
        }
        
        void Cancel() {
            // Stub implementation
        }
    };
} // namespace diag
} // namespace ara

class DataIdentifier_ETASPort
{
public:
    struct Output {
        int value;
        
        Output() : value(0) {}
        Output(int val) : value(val) {}
        
        bool operator==(const Output& other) const {
            return value == other.value;
        }
    };
    
    DataIdentifier_ETASPort(ara::core::InstanceSpecifier instance, 
                           std::initializer_list<ara::diag::ReentrancyType> reentrancy) 
        : instance_(instance), reentrancy_types_(reentrancy) 
    {
        // Constructor implementation
    }
    
    virtual ~DataIdentifier_ETASPort() = default;
    
    virtual ara::core::Future<DataIdentifier_ETASPort::Output> Read(
        const ara::diag::MetaInfo& meta_info,
        ara::diag::CancellationHandler cancellation_handler) = 0;
    
    // Additional utility methods for testing
    ara::core::InstanceSpecifier GetInstance() const { return instance_; }
    const std::vector<ara::diag::ReentrancyType>& GetReentrancyTypes() const { 
        return reentrancy_types_; 
    }

protected:
    ara::core::InstanceSpecifier instance_;
    std::vector<ara::diag::ReentrancyType> reentrancy_types_;
};

#endif // STUB_DATAIDENTIFIER_ETASPORT_H_