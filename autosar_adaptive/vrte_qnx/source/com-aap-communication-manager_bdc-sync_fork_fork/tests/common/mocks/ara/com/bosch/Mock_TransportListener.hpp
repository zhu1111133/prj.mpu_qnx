//==================================================================================
//  R E V I S I O N  I N F O R M A T I O N
//----------------------------------------------------------------------------------
/// @file          : mock_ara_com_bosch_transport_listener.hpp
/// @brief         : Mock class for /ara/include/ara/com/bosch/ara_transport_listener.h
/// @note          : Always keep in sync with the original header file!
//==================================================================================
#ifndef MOCK_ARA_COM_BOSCH_TRANSPORT_LISTERER_HPP_INCLUDED
#define MOCK_ARA_COM_BOSCH_TRANSPORT_LISTERER_HPP_INCLUDED

#include "ara/com/bosch/ara_transport_listener.h"

namespace ara
{
namespace com
{
namespace bosch
{
namespace testing
{
template<typename TransportType>
class CMockTransportListener : public TransportListener<TransportType>
{
public:
    CMockTransportListener() : TransportListener<TransportType>(){};

    MOCK_METHOD2_T(NewDataAvailable, void(const TransportType&, bool));
};

} // namespace testing
} // namespace bosch
} // namespace com
} // namespace ara

#endif // MOCK_ARA_COM_BOSCH_TRANSPORT_LISTERER_HPP_INCLUDED
