
/**
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2019. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as
 *the communication of its contents to others without explicit authorization is
 *prohibited. Offenders will be held liable for the payment of damages. All
 *rights reserved in the event of the grant of a patent, utility model or
 *design.
 *
 **********************************************************************************************************************
 */

#ifndef ESM_SHELL_CMD_H
#define ESM_SHELL_CMD_H

#define private public

/************************************************************************************************
 *                                  Constant Definition
*************************************************************************************************/
#define ICMP_BUF_SIZE           256u

namespace localEsm{
/************************************************************************************************
 *                                        Class Define
*************************************************************************************************/
class esmShellCmdPing
{
private:
    int32_t IcmpSocket(const char_t *rmAddr);
    int32_t IcmpSendPingReq(int32_t socket, const void *usrData, uint32_t usrDataLen);
    int32_t IcmpRcvPingRsp(int32_t socket, void *rcvBuf, uint32_t bufLen);
    int32_t IcmpPingRspUnpack(char_t *buf, int32_t len);
    uint32_t IcmpPingReqPack(void *reqBuf,const void *usrData, uint32_t usrDataLen);
    uint16_t IcmpGetChecksum(uint16_t *data, uint32_t len);
    
public:
    esmShellCmdPing() = default;
    ~esmShellCmdPing() = default;
    static esmShellCmdPing& getInstance();

    int32_t EsmShell_ping(const char_t *rmAddr);
};

}

#endif
 
/************************************************************************************************
 *                                        End Of File
*************************************************************************************************/
