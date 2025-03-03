/*!
 * \file
 *
 * \brief      DTCInformation Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    rb-diag
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */

#include <ara/diag/dtc_information.h>
#include <ara/diag/internal/DTCInformationImpl.h>

namespace ara {

namespace diag {

DTCInformation::DTCInformation( const ara::core::InstanceSpecifier& specifier )
   : impl( std::make_unique<internal::DTCInformationImpl>( specifier, bosch::vrte::dia::rb_diag_common::FlatCfgFactory::getFlatCfg() ) )
{
}

DTCInformation::~DTCInformation() = default;

ara::core::Result<void> DTCInformation::Clear( std::uint32_t DTCGroup ) const
{
   return impl->implClear( DTCGroup );
}

ara::core::Result<DTCInformation::UdsDtcStatusByteType> DTCInformation::GetCurrentStatus( std::uint32_t dtc ) const
{
   return impl->implGetCurrentStatus( dtc );
}

// RULECHECKER_comment(5, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
// RULECHECKER_comment(1, 4, check_clean_global_namespace, "false positive, see PWI #27172", false);
ara::core::Result<void> DTCInformation::SetDTCStatusChangedNotifier(
   std::function<void ( std::uint32_t dtc, DTCInformation::UdsDtcStatusByteType udsStatusByteOld,
                        DTCInformation::UdsDtcStatusByteType udsStatusByteNew )>
   notifier ) const
{
   return impl->implSetDTCStatusChangedNotifier( notifier );
}

// ToDo : Following methods depend on rb-dm functions which are not implemented.
// So currently these methods are empty implemented and commented out.
// ara::core::Result<void> DTCInformation::SetSnapshotRecordUpdatedNotifier( std::function<void( SnapshotRecordUpdatedType )> /*notifier*/ )
// {
//     return ara::core::Result<void>( );
// }

// ara::core::Result<std::uint32_t> DTCInformation::GetNumberOfStoredEntries( )
// {
//     return ara::core::Result<std::uint32_t>::FromValue( );
// }

// ara::core::Result<void> DTCInformation::SetNumberOfStoredEntriesNotifier( std::function<void( std::uint32_t )> /*notifier*/ )
// {
//     return ara::core::Result<void>( );
// }

// ara::core::Result<ControlDtcStatusType> DTCInformation::GetControlDTCStatus( )
// {
//     return ara::core::Result<ControlDtcStatusType>::FromValue( );
// }

// ara::core::Result<void> DTCInformation::SetControlDtcStatusNotifier( std::function<void( ControlDtcStatusType )> /*notifier*/ )
// {
//     return ara::core::Result<void>( );
// }

// ara::core::Result<void> DTCInformation::EnableControlDtc( )
// {
//     return ara::core::Result<void>( );
// }

} // namespace diag

} // namespace ara
