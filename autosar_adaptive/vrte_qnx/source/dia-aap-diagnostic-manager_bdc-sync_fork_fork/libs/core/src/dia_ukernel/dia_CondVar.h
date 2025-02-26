/*!
 * \file
 *
 * \brief      Conditional variable (can handle multiple conditions)
 *
 * \details    Conditional variable which can be used to let a thread wait until one condition (single bit)
 *             stored in the event matrix is set matching the conditional wait matrix. Additionally, we can
 *             query the event matrix to get the state of each condition.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2012-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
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
   //! \param[in] f_name_p   -- Name of the Conditional Variable
   //! \param[in] f_initMask -- Mask will be used to initialize the event mask of this conditional variable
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
   //! \retval DIA_SUCCESS
   //! \retval DIA_E_CONDVAR_TIMEOUT -- pthread_cond_timedwait || pthread_cond_wait returned: ETIMEDOUT
   //! \retval DIA_E_CONDVAR_FAILED  -- pthread_cond_timedwait || pthread_cond_wait returned: EINVAL
   //! \retval DIA_E_CONDVAR_FAILED  -- pthread_cond_timedwait || pthread_cond_wait returned: EPERM
   //! \retval DIA_E_CONDVAR_FAILED  -- unlocking failed (pthread_mutex_unlock)
   tDiaResult wait( uint32_t const f_condMask, uint32_t const f_timeout = DIA_C_CONDVAR_TIMEOUT_FOREVER );

   //! This function evalutes the result f_waitResultCode of function pthread_cond_timedwait or pthread_cond_wait
   //! and transforms it into a tDiaResult which is then returned.
   //! \param[in] f_waitResultCode -- Result code of either function pthread_cond_timedwait or pthread_cond_wait
   //!
   //! \retval DIA_SUCCESS, if no error occurred
   //! \retVal DIA_E_CONDVAR_TIMEOUT  -- if f_waitResultCode was ETIMEDOUT
   //! \retVal DIA_E_CONDVAR_FAILED   -- if f_waitResultCode was another error result code
   tDiaResult transformPthreadCondWaitResultIntoDiaResult( const int32_t f_waitResultCode ) const;

   //! Signal the specified condition and release blocked thread
   //!
   //! \param[in] f_condMask -- Mask for representation of conditions
   //! \param[in] f_state    -- if true add (bitwise) f_condMask to mEventMask otherwise remove (bitwise) f_condMask from mEventMask
   //!
   //! \retval DIA_SUCCESS -- signaling was successful
   //! \retval DIA_E_CONDVAR_FAILED -- if pthread_cond_signal failed
   tDiaResult signal( uint32_t const f_condMask, bool const f_state );

   //! Broadcast an event to unblock the condition variable
   //!
   //! \return tDiaResult
   tDiaResult broadcast();

   //! check if the given Signal is set (at least one bit is matching between f_condMask and m_eventMask)
   //!
   //! \param[in] f_condMask -- Mask which will be checked against
   //!
   //! \return true if at least one bit is matching between f_condMask and mEventMask, otherwise false.
   bool checkSignal( uint32_t const f_condMask ) const;

private:
   std::string         m_name;      //!< unique name of the condition variable (used for the event)
   uint32_t            m_eventMask; //!< the event mask maintains all the signaled conditions (can be initialized within c'tor)
   uint32_t            m_waitMask;  //!< the wait mask represents all the conditions we are waiting for to be fulfilled
   pthread_cond_t      m_condVar;   //!< pthread conditional variable
   pthread_mutexattr_t m_attr;      //!< Mutex attributes
   pthread_mutex_t     m_mutex;     //!< Mutex itself
};

} // end namespace ukernel

} // end namespace dia

#endif // DIA_UCORE_COND_VAR_H_INCLUDED
