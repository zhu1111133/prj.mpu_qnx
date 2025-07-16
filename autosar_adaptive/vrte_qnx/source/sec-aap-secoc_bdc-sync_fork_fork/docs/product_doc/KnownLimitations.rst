*****************
Known Limitations
*****************
--------------
Known Defects
--------------

--------------------------
Incomplete Functionalities
--------------------------

** Truncated FreshnessValue and the truncated Authenticator shall be whole Byte values**

- ID: 33611
- Status: Open
- Detailed Description: The the truncated FreshnessValue and the truncated Authenticator need to be whole Byte values thus its size in bits shall be a multiple of 8.
- Problem Context: SecOC configuration offers the ability to configure the length of the truncated FreshnessValue (SecOCFreshnessValueTruncLength) and the truncated authenticator (SecOCAuthInfoTruncLength). Both elements are defined in bits and shall be a multiple of 8.
- Impact: Configurations containing truncated FreshnessValues or truncated Authenticator, which do not follow the size constrains are rejected by SecOC. No message with such a configuration can be generated or verified.
- Possible Workarounds: Usage of truncated FreshnessValue and truncated Authentication of sizes of multiples of 8 bits.

----------------------
Permanent Limitations
----------------------

The complete FreshnessValue shall be whole Byte value

- Detailed Description: The the complete FreshnessValue needs to be a whole Byte value, thus its size in bits shall be a multiple of 8.
- Problem Context: SecOC configuration offers the ability to configure the length of the complete FreshnessValue (SecOCFreshnessValueLength). This length is defined in bits and shall be a multiple of 8.
- Impact: Configurations containing a complete FreshenssValue, which does not follow the size constrains are rejected by SecOC. No message with such a configuration can be generated or verified.
- Possible Workarounds: Usage of truncated FreshnessValue and truncated Authentication of sizes of multiples of 8 bits.

FVM is a mandatory component.

- Detailed Description: SecOC cannot be built without a FVM implementation.
- Problem Context: Build of SecOC
- Impact: In order to build SecOC, a FVM implementation is required.
- Possible Workarounds: For development purpose, the included dummy FVM implementation can be used. Any real project needs to provide an actual / functional FVM implementation.

The FVM library delivered as part of this Repo is only a Dummy.

- Detailed Description: This Repo contains an implementation of the FVM interfaces. The implementation however is only a dummy in order to allow development / testing. Any real project needs to provide an actual / functional FVM implementation.
- Problem Context: Usage of SecOC in real project.
- Impact: Any real project needs to provide an actual / functional FVM implementation.
- Possible Workarounds: Any real project needs to provide an actual / functional FVM implementation.

