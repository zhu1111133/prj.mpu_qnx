/*!
 * \file
 *
 * \brief      ValidatorAuthentication Interface
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_PLUGIN_ENGINE_IVALIDATOR_AUTHENTICATION__
#define __INCLUDED_DIA_PLUGIN_ENGINE_IVALIDATOR_AUTHENTICATION__

#include <dia_core.h>

#include <vector>
#include <stdint.h>

namespace dia {

namespace engine {

// GUID generated with https://www.guidgenerator.com/
// CRC32 Hash calculated with https://www.fileformat.info/tool/hash.htm
constexpr IID IID_VALIDATOR_AUTHENTICATION = 0xd88dfb02; // {315899D3-F29A-4D9D-BA47-810F5AE2F0CB}

class IValidatorAuthentication
{
public:
   DIA_DECL_INTERFACE_IID( IID_VALIDATOR_AUTHENTICATION ) IValidatorAuthentication() = default;

   virtual ~IValidatorAuthentication()
   {
   };

   //! validate authentication for given ServiceId
   virtual tDiaResult validateAuthenticationService( uint16_t testerSourceAddress, uint8_t serviceId ) = 0;

   //! validate authentication for given ServiceId and SubFunction (ISO14229-1 figure 6)
   virtual tDiaResult validateAuthenticationServiceAndSubfunction( uint16_t testerSourceAddress, uint8_t serviceId, uint8_t subFunc ) = 0;

   //! validate authentication for given ServiceId and dataIDs (0x22) (0x2E) figure 20
   virtual tDiaResult validateAuthenticationDataIdentifiers( uint16_t testerSourceAddress, uint8_t serviceId, std::vector<uint16_t> dataIDs ) = 0;

   //! validate authentication for given ServiceId and dynamically defined dataIDs
   virtual tDiaResult validateAuthenticationDataIdentifiersDynamicallyDefined( uint16_t testerSourceAddress, uint8_t serviceId, std::vector<uint16_t> dataIDs ) = 0;

   //! validate authentication for given ServiceId and routineIDs
   virtual tDiaResult validateAuthenticationRoutineControl( uint16_t f_testerSourceAddress, uint8_t f_serviceId, uint8_t f_subFunc, uint16_t f_routineId ) = 0;

   //! validate authentication for ReadDTC given MemorySelection
   virtual tDiaResult validateAuthenticationReadDTC( uint16_t testerSourceAddress, uint8_t memSelection ) = 0;

   //! validate authentication for ClearDTC for given MemorySelection
   virtual tDiaResult validateAuthenticationClearDTC( uint16_t testerSourceAddress, uint8_t memSelection ) = 0;
};

} // namespace engine

} // namespace dia

#endif // include protection __INCLUDED_DIA_PLUGIN_ENGINE_IVALIDATOR_AUTHENTICATION__
