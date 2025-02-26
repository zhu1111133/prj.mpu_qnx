/*!
 * \file
 *
 * \brief      Thread Info Class to track information like name and id of a thread.
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_THREAD_INFO_H_INCLUDED
#define DIA_UCORE_THREAD_INFO_H_INCLUDED
// project headers
#include "dia_core.h"
#include "dia_ObjectWithUID.h"
#include "dia_Lock.h"

// 3rd library headers

// C++ standard library headers
#include <pthread.h>
#include <string>


namespace dia {

namespace ukernel {

class ThreadInfo
   : public ObjectWithUID
{
   friend class ThreadMonitor;

   DECL_DEPRECATED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( ThreadInfo );

public:
   ThreadInfo( std::string const f_threadName );

   ThreadInfo( std::string const f_threadName, std::string const f_threadShortName );

   ThreadInfo() = delete;

   ~ThreadInfo() noexcept override = default;

   //! Check if a short name is registered
   //!
   //! \retval true  -- short name is defined
   //! \retval false -- short name is NOT defined
   bool hasShortName() const
   {
      return( !m_shortName.empty() );
   }

   //! Get self defined short name for this thread.
   //!
   //! \return Short name registered for this thread.
   std::string const& getShortName() const
   {
      return m_shortName;
   }

   //! Get system defined thread identifier.
   //!
   //! \return System identifier for this thread
   pthread_t getSystemThreadId() const
   {
      return m_systemThreadId;
   }

   //! Get internal thread identifier.
   //!
   //! \return Internal identifier for this thread
   int getThreadId() const
   {
      return m_threadId;
   }

private:
   std::string const m_shortName;      //!< Short name set for this thread
   pthread_t const   m_systemThreadId; //!< System identifier for this thread
   int               m_threadId;       //!< Internal thread identifier
   static int        s_serial;         //!< Unique counter/serial (will only increase during lifetime of ThreadMonitor)
};

//---------------------------------------------------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_THREAD_INFO_H_INCLUDED
