/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip
 *
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

// project headers
#include <dia_EthernetDoIPBus.h>

namespace dia {

namespace doip {

/**
 * @brief Constructor for the EthernetDoIPBus class.
 *
 * @param u8Number The bus number.
 * @param device The device name.
 * @param lock The lock object for synchronization.
 */
EthernetDoIPBus::EthernetDoIPBus( uint8_t u8Number, char const* device, ukernel::Lock& lock )
   : tclEthernetBus( u8Number, device ),
     m_doipLock( lock )
{
}

/**
 * @brief Constructor for the EthernetDoIPBus class.
 *
 * @param u8Number The bus number.
 * @param rAddr The socket address.
 * @param lock The lock object for synchronization.
 */
EthernetDoIPBus::EthernetDoIPBus( uint8_t u8Number, sockaddr_in rAddr, ukernel::Lock& lock )
   : tclEthernetBus( u8Number, rAddr ),
     m_doipLock( lock )
{
}

/**
 * @brief Starts the Ethernet DoIP bus.
 *
 * @return true if the bus is successfully started, false otherwise.
 */
bool EthernetDoIPBus::bStart()
{
   return tclEthernetBus::bStart();
}

/**
 * @brief Stops the EthernetDoIPBus.
 *
 * This function stops the EthernetDoIPBus by calling the base class's bStop() function.
 *
 * @return true if the EthernetDoIPBus is successfully stopped, false otherwise.
 */
bool EthernetDoIPBus::bStop()
{
   return tclEthernetBus::bStop();
}

/**
 * @brief Shuts down the EthernetDoIPBus.
 *
 * This function stops the bus and performs a shutdown of the underlying tclEthernetBus.
 */
void EthernetDoIPBus::shutdown()
{
   DIA_TR_SCOPE();
   (void) bStop();
   tclEthernetBus::shutdown();
}

/**
 * @brief Enters the critical section for the EthernetDoIPBus.
 *
 * @return true if the critical section was successfully entered, false otherwise.
 */
bool EthernetDoIPBus::bEnterCriticalSection()
{
   return m_doipLock.lock();
}

/**
 * @brief Leaves the critical section by unlocking the DoIP lock.
 *
 * @return true if the critical section was successfully left, false otherwise.
 */
bool EthernetDoIPBus::bLeaveCriticalSection()
{
   return m_doipLock.unlock();
}

} // namespace doip

} // namespace dia
