#ifndef LCM_CLIENT_INC_PROTOBUF_CLIENT_PB_CLIENT_H_
#define LCM_CLIENT_INC_PROTOBUF_CLIENT_PB_CLIENT_H_
#include <memory>

#include "utils/PrdFdbus.h"

#include "factory/PowerModeReceiver.hpp"

namespace prd
{
namespace lcm
{

class FdbusSusdClient;
class LcmClientCb;

class PBClient : public PowerModeReceiver
{
public:
    PBClient(const char *name);
    virtual ~PBClient();

    void SetCb(LcmClientCb *cb) override;
    void init(CBaseWorker &worker) override;    
    void start() override;
    void stop() override;
    void ResetSoc(const std::string &name) override;
    bool Connected() const override;

private:
    std::string name_;
    std::unique_ptr<FdbusSusdClient> psusd_client_;
};

}  // namespace lcm
}  // namespace prd

#endif /* LCM_CLIENT_INC_PROTOBUF_CLIENT_PB_CLIENT_H_ */
