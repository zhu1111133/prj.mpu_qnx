/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_SD_APP_HPP
#define PIPC_SD_APP_HPP

#include "Runtime.hpp"

namespace pipc
{
namespace sd
{
/**
 * @brief Class for a PIPC app with a SD Runtime.
 *
 * The class acts as a wrapper of a PIPC app.
 * It handles registration of the component upon construction and unregistration upon destruction.
 * Additionally it executes a thread synchronization upon unregistration to allow safe deconstruction in case
 * of concurrent message reception.
 */
template<typename TApp>
class App : public TApp
{
public:
    /**
     * @brief Construct the App object.
     *
     * This mechanism constructs the original TApp object and
     * then triggers registration at the runtime.
     *
     * @todo
     * Are we publishing protected and private constructors of the base class?
     */
    template<typename... TArgs>
    App(TArgs&&... args) : TApp(std::forward<TArgs>(args)...)
    {
        this->doRegistration();
    }

    /**
     * @brief Destroy the App object.
     *
     * This mechanism handles unregistration at the runtime first and then
     * continues with TApp's destruction.
     */
    ~App()
    {
        this->doUnregistration();
        // TODO: This will fail if the app has not been instantiated with a SD runtime.
        Runtime& runtime = *reinterpret_cast<Runtime*>(&this->runtime_);
        runtime.threadSync();
    }
};

} // namespace sd
} // namespace pipc

#endif // PIPC_SD_APP_HPP
