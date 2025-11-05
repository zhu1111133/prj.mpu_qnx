#ifndef IMPL_TYPE_APPLICATIONERRORSTYPE_H
#define IMPL_TYPE_APPLICATIONERRORSTYPE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_applicationerrorstype.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
using ApplicationErrorsType = enum class ApplicationErrorsType:uint16_t {
                                 Ok = 0U, 
                                 InsufficientMemory = 1U, 
                                 IncorrectBlock = 2U, 
                                 IncorrectSize = 3U, 
                                 InvalidTransferId = 4U, 
                                 OperationNotPermitted = 5U, 
                                 InsufficientData = 6U, 
                                 PackageInconsistent = 7U, 
                                 AuthenticationFailed = 8U, 
                                 OldVersion = 9U, 
                                 GeneralReject = 10U, 
                                 GeneralMemoryError = 11U, 
                                 ServiceBusy = 12U, 
                                 InvalidManifest = 13U, 
                                 NothingToRevert = 14U, 
                                 NotAbleToRevertPackages = 15U, 
                                 CancelFailed = 16U, 
                                 NothingToRollback = 17U, 
                                 NotAbleToRollback = 18U, 
                                 PreActivationFailed = 19U, 
                                 ErrorNoValidProcessing = 20U, 
                                 MissingDependencies = 21U, 
                                 ProcessSwPackageCancelled = 22U, 
                                 ProcessedSoftwarePackageInconsistent = 23U, 
                                 IncompatiblePackageVersion = 24U, 
                                 BlockInconsistent = 25U, 
                                 TransferInterrupted = 26U, 
                                 VerificationFailed = 27U, 
                                 IncompatibleDelta = 29U, 
                                 IncorrectBlockSize = 30U, 
                                 NewCampaignDisabled = 31U, 
                                 UnexpectedPackage = 32U, 
                                 UpdateSessionRejected = 33U, 
                                 BusyWithCampaign = 34U, 
                                 InvalidChecksumDescription = 35U, 
                                 SoftwareClusterMissing = 37U, 
                                 TransferFailed = 38U, 
                                 /**********************************************
                                  * Wave3 Error, defined by otaclient
                                  */
                                 NotImplement = 1000U, 
                                 RequestToVariantFailed = 1001U, 
                                 RequestToStmEnterFailed = 1002U, 
                                 WrongMessageType = 1003U, 
                                 PkgInfoNull = 1004U, 
                                 ProxyNotReady = 1005U, 
                                 UpgradeTimeout = 1006U, 
                                 SecuritySignatureValueError = 1007U, 
                                 PackageNotExist = 1008U, 
                                 VehiclePackageManifestMissing = 1009U, 
                                 InsufficientSpace = 1010U, 
                                 RequestToStmRebootFailed = 1011U, 
                                 RequestToStmExitFailed = 1012U, 
                                 FileNotOpen = 1013U, 
                                 FilePathInvalid = 1014U, 
                                 VehicleConditionNotMatch = 1015U, 
                                 CreateFolderFailed = 1016U, 
                                 ExtractPackageFailed = 1017U, 
                                 VehiclePackageMissing = 1018U, 
                                 /**********************************************
                                  * Wave3 Error, defined by ucm
                                  */
                                 ActivationFailed = 2000U, 
                                 DeployFailed = 2001U, 
                                 CloneFailed = 2002U, 
                                 RevertFailed = 2003U, 
                                 RevertSucceed = 2004U, 
                                 RollbackFailed = 2005U, 
                                 SetNextBootChainFailed = 2006U, 
                                 SetDefaultBootChainFailed = 2007U, 
                                 ExchangeBootChainFailed = 2008U, 
                                 /**********************************************
                                  * common for Wave3 Error
                                  */
                                 ProxyCallTimeout = 3000U
                               };

#endif

