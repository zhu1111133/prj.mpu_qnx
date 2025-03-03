#ifndef SRC_APP_LAUNCHER_INC_APL_IAPPLICATIONINSTANCE_HPP_
#define SRC_APP_LAUNCHER_INC_APL_IAPPLICATIONINSTANCE_HPP_

namespace prd
{

namespace apl
{
class IOperation;

class IApplicationInstance
{
public:
    virtual ~IApplicationInstance() noexcept = default;

    virtual bool initiate_start(IOperation& operation) = 0;
    virtual bool initiate_stop(IOperation& operation) = 0;

};
}
}

#endif /* SRC_APP_LAUNCHER_INC_APL_IAPPLICATIONINSTANCE_HPP_ */
