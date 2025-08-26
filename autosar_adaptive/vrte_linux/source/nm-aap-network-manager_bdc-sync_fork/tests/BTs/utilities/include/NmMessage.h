#ifndef NMMESSAGE_H
#define NMMESSAGE_H

#include <iostream>
#include <vector>

// UdpNm MAX PDU Length Configured
constexpr uint32_t UDPNM_PDU_LENGTH_MAX = 8U;
constexpr int8_t OFF_CONFIG             = -1;
constexpr uint8_t PN_VECTOR_LIMIT       = 63U;
enum range
{
    MIN,
    MAX
};

namespace nm
{

class NmMessage
{
public:
    explicit NmMessage(uint8_t nodeId, bool forward = false);
    explicit NmMessage(uint8_t userDataLength,
                       uint8_t nidPosition,
                       uint8_t cbvPosition,
                       uint8_t nodeId,
                       bool forward = false);
    explicit NmMessage(uint8_t userDataLength,
                       uint8_t nidPosition,
                       uint8_t cbvPosition,
                       uint8_t nodeId,
                       uint8_t pni,
                       uint8_t vectorLength,
                       uint8_t vectorOffset,
                       bool forward = false);
    void setPNI(uint8_t pni);
    void setPncId(uint8_t pncId);
    void addPncId(uint8_t pncId);
    void clearPncId();
    void setCnOnly();
    void setForward(bool forward = true)
    {
        if (rawBuffer.empty() == false)
        {
            if (forward)
            {
                rawBuffer.at(0) = 0x01;
            }
            else
            {
                rawBuffer.at(0) = 0x00;
            }
        }
    }
    uint8_t* getBuffer();
    uint8_t getLength() const;

private:
    void init();

    std::vector<uint8_t> rawBuffer;
    int8_t nmNidPosition;
    int8_t nmCbvPosition;
    uint8_t nmNodeId;
    uint8_t nmUserDataLength;
    uint8_t nmPNI;
    uint8_t nmVectorLength;
    uint8_t nmVectorOffset;
    uint8_t nmLength;
    uint8_t nmForward;
};

} // namespace nm
#endif // NMMESSAGE_H
