#ifndef UCMM_VPKGFUNCTIONMANAGER_JSONSTORE_STUB_HPP
#define UCMM_VPKGFUNCTIONMANAGER_JSONSTORE_STUB_HPP

#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "configstorer.hpp"
#include "interface/json_storer_interface.h"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
namespace mnf_parser
{

constexpr const std::uint32_t MAXIMUM_CALLER_DEEPNESS = 32U;

inline bool& g_jsonStoreThrowInTry() { static bool v = false; return v; }

class JsonStorer final : public swupdate::json::JsonStorerInterface
{
public:
    enum class ParserState : std::uint8_t
    {
        STATE_PREFIX = 0U,
        STATE_UCM_ARRAY,
        STATE_DRIVER_NOTIFICATION_ARRAY,
        STATE_DRIVER_NOTIFICATION_OBJECT,
        STATE_UCMM_FALLBACK_ARRAY,
        STATE_ROLLOUT_QUALIFICATION_ARRAY,
        STATE_ROLLOUT_QUALIFICATION_OBJECT,
        STATE_SAFETY_POLICY_ARRAY,
        STATE_UCM_PROCESSING_ARRAY,
        STATE_UCM_PROCESSING_OBJECT,
        STATE_SOFTWARE_PACKAGE_STEP_ARRAY,
        STATE_SOFTWARE_PACKAGE_STEP_OBJECT,
        STATE_TRANSFER_ARRAY,
        STATE_TRANSFER_OBJECT,
        STATE_SOFTWARE_PACKAGE_ARRAY,
        STATE_SOFTWARE_PACKAGE_OBJECT
    };

    explicit JsonStorer(ComponentParameterRef& paraRef)
        : m_paraRef{paraRef}
    {
    }

    bool CreateAndEnterSubnodeArrayToObject(const char* name) noexcept override final;
    bool CreateAndEnterSubnodeObjectToObject(const char* name) noexcept override final;
    bool CreateAndEnterSubnodeObjectToArray() noexcept override final;
    bool AddStringToArray(const char* value) noexcept override final;
    bool AddStringToObject(const char* name, const char* value) noexcept override final;
    bool AddBoolToObject(const char* name, bool value) noexcept override final;
    bool AddDoubleToObject(const char* name, Double value) noexcept override final;
    bool AddInt32ToObject(const char* name, int32_t value) noexcept override final;
    bool CloseArrayAndLeaveSubnode() noexcept override final;
    bool CloseObjectAndLeaveSubnode() noexcept override final;

    bool CreateAndEnterSubnodeArrayToArray() noexcept override final { return true; }
    bool AddBoolToArray(bool) noexcept override final { return true; }
    bool AddDoubleToArray(Double) noexcept override final { return true; }
    bool AddInt32ToArray(int32_t) noexcept override final { return true; }
    bool AddNullToArray() noexcept override final { return true; }
    bool AddNullToObject(const char*) noexcept override final { return true; }

    bool push_state(ParserState new_state)
    {
        if (g_jsonStoreThrowInTry()) { throw 42; }
        if (m_stack_index >= MAXIMUM_CALLER_DEEPNESS - 1U) {
            return false;
        }
        m_mask_stack[m_stack_index] = m_parsed_mask;
        m_state_stack[m_stack_index] = m_parser_state;
        m_stack_index += 1U;
        m_parsed_mask = 0U;
        m_parser_state = new_state;
        return true;
    }

    bool pop_state()
    {
        if (g_jsonStoreThrowInTry()) { throw 42; }
        if (m_stack_index == 0U) {
            return false;
        }
        m_mask_stack[m_stack_index] = m_parsed_mask;
        m_stack_index -= 1U;
        m_parser_state = m_state_stack[m_stack_index];
        m_parsed_mask = m_mask_stack[m_stack_index];
        return true;
    }

    static String toString(ParserState value);

    ComponentParameterRef& m_paraRef;
    std::uint32_t m_parsed_mask{0U};
    Array<std::uint32_t, MAXIMUM_CALLER_DEEPNESS> m_mask_stack{};
    ParserState m_parser_state{ParserState::STATE_PREFIX};
    Array<ParserState, MAXIMUM_CALLER_DEEPNESS> m_state_stack{};
    std::size_t m_stack_index{0U};
};

}  // namespace mnf_parser
}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
