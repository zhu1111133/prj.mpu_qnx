// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// Copyright © 2020 Robert Bosch GmbH, ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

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
