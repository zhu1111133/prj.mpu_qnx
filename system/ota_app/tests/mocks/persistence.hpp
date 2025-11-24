/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2025 by Bosch Global Software Technologies Company Limited. 
/// All rights reserved.
/// ==============================================================================

/// @brief
/// @copyright  Bosch Global Software Technologies Company Limited
/// @author             Nguyen Huu Nghia (MS/EDS12-XC)
/// @remarks

#pragma once
#include "mock_core_base.hpp"
#include <unordered_map>
#include <variant>

namespace bosch { namespace bsw { namespace swupdate { namespace per {

using ValueVariant = std::variant<bosch::bsw::String, UInt8, UInt16, UInt32, Bool>;

class Persistence {
public:
    using Ptr = std::shared_ptr<Persistence>;
    explicit Persistence(const bosch::bsw::String&){ }
    virtual ~Persistence() = default;
    virtual bosch::bsw::String GetValue(const bosch::bsw::String& k, const bosch::bsw::String& def)=0;
    virtual UInt8  GetValue(const bosch::bsw::String& k, UInt8  def)=0;
    virtual UInt16 GetValue(const bosch::bsw::String& k, UInt16 def)=0;
    virtual UInt32 GetValue(const bosch::bsw::String& k, UInt32 def)=0;
    virtual Bool   GetValue(const bosch::bsw::String& k, Bool   def)=0;

    virtual Bool StoreValue(const bosch::bsw::String& k, const bosch::bsw::String& v)=0;
    virtual Bool StoreValue(const bosch::bsw::String& k, UInt8  v)=0;
    virtual Bool StoreValue(const bosch::bsw::String& k, UInt16 v)=0;
    virtual Bool StoreValue(const bosch::bsw::String& k, UInt32 v)=0;
    virtual Bool StoreValue(const bosch::bsw::String& k, Bool   v)=0;
};

class JsonPersistence : public Persistence {
public:
    using Ptr = std::shared_ptr<JsonPersistence>;
    explicit JsonPersistence(const bosch::bsw::String& n):Persistence(n){}
    bosch::bsw::String GetValue(const bosch::bsw::String& k, const bosch::bsw::String& def) override {
        auto it=store_.find(k); if(it==store_.end()) return def;
        if(auto p=std::get_if<bosch::bsw::String>(&it->second)) return *p; return def;
    }
    UInt8  GetValue(const bosch::bsw::String& k, UInt8  def) override {
        auto it=store_.find(k); if(it==store_.end()) return def;
        if(auto p=std::get_if<UInt8>(&it->second)) return *p; return def;
    }
    UInt16 GetValue(const bosch::bsw::String& k, UInt16 def) override {
        auto it=store_.find(k); if(it==store_.end()) return def;
        if(auto p=std::get_if<UInt16>(&it->second)) return *p; return def;
    }
    UInt32 GetValue(const bosch::bsw::String& k, UInt32 def) override {
        auto it=store_.find(k); if(it==store_.end()) return def;
        if(auto p=std::get_if<UInt32>(&it->second)) return *p; return def;
    }
    Bool   GetValue(const bosch::bsw::String& k, Bool def) override {
        auto it=store_.find(k); if(it==store_.end()) return def;
        if(auto p=std::get_if<Bool>(&it->second)) return *p; return def;
    }

    Bool StoreValue(const bosch::bsw::String& k, const bosch::bsw::String& v) override { store_[k]=v; return true; }
    Bool StoreValue(const bosch::bsw::String& k, UInt8  v) override { store_[k]=v; return true; }
    Bool StoreValue(const bosch::bsw::String& k, UInt16 v) override { store_[k]=v; return true; }
    Bool StoreValue(const bosch::bsw::String& k, UInt32 v) override { store_[k]=v; return true; }
    Bool StoreValue(const bosch::bsw::String& k, Bool   v) override { store_[k]=v; return true; }

private:
    std::unordered_map<bosch::bsw::String, ValueVariant> store_;
};

}}}} // namespaces