# General requirements on ErrorDomain identifiers

[SWS_CORE_00010] All error domains shall have a system-wide unique identifier that is represented as a 64-bit unsigned integer value.
[SWS_CORE_00011] Error domain identifiers where bit #63 is set to 1 and bit #62 is set to 0 are reserved for AUTOSAR-defined error domains.
[SWS_CORE_00016] Error domain identifiers where the top 32 bits (i.e. bit #63..#32) are equal to 0xc000’0000 are reserved for vendor-specific error domains. Bits #31..#16 hold the vendor’s numerical identifier, and bits #15..#0 can be used by each vendor for error domain identifiers.

# AUTOSAR Error Domains According to Standard 

[SWS_CORE_00013] There shall be an error domain *ara::core::FutureErrorDomain* for all errors originating from the interaction of the classes ara::core::Future and ara::core::Promise. It shall have the shortname Future and the identifier 0x8000’0000’0000’0013.
[SWS_CORE_00014] There shall be an error domain *ara::core::CoreErrorDomain* for errors originating from non-Future/Promise facilities of ara::core. It shall have the shortname Core and the identifier 0x8000’0000’0000’0014.

[SWS_CM_11267] Error domain to describe general ara::com errors *ara::com::ComErrorDomain* shall be defined. It shall have the shortname Com and the identifier 0x8000’0000’0000’1267.
[SWS_CM_99025] Error domain to describe ara::com errors related to the RawDataStreamInterface *ara::com::raw::RawErrorDomain* shall be defined. It shall have the shortname Raw and the identifier 0x8000’0000’0000’1269. 
NOTE: [SWS_CM_11293] assigns 0x8000’0000’0000’1280!
[SWS_CM_99027] Error domain to describe ara::com errors related to the Communication Groups *ara::com::cg::CgErrorDomain* shall be defined. It shall have the shortname Cg and the identifier 0x8000’0000’0000’1270.
[SWS_CM_11341] Error domain to describe ara::com errors related to the Freshness Value Management Library API *ara::com::secoc::SecOcFvmErrorDomain* shall be defined. It shall have the shortname SecOcFvm and the identifier 0x8000’0000’0000’1271.
[SWS_CM_99026] Error domain to describe E2E related ara::com errors *ara::com::e2e::E2EErrorDomain* shall be defined. It shall have the shortname E2E and the identifier 0x8000’0000’0000’1268.

[SWS_CRYPT_19900] *ara::sec::SecurityErrorDomain*: 0x8000’0000’0000’0801

[SWS_DM_00517] *ara::diag::DiagErrorDomain*: 0x8000’0000’0000’0401

[SWS_EM_02284] *ara::exec::ExecErrorDomain*: 0x8000’0000’0000’0202

[SWS_PER_00312] *ara::per::PerErrorDomain*: 0x8000’0000’0000’0202

TSync: *ara::tsync::TsyncErrorDomain* referenced in document, but not defined. Temporary assignment of 0xc800’0000’0000’1337

# VRTE Vendor Specific Error Domains

... currently none ...
