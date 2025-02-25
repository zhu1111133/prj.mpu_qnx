Secure access supplies the permission control of diagnostic, high privilege operations of diagnostics can only performed after secure aceess of 27 service has been passed. It uses AES-GMAC verification in OEM secure access and CBDP(Certificate Bases Device Protection) in Bosch secure access. 

OEM Secure Access
^^^^^^^^^^^^^^^^^^^^^
.. uml:: ../uml/secure_access/secure_access_high_level_design.uml

- Precondition:, ECU has been successfully injected the private key in the secure storage area by the bosch plant.
- The Tester seed the seed request to the ECU.
- ECU generate TRNG(True Random Number Generation), size is 16 Byte.
- Tester use the AES-CMAC algorithm to generate the token value by the random seed and shared private key, key size is 128 bit.
- Tester send the token back to ECU, ECU will calculate the cmac by private key in the ECU and randon seed.
- ECU compare the calculated token with token seeded by Tester and return the compare result to the Tester.

Bosch Secure Access
^^^^^^^^^^^^^^^^^^^^^
.. image:: ../img/secure_access/bosch_secure_access.png

- The tester requests a challenge from the ECU.
- The ECU generates a challenge from a nonce and some authorization info and sends it back to the tester.
- The tester authorizes herself at the backend (KMS) with her smartcard and forwards the challenge to the backend.
- The backend checks the authorizations and, if positive, cryptographically signs the challenge with the private key.
- This signature and a certificate containing the corresponding public key is sent back to the ECU.
- The ECU can verify the attached certificate using a root certificate securely stored in the ECU and then verify the response (= the challenge's signature) using the public key from the attached certificate