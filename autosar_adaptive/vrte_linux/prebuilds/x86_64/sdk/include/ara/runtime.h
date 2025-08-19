/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef ARA_RUNTIME_HPP_INCLUDED
#define ARA_RUNTIME_HPP_INCLUDED

#include <string>

namespace ara
{
/**
 * @brief Legacy runtime in the ara namespace.
 */
class Runtime
{
public:
    /**
     * @brief Initializes the pipc::sd::Runtime with the given name.
     *
     * It is mainly used for standalone use cases which are not using EXM. Ideal case is to use EXM, which will set
     * PROCESSIDENTIFIER env variable, and this call to ara::Runtime::GetInstance() is no longer necessary.
     */
    static Runtime& GetInstance(const std::string& name = {});
};

} // namespace ara

#endif
