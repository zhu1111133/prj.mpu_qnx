/*!
 * \file
 *
 * \brief      Manufacturer Permission Check Interface
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_IPERMISSION_CHECK_MANUFACTURER__
#define __INCLUDED_DIA_IPERMISSION_CHECK_MANUFACTURER__

#include <dia_core.h>

#include <vector>
#include <stdint.h>
#include <dia_MessageBuffer.h>

namespace dia {

namespace engine {

// GUID generated with https://www.guidgenerator.com/
// CRC32 Hash calculated with https://www.fileformat.info/tool/hash.htm
constexpr IID IID_PERMISSION_CHECK_MANUFACTURER = 0x0e53a39dU; // {11C8E4ED-5FA8-440A-B7E3-E54682889F60}

class IPermissionCheckManufacturer
{
public:
   DIA_DECL_INTERFACE_IID( IID_PERMISSION_CHECK_MANUFACTURER ) IPermissionCheckManufacturer() = default;

   virtual ~IPermissionCheckManufacturer()
   {
   };

   //! Call for Manufacturer Permission Validation
   virtual tDiaResult validatePermissionCheckManufacturer( MessageBuffer const& f_MsgBuffer ) = 0;

   //! Call for Manufacturer Permission Confirmation
   virtual tDiaResult confirmPermissionCheckManufacturer( uint8_t const f_ConfirmationStatusType, const std::shared_ptr<ukernel::Message>& f_message_sp = nullptr ) = 0;

   //! Call for Timeout notification
   virtual tDiaResult onTimeout()
   {
      return DIA_E_NOT_IMPLEMENTED;
   };

   //! Call for Cancel notification
   virtual tDiaResult onCancel()
   {
      return DIA_E_NOT_IMPLEMENTED;
   };
};

} // namespace engine

} // namespace dia

#endif // include protection __INCLUDED_DIA_IPERMISSION_CHECK_MANUFACTURER__
