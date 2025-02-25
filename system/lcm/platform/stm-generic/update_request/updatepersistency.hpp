#ifndef UPDATEPERSISTENCY_HPP_INCLUDED
#define UPDATEPERSISTENCY_HPP_INCLUDED

#include <string>
#include <vector>


namespace stm
{

namespace persistency
{
class CIPersistencyHandler;
}

namespace eh
{

/// @brief This class shall make accessing the persisted SOTA values
///        easier to store and receive.
class CUpdatePersistency
{
public:
    /// @brief Constructor
    ///
    /// @param f_persistency    Reference to PersistencyManager
    explicit CUpdatePersistency(persistency::CIPersistencyHandler& f_persistency);

    /// @brief Check if an update session is activated in persistency.
    ///
    /// @return                 returns false, if no update session persisted OR if
    ///                         reading from persistency failed.
    bool isUpdateSessionActive() const;

    /// @brief Clear stored verify step fg list and unset active update session.
    ///
    /// @param f_updateActive   Whether an active update session shall be persisted.
    void store(bool f_updateActive);

    /// @brief Check if persistency is initialized successfully
    ///
    /// @return Result of persistency initialization.
    bool isInitPerSuccess();

protected:
    // Reference to PersistencyHandler
    persistency::CIPersistencyHandler& m_persistency;
};

}  // namespace eh
}  // namespace stm


#endif  // UPDATEPERSISTENCY_HPP_INCLUDED
