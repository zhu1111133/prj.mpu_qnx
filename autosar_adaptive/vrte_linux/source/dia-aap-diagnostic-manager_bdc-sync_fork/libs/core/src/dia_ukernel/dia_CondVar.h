/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2012 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_COND_VAR_H_INCLUDED
#define DIA_UCORE_COND_VAR_H_INCLUDED
// project headers
#include <dia_core.h>

// 3rd library headers

// C++ standard library headers
#include <unistd.h>
#include <pthread.h>


namespace dia {

namespace ukernel {

constexpr uint32_t DIA_C_CONDVAR_EVENT_BROADCAST = 0x00000001U;
constexpr uint32_t DIA_C_CONDVAR_EVENT_01        = 0x00000002U;
constexpr uint32_t DIA_C_CONDVAR_EVENT_02        = 0x00000004U;
constexpr uint32_t DIA_C_CONDVAR_EVENT_03        = 0x00000008U;
constexpr uint32_t DIA_C_CONDVAR_EVENT_04        = 0x00000010U;
constexpr uint32_t DIA_C_CONDVAR_EVENT_05        = 0x00000020U;
constexpr uint32_t DIA_C_CONDVAR_TIMEOUT_FOREVER = 0xFFFFFFFFU;

class CondVar
{
public:
   //! class constructor
   //!
   //! \param[in] f_name_p    -- Name of the Conditional Variable
   //! \param[in] f_initMask -- Mask will be used to initialize the mEventMask
   explicit CondVar( const char* f_name_p, const uint32_t f_initMask = 0U );

   //! delete default class constructor
   CondVar() = delete;

   //! class destructor
   virtual ~CondVar() noexcept;

   //! If the expression is false wait until condition is signaled or timed out.
   //!
   //! \param[in] f_condMask -- Mask for representation of conditions
   //! \param[in] f_timeout  -- Time out value in ms
   //!
   //! \return tDiaResult
   tDiaResult wait( uint32_t const f_condMask, uint32_t const f_timeout = DIA_C_CONDVAR_TIMEOUT_FOREVER );

   //! Signal the specified condition and release blocked thread
   //!
   //! \param[in] f_condMask -- Mask for representation of conditions
   //! \param[in] f_state    -- if true add (bitwise) f_condMask to mEventMask otherwise remove (bitwise) f_condMask from mEventMask
   //!
   //! \return tDiaResult
   tDiaResult signal( uint32_t const f_condMask, bool const f_state );

   //! Broadcast an event to unblock the condition variable
   //!
   //! \return tDiaResult
   tDiaResult broadcast();

protected:
   //! check if the given Signal is set (at least one bit is matching between f_condMask and m_eventMask)
   //!
   //! \param[in] f_condMask -- Mask which will be checked against
   //!
   //! \return true if at least one bit is matching between f_condMask and mEventMask, otherwise false.
   bool checkSignal( uint32_t const f_condMask ) const;

private:
   std::string         m_name;      //!< unique name of the condition variable (used for the event)
   uint32_t            m_eventMask; //!< the event mask maintains all the signaled conditions
   uint32_t            m_waitMask;  //!< the wait mask represents all the conditions we are waiting for to be fulfilled
   pthread_cond_t      m_condVar;
   pthread_mutexattr_t m_attr;
   pthread_mutex_t     m_mutex;
};

} // end namespace ukernel

} // end namespace dia

#endif // DIA_UCORE_COND_VAR_H_INCLUDED
