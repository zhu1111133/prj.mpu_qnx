#ifndef UCMM_VPKGFUNCTIONMANAGER_JSON_STORER_INTERFACE_STUB_H
#define UCMM_VPKGFUNCTIONMANAGER_JSON_STORER_INTERFACE_STUB_H

#include "typesdefine.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace json
{
class JsonStorerInterface
{
public:
    virtual ~JsonStorerInterface() = default;
    virtual bool CreateAndEnterSubnodeArrayToObject(const char* name) noexcept = 0;
    virtual bool CreateAndEnterSubnodeObjectToObject(const char* name) noexcept = 0;
    virtual bool CreateAndEnterSubnodeObjectToArray() noexcept = 0;
    virtual bool CreateAndEnterSubnodeArrayToArray() noexcept = 0;
    virtual bool AddStringToArray(const char* value) noexcept = 0;
    virtual bool AddStringToObject(const char* name, const char* value) noexcept = 0;
    virtual bool AddBoolToArray(bool value) noexcept = 0;
    virtual bool AddBoolToObject(const char* name, bool value) noexcept = 0;
    virtual bool AddDoubleToArray(Double value) noexcept = 0;
    virtual bool AddDoubleToObject(const char* name, Double value) noexcept = 0;
    virtual bool AddInt32ToArray(int32_t value) noexcept = 0;
    virtual bool AddInt32ToObject(const char* name, int32_t value) noexcept = 0;
    virtual bool AddNullToArray() noexcept = 0;
    virtual bool AddNullToObject(const char* name) noexcept = 0;
    virtual bool CloseArrayAndLeaveSubnode() noexcept = 0;
    virtual bool CloseObjectAndLeaveSubnode() noexcept = 0;
};

enum JsonError
{
    JSON_NO_ERROR = 0,
    JSON_PARSE_ERROR = 1,
};

}  // namespace json
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif
