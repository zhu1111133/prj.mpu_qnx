/*!
 * \file
 *
 * \brief      Logging context. Defines a kind of namespace for a set of traces
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_LOGCONTEXT_H_INCLUDED
#define DIA_UCORE_LOGCONTEXT_H_INCLUDED
// project headers
#include <dia_core_types.h>
#include <dia_trace.h>
#include <dia_LogLevel.h>
#include <dia_ObjectWithUID.h>

// 3rd library headers

// C++ standard library headers
#include <string>


namespace dia {

namespace ukernel {

class Logger;

using LogContextID = uint16_t;

constexpr uint16_t SYS_TRC_CTXT_ID { 0U };

class LogContext
   : public ObjectWithUID
{
   friend class Logger;

public:
   LogContext() = delete;

   /*! Create a new Logging-Context
    *   - default Log-Level is dia::LogLevel::Info
    *   - default: disabled
    *
    *  \param[in] f_ctxtName -- Name for the new created context
    */
   explicit LogContext( std::string const f_ctxtName )
      : Object(),
        ObjectWithUID( std::move( f_ctxtName ) ),
        m_id{ 0U },
        m_level{ LogLevel::Info },
        m_isActive{ false }
   {
   }

   LogContext( LogContext const& f_in )
      : Object(),
        ObjectWithUID( f_in.getName() ),
        m_id{ f_in.m_id },
        m_level{ f_in.m_level },
        m_isActive{ f_in.m_isActive }
   {
   }

   // user-defined copy assignment (copy-and-swap idiom)
   LogContext& operator=( LogContext f_other )
   {
      std::swap( m_id, f_other.m_id );
      std::swap( m_level, f_other.m_level );
      std::swap( m_isActive, f_other.m_isActive );

      return *this;
   }

   /*!
    */
   ~LogContext() noexcept override
   {
   }

   /*! Get the ID of this Logger-Context
    *
    *  \return ID for this Logger-Context
    */
   LogContextID getID() const
   {
      return m_id;
   }

   /*! Check if this Logger-Context is enabled
    *
    *  \return true if is enabled, otherwise false
    */
   bool isActive() const
   {
      return m_isActive;
   }

   /*! Activate / Deactivate the Logging System for this Logger-Context
    *
    *  \param[in] f_mode -- activate / deactivate the Logging for this Logger-Context
    */
   void setMode( bool const f_mode )
   {
      m_isActive = f_mode;
   }

   /*! Set the Log-Level for this Logger-Context
    *
    *  \param[in] f_level -- new dia::LogLevel
    */
   void setLogLevel( LogLevel const f_level )
   {
      m_level = f_level;
   }

   /*! Get the Log-Level for this Logger-Context
    *
    *  \return Log-Level for this Logger-Context
    */
   LogLevel getLogLevel() const
   {
      return m_level;
   }

//protected:

   /*! Set the ID for the Context
    *
    *  \param[in] f_id -- the new ID
    */
   void setID( LogContextID f_id )
   {
      m_id = f_id;
   }

private:
   LogContextID m_id;       //!< ID of this context
   LogLevel     m_level;    //!< Log-Level for this context
   bool         m_isActive; //!< Defines if logging is enabled for this context
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_LOGCONTEXT_H_INCLUDED
