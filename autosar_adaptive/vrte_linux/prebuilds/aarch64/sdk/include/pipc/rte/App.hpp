/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_RTE_APP_HPP
#define PIPC_RTE_APP_HPP

#include "StandaloneRuntime.hpp"

namespace pipc
{
namespace rte
{
/**
 * @brief Class for a PIPC app within the RTE.
 *
 * The class acts as a wrapper of a PIPC app.
 * It handles registration of the component upon construction and unregistration upon destruction.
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
    }
};


} // namespace rte
} // namespace pipc

#endif // PIPC_RTE_APP_HPP
