# gen-cp-map

Generate CryptoProvider config file which stores the mapping between
the Application InstanceSpecifier(or RPort path) and the CryptoProvider name.

This mapping is extracted from the ARXML file which defines the
`CRYPTO-PROVIDER-TO-PORT-PROTOTYPE-MAPPING` which maps a CryptoProvider
defined in the MachineManifest ARXML to `R-PORT-PROTOTYPE` defined in
the ApplicationDesign ARXML.
