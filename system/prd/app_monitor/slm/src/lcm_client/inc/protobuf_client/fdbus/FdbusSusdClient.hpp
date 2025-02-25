#ifndef LCM_CLIENT_INC_FDBUS_SUSD_CLIENT_H_
#define LCM_CLIENT_INC_FDBUS_SUSD_CLIENT_H_
#include <memory>

#include <CBaseClient.h>
#include <CFdbProtoMsgBuilder.h>

#include "utils/PrdFdbus.h"

#include "com.bosch.cm.housekeeping.susdif.pb.h"

namespace prd
{
namespace lcm
{

using namespace com::bosch::cm::housekeeping;

// INFO: in w3, qac can't pass through when 'using namespace' is used
#ifdef FDBUS_VERSION_5_4
using namespace ipc::fdbus;
#endif

class LcmClientCb;

/**
* This class is used for inc message handling based on FDbus
*/
class FdbusSusdClient : public CBaseClient
{
public:
    FdbusSusdClient(const char *name, CBaseWorker *worker);
    virtual ~FdbusSusdClient() = default;

    void setCb(LcmClientCb *cb);

    void send_shutdown_request(const CFdbProtoMessage &request);

protected:

    /**
    * <called when connected to the server>
    *
    * @param[i] <sid> <session id>
    * @param[i] <is_first> <true when it is the first session to create>
    * @return <void>
    * @throw <none>
    *
    * @pre <fdbus has been started>
    * @post <none>
    * @bug <none>
    */
    void onOnline(const CFdbOnlineInfo &info) override;

    /**
    * <called when disconnected from server>
    *
    * @param[i] <sid> <session id>
    * @param[i] <is_last> <true when it is the last session to be destroyed>
    * @return <void>
    * @throw <none>
    *
    * @pre <fdbus has been started>
    * @post <none>
    * @bug <none>
    */
    void onOffline(const CFdbOnlineInfo &info) override;

    /**
    * <called when events broadcasted from server is received>
    *
    * @param[io] <msg_ref> <reference to a message>
    * @return <void>
    * @throw <none>
    *
    * @pre <fdbus has been started>
    * @post <none>
    * @bug <none>
    */
    void onBroadcast(CBaseJob::Ptr &msg_ref) override;

    /**
    * <Implemented by either client or server: called when
    *      CBaseMessage::reply() is called by the sender>
    *
    * @param[io] <msg_ref> <reference to a message>
    * @return <void>
    * @throw <none>
    *
    * @pre <fdbus has been started>
    * @post <none>
    * @bug <none>
    */
    void onReply(CBaseJob::Ptr &msg_ref) override;

    /**
    * <Implemented by either client or server: called when
    *      CBaseMessage::status() is called by the sender>
    *
    * @param[io] <msg_ref> <reference to a message>
    * @param[i] <error_code> <reference to a message>
    * @param[i] <msg_ref> <reference to a message>
    * @return <void>
    * @throw <none>
    *
    * @pre <fdbus has been started>
    * @post <none>
    * @bug <none>
    */
    void onStatus(CBaseJob::Ptr &msg_ref
                  , int32_t error_code
                  , const char *description) override;
private:
    void send(FdbMsgCode_t code, const CFdbProtoMessage &request);

    void onInvokeSUSDShutdownPrepareCompleted(int32_t code, pb::susdif::SUSDAppCompletionType type);

#ifdef STR_MODE_ENABLED
    /**
     * <notify the STR register of this app to susd>
     *
     * @param[io] <type>
     * @return <void>
     * @throw <void>
     *
     * @pre <N/A>
     * @post <N/A>
     * @bug <N/A>
     */
    void invokeSusdStrRegister();

    /**
     * <notify the STR unregister of this app to susd>
     *
     * @param[io] <type>
     * @return <void>
     * @throw <void>
     *
     * @pre <N/A>
     * @post <N/A>
     * @bug <N/A>
     */
    void invokeSusdStrUnregister();

    void invokeSUSDStrPrepareCompleted();

    void invokeSUSDStrResumeCompleted();
#endif
    std::unique_ptr<LcmClientCb> cb_;
};

}  // namespace lcm
}  // namespace prd

#endif /* LCM_CLIENT_INC_FDBUS_SUSD_CLIENT_H_ */
