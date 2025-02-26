#include "NmMessage.h"

nm::NmMessage::NmMessage(uint8_t userDataLength,
                         uint8_t nidPosition,
                         uint8_t cbvPosition,
                         uint8_t nodeId,
                         bool forward /* = false*/)
    : nmNidPosition(nidPosition),
      nmCbvPosition(cbvPosition),
      nmNodeId(nodeId),
      nmUserDataLength(userDataLength),
      nmPNI(1),
      nmVectorLength(6),
      nmVectorOffset(2),
      nmForward((forward) ? (1) : (0))
{
    init();
}

nm::NmMessage::NmMessage(uint8_t nodeId, bool forward /* = false*/)
    : nmNidPosition(0),
      nmCbvPosition(1),
      nmNodeId(nodeId),
      nmUserDataLength(0),
      nmPNI(1),
      nmVectorLength(6),
      nmVectorOffset(2),
      nmForward((forward) ? (1) : (0))
{
    init();
}

nm::NmMessage::NmMessage(uint8_t userDataLength,
                         uint8_t nidPosition,
                         uint8_t cbvPosition,
                         uint8_t nodeId,
                         uint8_t pni,
                         uint8_t vectorLength,
                         uint8_t vectorOffset,
                         bool forward /* = false*/)
    : nmNidPosition(nidPosition),
      nmCbvPosition(cbvPosition),
      nmNodeId(nodeId),
      nmUserDataLength(userDataLength),
      nmPNI(pni),
      nmVectorLength(vectorLength),
      nmVectorOffset(vectorOffset),
      nmForward((forward) ? (1) : (0))
{
    // todo
    if (nmVectorLength > PN_VECTOR_LIMIT)
    {
        nmVectorLength = 6;
    }
    if (nmVectorOffset > PN_VECTOR_LIMIT)
    {
        nmVectorOffset = 2;
    }
    if (nmPNI > 0)
    {
        nmPNI = 1;
    }
    init();
}

void nm::NmMessage::init()
{
    if (nmNidPosition <= MIN && nmNidPosition >= MAX && nmNidPosition != OFF_CONFIG)
    {
        std::cout << "nmNidPosition should be in rang [0..1]  " << std::endl;
        nmNidPosition = 0;
    }
    if (nmCbvPosition <= MIN && nmCbvPosition >= MAX && nmCbvPosition != OFF_CONFIG)
    {
        std::cout << "nmCbvPosition should be in rang [0..1]  " << std::endl;
        nmCbvPosition = 1;
    }
    if (nmCbvPosition == OFF_CONFIG && nmNidPosition == OFF_CONFIG)
    {
        nmLength = (uint8_t)(nmUserDataLength + nmVectorLength + nmForward);
    }
    else if (nmCbvPosition == OFF_CONFIG || nmNidPosition == OFF_CONFIG)
    {
        nmLength = (uint8_t)(nmUserDataLength + nmVectorLength + nmForward + 1);
    }
    else
    {
        nmLength = (uint8_t)(nmUserDataLength + nmVectorLength + nmForward + 2);
    }

    rawBuffer.resize(nmLength);
    std::fill(rawBuffer.begin(), rawBuffer.end(), 0x00);
    if (nmCbvPosition != OFF_CONFIG)
    {
        rawBuffer.at(nmCbvPosition + nmForward) = (uint8_t)(nmPNI << 6);
    }
    if (nmNidPosition != OFF_CONFIG)
    {
        rawBuffer.at(nmNidPosition + nmForward) = (uint8_t)nmNodeId;
    }
}

void nm::NmMessage::setCnOnly()
{
    nmUserDataLength = 0;
    nmVectorLength   = 0;
    nmPNI            = 0;
    init();
}

void nm::NmMessage::setPNI(uint8_t pni)
{
    if (pni > 0)
    {
        pni = 1;
    }
    if (nmCbvPosition != OFF_CONFIG)
    {
        try
        {
            rawBuffer.at(nmCbvPosition + nmForward) = (uint8_t)(pni << 6);
        }
        catch (std::out_of_range& e)
        {
            std::cout << e.what() << std::endl;
            std::cout << "error. nmCbvPosition + nmForward bigger :" << nmCbvPosition << " + " << nmForward
                      << std::endl;
        }
    }
}

void nm::NmMessage::setPncId(uint8_t pncId)
{
    uint8_t pos = pncId % 8;
    uint8_t at  = pncId / 8;
    if (at + nmForward >= nmLength)
    {
        std::cout << "error. nmLength <= pncId "
                  << "nmLength:" << nmLength << " pncId:" << pncId << std::endl;
        return;
    }
    rawBuffer.at(at + nmForward) = (uint8_t)(0x01 << pos);
}
void nm::NmMessage::addPncId(uint8_t pncId)
{
    uint8_t pos = pncId % 8;
    uint8_t at  = pncId / 8;
    if (at + nmForward >= nmLength)
    {
        std::cout << "error. nmLength <= pncId "
                  << "nmLength:" << nmLength << " pncId:" << pncId << std::endl;
        return;
    }
    rawBuffer.at(at + nmForward) |= ((uint8_t)(0x01 << pos));
}
void nm::NmMessage::clearPncId()
{
    if (rawBuffer.size() >= (size_t)(nmForward + nmVectorOffset + nmVectorLength))
    {
        std::fill(rawBuffer.begin() + nmForward + nmVectorOffset,
                  rawBuffer.begin() + nmForward + nmVectorOffset + nmVectorLength - 1,
                  0x00);
    }
    else
    {
        std::cout << "error. rawBuffer.size < nmForward+nmVectorOffset+nmVectorLength" << std::endl;
    }
}

uint8_t* nm::NmMessage::getBuffer()
{
    return &rawBuffer[0];
}

uint8_t nm::NmMessage::getLength() const
{
    return nmLength;
}
