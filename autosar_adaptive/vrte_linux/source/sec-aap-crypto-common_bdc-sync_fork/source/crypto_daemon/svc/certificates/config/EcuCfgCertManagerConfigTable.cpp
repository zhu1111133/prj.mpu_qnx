#include "EcuCfgCertManagerConfigTable.hpp"

namespace svc
{
namespace crypto
{
namespace certstore
{

const ara::core::Map<CertSlotId, IEcuCfgCertManagerConfigTable::CertSlotConfiguration>&
EcuCfgCertManagerConfigTable::GetCertSlotConfiguration()
{
    /* RULECHECKER_comment(4, 1, check_static_object_dynamic_initialization,
    "this module will be deleted once flatcfg is available for x509 configuration parameters",\
    true) */
    static ara::core::Map<CertSlotId, IEcuCfgCertManagerConfigTable::CertSlotConfiguration>
        certSlotConfiguration = {
            // todo : remove once config ecucfg issues are resolved
            {1, // CertSlotHandle
             {
                 {ara::core::InstanceSpecifier("Certs/Test/MachineRoot_2048")},
                 {
                     false, // isPrivate
                     true   // mWriteAccess
                 },
                 {"SWCertFile", "certstore/MachineRoot_2048.bin"},
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }},
            {2, // CertSlotHandle
             {
                 {ara::core::InstanceSpecifier("NIST/PKITS/TrustAnchorRootCertificate")},
                 {
                     false, // isPrivate
                     true   // mWriteAccess
                 },
                 {"SWCertFile", "certstore/TrustAnchorRootCertificate.bin"},
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }},
            {3, // CertSlotHandle
             {
                 {ara::core::InstanceSpecifier("NIST/PKITS/GoodCACert")},
                 {
                     false, // isPrivate
                     true   // mWriteAccess
                 },
                 {"SWCertFile", "certstore/GoodCACert.bin"},
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }},
            {4, // CertSlotHandle
             {
                 {ara::core::InstanceSpecifier("Certs/Test/EECert1")},
                 {
                     false, // isPrivate
                     true   // mWriteAccess
                 },
                 {"SWCertFile", "certstore/EECert1.bin"},
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }},
            {5, // CertSlotHandle
             {
                 {ara::core::InstanceSpecifier("Certs/Random/Object")},
                 {
                     false, // isPrivate
                     false  // mWriteAccess
                 },
                 {"SWCertFile", "certstore/RandomObject.bin"},
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }},
            {6, // CertSlotHandle
             {
                 {ara::core::InstanceSpecifier("Certs/Test/rsa3072root")},
                 {
                     false, // isPrivate
                     false  // mWriteAccess
                 },
                 {"SWCertFile", "certstore/rsa3072root.bin"},
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }},
            {7, // CertSlotHandle
             {
                 {ara::core::InstanceSpecifier(
                     "Certs/Test/Root_For_IntermediateIssuerNotMatchingRoot")},
                 {
                     false, // isPrivate
                     false  // mWriteAccess
                 },
                 {"SWCertFile", "certstore/interIssuerNotMatchingRoot.bin"},
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }},
            {8, // CertSlotHandle
             {
                 {ara::core::InstanceSpecifier("Certs/Test/Root_For_InvalidSignRoot")},
                 {
                     false, // isPrivate
                     false  // mWriteAccess
                 },
                 {"SWCertFile", "certstore/invalidSignRoot.bin"},
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }},
            {9, // CertSlotHandle
             {
                 {ara::core::InstanceSpecifier("Certs/Test/Root_For_NotYetValidRoot")},
                 {
                     false, // isPrivate
                     false  // mWriteAccess
                 },
                 {"SWCertFile", "certstore/notYetValidRoot.bin"},
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }},
            {10, // CertSlotHandle
             {
                 {ara::core::InstanceSpecifier("Certs/Test/Root_For_Expired")},
                 {
                     false, // isPrivate
                     false  // mWriteAccess
                 },
                 {"SWCertFile", "certstore/expiredRoot.bin"},
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }},
            {11, // CertSlotHandle
             {
                 {ara::core::InstanceSpecifier("Certs/Test/EECertReadOnly")},
                 {
                     false, // isPrivate
                     false   // mWriteAccess
                 },
                 {"SWCertFile", "certstore/EECert1.bin"},
                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
             }},
			 
			{12, // CertSlotHandle
			 {
				 {ara::core::InstanceSpecifier("Certs/Test/SecureAuth_root_cert")},
				 {
					 false, // isPrivate
					 false  // mWriteAccess
				 },
				 {"SWCertFile", "certstore/SecureAuth_root_cert.bin"},
                ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
			 }},
			 
			{13, // CertSlotHandle
			 {
				 {ara::core::InstanceSpecifier("Certs/Test/rsa4096CA")},
				 {
					 false, // isPrivate
					 false  // mWriteAccess
				 },
				 {"SWCertFile", "certstore/rsa4096CA.bin"},
				 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
			 }},
			 
			{14, // CertSlotHandle
			 {
				 {ara::core::InstanceSpecifier("Certs/Test/rsa4096root")},
				 {
					 false, // isPrivate
					 false  // mWriteAccess
				 },
				 {"SWCertFile", "certstore/rsa4096root.bin"},
				 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
			 }},
			 
			{15, // CertSlotHandle
			 {
				 {ara::core::InstanceSpecifier("Certs/Test/secp256r1CA")},
				 {
					 false, // isPrivate
					 false  // mWriteAccess
				 },
				 {"SWCertFile", "certstore/secp256r1CA.bin"},
				 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
			 }},
			 
			{16, // CertSlotHandle
			 {
				 {ara::core::InstanceSpecifier("Certs/Test/secp256r1root")},
				 {
					 false, // isPrivate
					 false  // mWriteAccess
				 },
				 {"SWCertFile", "certstore/secp256r1root.bin"},
				 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, // Associated provider
			 }}
			 
             };

    return certSlotConfiguration;
}

} // namespace certstore
} // namespace crypto
} // namespace svc
