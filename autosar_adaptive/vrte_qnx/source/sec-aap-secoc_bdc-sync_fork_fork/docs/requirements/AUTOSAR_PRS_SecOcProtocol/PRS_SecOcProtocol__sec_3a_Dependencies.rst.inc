Dependencies
============


Dependencies to other protocol layers
-------------------------------------

The interaction of `SecOC`_ with the lower layer of the communication stack will depend on the on the platform
architecture (AP or CP), and in the case of a CP implementation, it will also depend on the type of transmission:
direct transmission, triggered transmission or transport protocol. These design specific dependencies are not part of
the protocol specification.


Dependencies to other standards and norms
-----------------------------------------

`DOC_IEC_7498_1`_ *IEC 7498-1 The Basic Model, IEC Norm, 1994*

`DOC_FIPS_180_4`_ *National Institute of Standards and Technology (NIST): FIPS-180-4, Secure Hash Standard (SHS), March
2012*, available electronically at http://csrc.nist.gov/publications/fips/fips180-4/fips-180-4.pdf

`DOC_FIPS197`_ *FIPS Pub 197: Advanced Encryption Standard (AES), U.S. Department of Commerce, Information Technology
Laboratory (ITL), National Institute of Standards and Technology (NIST), Gaithersburg, MD, USA, Federal Information
Processing Standards Publication, 2001*, electronically available at
http://csrc.nist.gov/publications/fips/fips197/fips-197.pdf


Dependencies to the Application Layer
-------------------------------------

The `SecOC`_ protocol does not have dependencies to typical Automotive application. However, it relies on the existence
of a software component that provides a freshness information. In addition, there could also be specialized
applications that trigger a modification in `SecOC`_ behavior (e.g. for development porpoise) or applications that
monitor the verification results.

