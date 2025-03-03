#define STM_LOG_CONTEXT ALL

#include "logging.hpp"

#include "updatepersistency.hpp"

#include "fgutils.hpp"
#include "persistency/ipersistencyhandler.hpp"
#include "processconfig.hpp"
#include "stringutils.hpp"


namespace stm
{
namespace eh
{

CUpdatePersistency::CUpdatePersistency(persistency::CIPersistencyHandler& f_persistency)
: m_persistency(f_persistency)
{
}

bool CUpdatePersistency::isUpdateSessionActive() const
{
    LOG_DEBUG;
    bool ret{false};

    std::string val;
    if (!m_persistency.ReadFromFile(PER_KEY_CLONE_STATE, val))
    {
        LOG_ERROR << "Error reading " << quote(PER_KEY_CLONE_STATE);
        return false;
    }

    ret = (val == PER_VALUE_UPDATE_SESSION_ACTIVE);

    return ret;
}

void CUpdatePersistency::store(bool f_updateActive)
{
    if (!m_persistency.WriteToFile(PER_KEY_CLONE_STATE, f_updateActive ? PER_VALUE_UPDATE_SESSION_ACTIVE
                                                                          : PER_VALUE_UPDATE_SESSION_INACTIVE))
    {
        LOG_ERROR << "Error writing " << quote(PER_KEY_CLONE_STATE);
    }

    std::ignore = m_persistency.Flush();
}

bool CUpdatePersistency::isInitPerSuccess()
{
    return m_persistency.IsInitializedSuccess();
}

}  // namespace eh
}  // namespace stm

