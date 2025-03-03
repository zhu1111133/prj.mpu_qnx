/*!
 * \file
 *
 * \brief      Base class for micro core adapters
 *
 * \details    This is the base class to be used for all different kinds of adapters used to adapt the micro core to the platform and RTOS
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2019-2020 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_ADAPTER_H_INCLUDED
#define DIA_UCORE_ADAPTER_H_INCLUDED

// project headers
#include <dia_ObjectWithUID.h>

// 3rd library headers

// C++ standard library headers
#include <list>


namespace dia {

namespace ukernel {

class Adapter
   : public ObjectWithUID
{
   //! Default class constructor not available.
   Adapter() = delete;

   //! Deleted copy constructor
   Adapter( Adapter const& /*obj*/ ) = delete;

   //! Delete constructor
   Adapter( ObjectWithUID const& f_obj ) = delete;

   //! Delete assignment constructor
   Adapter& operator=( Adapter const& f_obj ) = delete;

   //! Delete assignment constructor
   Adapter& operator=( ObjectWithUID const& f_obj ) = delete;

public:
   //! Constructor
   //!
   //! \param[in] f_name -- name used for UID generation and Logger identification.
   explicit Adapter( std::string const& f_name );

   //! Class destructor
   ~Adapter() noexcept override = default;

   //! Setup adapter
   virtual tDiaResult setup();

   //! Shutdown adapter
   virtual tDiaResult shutdown();

   //! Install adapter
   virtual tDiaResult install();

   //! Deinstall adapter
   virtual tDiaResult deinstall();

   //! Activate adapter
   virtual tDiaResult activate();

   //! Deactivate adapter
   virtual tDiaResult deactivate();

   //! Check if this Adapter is ready for installation.
   //!
   //! \return true, if this Adapter is ready for installation, otherwise false.
   bool isReadyForInstallation() const
   {
      return m_isReadyForInstallation;
   }

   //! Check if this Adapter is ready for activation.
   //!
   //! \return true, if this Adapter is ready for activation, otherwise false.
   bool isReadyForActivation() const
   {
      return m_isReadyForActivation;
   }

   //! Set ready for installation flag for this Adapter.
   void readyForInstallation()
   {
      m_isReadyForInstallation = true;
   }

   //! Set ready for activation flag for this Adapter.
   void readyForActivation()
   {
      m_isReadyForActivation = true;
   }

protected:
   //! Flag to identify if this Adapter is ready for installation or not.
   bool m_isReadyForInstallation { false };
   //! Flag to identify if this Adapter is ready for activation or not.
   bool m_isReadyForActivation { false };
};

} // namespace ukernel

} // namespace dia
#endif // DIA_UCORE_ADAPTER_H_INCLUDED
