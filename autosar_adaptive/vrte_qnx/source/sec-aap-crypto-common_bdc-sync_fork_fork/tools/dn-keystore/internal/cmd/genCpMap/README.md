# gen-cp-map

Generate CryptoProvider config file which stores the mapping between
the Application InstanceSpecifier and the CryptoProvider name.

This mapping is extracted from the ARXML file which defines the
`CRYPTO-PROVIDER-TO-PORT-PROTOTYPE-MAPPING` which maps a CryptoProvider
defined in the MachineManifest ARXML to `R-PORT-PROTOTYPE` defined in
the ApplicationDesign ARXML.

The InstanceSpecifier has the following syntax:

`PROCESS/EXECUTABLE/ROOT-SW-COMPONENT-PROTOTYPE/R-PORT-PROTOTYPE`

The elements mentioned above are their `SHORT-NAME`s as defined in ARXML.
