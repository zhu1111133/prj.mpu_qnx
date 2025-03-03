CMAC Detailed Design
====================

..  Shapes are a small example component to illustrate the docs-as-code approach for object-oriented programming.

About MACs
----------
In cryptography, a message authentication code (MAC), sometimes known as a tag, is a short piece of information used to authenticate a 
message—in other words, to confirm that the message came from the stated sender (its authenticity) and has not been changed. 
The MAC value protects a message's data integrity, as well as its authenticity, by allowing verifiers (who also possess the secret key) to detect 
any changes to the message content. 

MAC algorithms can be constructed from other cryptographic primitives

* from cryptographic hash functions (as in the case of HMAC) 
* from block cipher algorithms (e.g. CMAC).

CMAC
----
The National Institute of Standards and Technology (NIST) has
recently specified the Cipher-based Message Authentication Code
(CMAC) (see [r01]_). CMAC is a keyed hash function that is based on a
symmetric key block cipher (CBC-MAC), such as the Advanced Encryption Standard
[see [r02]_]. CMAC is equivalent to the One-Key CBC MAC1 (OMAC1)
submitted by Iwata and Kurosawa [see [r03]_, [r04]_].  OMAC1 is an
improvement of the eXtended Cipher Block Chaining mode (XCBC)
submitted by Black and Rogaway [see [r05]_, [r06]_], which itself is an
improvement of the basic Cipher Block Chaining-Message Authentication
Code (CBC-MAC).  XCBC efficiently addresses the security deficiencies
of CBC-MAC, and OMAC1 efficiently reduces the key size of XCBC.

AES-CMAC provides stronger assurance of **data integrity** than a
checksum or an error-detecting code.  The verification of a checksum
or an error-detecting code detects only accidental modifications of
the data, while CMAC is designed to detect **intentional**, **unauthorized
modifications of the data**, as well as **accidental modifications**.

AES-CMAC achieves a security goal similar to that of HMAC [RFC-HMAC].
Since AES-CMAC is based on a symmetric key block cipher, AES, and
HMAC is based on a hash function, such as SHA-1, AES-CMAC is
appropriate for information systems in which AES is more readily
available than a hash function.

CMAC via Crypto Library (dynamic behaviour)
-------------------------------------------

To apply a CMAC operation, following steps have to applied sequentially:

* Loading the necessary providers for the operation:

      * Load instance of a specified Crypto Provider (e.g. "wolfssl")

      * Load the Key Storage Provider (e.g "aes128/symKey")

* Loading the the KeySlots

      * Load the target KeySlots via instance specifier (e.g. "aes128/symKey") and open it

* Import & load key material

      * Load a symmetric key object from the Crypto Provider (by method LoadSymmetricKey())
      * create a Keyed Message Authentication Code Context object
      * Set the symmetric key for the following CMAC operation
  
* Calculate & Retrieve CMAC
      * The functions Start(), Update() and Final() of the cContext object apply the CMAC calculation
      * Via GetDigest() the computed digest can be accessed

.. uml:: flowCmac.puml

CMAC via Crypto Library (classes) 
---------------------------------

Following classes have to be defined or adapted for CMAC generation:

* In the Crypto Library:
  
  * MessageAuthnCodeCtxImpl: An implementation of the virtual class MessageAuthnCodeCtx 

  * A handler class MessageAuthnCodeCtxHandler which calls the corresponding daemon functionality

* In the daemon side:

  * A function which creates and returns a MacAuthenticationCodeCtx (here in the "wolfssl engine")

  * An implementatin of IMacAuthenticationCodeCtx inherited to WolfsslMacAuthenticationCodeCtx
  
  * A MacStragey class 


.. uml:: classesCmac.puml
..   :scale: 100 %


Appendix
********
   
   .. [r01] Song, JH., Poovendran, R., Lee, J., and T. Iwata, "The AES-CMAC Algorithm", RFC 4493, DOI 10.17487/RFC4493, June 2006, 
       <https://www.rfc-editor.org/info/rfc4493>.

   .. [r02]  Dworkin, M. , Barker, E. , Nechvatal, J. , Foti, J. , Bassham, L. , Roback, E. and Dray, J. (2001), 
      Advanced Encryption Standard (AES), Federal Inf. Process. Stds. (NIST FIPS), National Institute of Standards and Technology, 
      Gaithersburg, MD, 
      <https://doi.org/10.6028/NIST.FIPS.197>
   
   .. [r03] Tetsu Iwata and Kaoru Kurosawa, "OMAC: One-Key CBC MAC", Fast Software Encryption, FSE 2003, LNCS 2887, 
      pp. 129-153, Springer-Verlag, 2003.
   
   
   .. [r04] Tetsu Iwata and Kaoru Kurosawa, "OMAC: One-Key CBC MAC", Submission to NIST, December 2002.  Available from the
      NIST modes of operation web site at http://csrc.nist.gov/CryptoToolkit/modes/proposedmodes/omac/omac-spec.pdf
   
   .. [r05] John Black and Phillip Rogaway, "A Suggestion for Handling Arbitrary-Length Messages with the CBC MAC",
      NIST Second Modes of Operation Workshop, August 2001. Available from the NIST modes of operation web site at
      http://csrc.nist.gov/CryptoToolkit/modes/proposedmodes/xcbc-mac/xcbc-mac-spec.pdf

   .. [r06] John Black and Phillip Rogaway, "CBC MACs for Arbitrary-Length Messages: The Three-Key Constructions", Journal of
      Cryptology, Vol. 18, No. 2, pp. 111-132, Springer-Verlag,  Spring 2005.

   .. [r07] Kelly, S. and S. Frankel, "Using HMAC-SHA-256, HMAC-SHA-384, and HMAC-SHA-512 with IPsec", RFC 4868, 
       DOI 10.17487/RFC4868, May 2007, <https://www.rfc-editor.org/info/rfc4868>.
