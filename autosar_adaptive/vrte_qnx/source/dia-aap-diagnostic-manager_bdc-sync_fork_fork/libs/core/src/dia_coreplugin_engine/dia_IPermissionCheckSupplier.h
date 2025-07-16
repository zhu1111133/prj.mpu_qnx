/*!
 * \file
 *
 * \brief     Supplier Permission Check Interface
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_IPERMISSION_CHECK_SUPPLIER__
#define __INCLUDED_DIA_IPERMISSION_CHECK_SUPPLIER__

#include <dia_core.h>

#include <vector>
#include <stdint.h>
#include <dia_MessageBuffer.h>

namespace dia {

namespace engine {

// GUID generated with https://www.guidgenerator.com/
// CRC32 Hash calculated with https://www.fileformat.info/tool/hash.htm
constexpr IID IID_PERMISSION_CHECK_SUPPLIER = 0x6afa5210U; // {1396940C-C59F-46AB-8D04-D816B46DF17F}

class IPermissionCheckSupplier
{
public:
   DIA_DECL_INTERFACE_IID( IID_PERMISSION_CHECK_SUPPLIER ) IPermissionCheckSupplier() = default;

   virtual ~IPermissionCheckSupplier()
   {
   };

   //! Call for Supplier Permission Validation
   virtual tDiaResult validatePermissionCheckSupplier( MessageBuffer const& f_MsgBuffer ) = 0;

   //! Call for Supplier Permission Confirmation
   virtual tDiaResult confirmPermissionCheckSupplier( uint8_t const f_ConfirmationStatusType, const std::shared_ptr<ukernel::Message>& f_message_sp = nullptr ) = 0;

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

#endif // include protection __INCLUDED_DIA_IPERMISSION_CHECK_SUPPLIER__
