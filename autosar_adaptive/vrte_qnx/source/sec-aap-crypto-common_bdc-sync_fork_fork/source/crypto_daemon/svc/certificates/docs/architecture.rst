################
X509ProviderImpl
################

.. sw_comp:: ara::crypto::x509::X509ProviderImpl
   :id: SC_X509_CERTIFICATES
   :status: accepted
   				
   
   Contains the implementation for all public interfaces that are used by X509 Provider for certificate handling.
   
   Detailed Design:
   
          	- :cpp:class:`ara::crypto::x509::X509Provider`
          	- :cpp:class:`ara::crypto::x509::X509PublicKeyInfo`
          	- :cpp:class:`ara::crypto::x509::X509Object`

 	Provided Interface:
 	
            - :cpp:class:`ara::crypto::x509::X509Provider::X509ProviderImpl::ParseCert`
            - :cpp:class:`ara::crypto::x509::X509Provider::X509ProviderImpl::Import`
            - :cpp:class:`ara::crypto::x509::X509Provider::X509ProviderImpl::LoadCertificate`
            
 	Used Interfaces:
        	
   
*****************
Design  Decisions
*****************
.. des_dec:: Parse Certificate
    :id: DD_PARSE_CERTIFICATE
    :status: accepted
    :relates_to: SC_CRYPTO_X509
   
    The Parse Certificate API is implemented which extracts all the fields of DER certificate i.e.
    subject DN, issuer DN, Subject keyid , authority keyid, validity period which comprises of
    before date and after date , version and serial number of the provided certificate.

    If a PEM certicifate is passed as an input to Parse Certificate API , it converts it to DER format
    and performs the parsing.

    The Parse Certificate API returns the ara certificate to the application.

 	- :cpp:class:`ara::crypto::x509::X509Provider::X509ProviderImpl::ParseCert`  
    

**********************
Satisfies Requirements
**********************
.. needtable::
   :filter: type == "sw_req" and "SC_x509_certificates" in satisfied_by
   :style: table
   :columns: id;status,title


***************************
Tested by
***************************

.. needtable::
   :filter: type == "test_spec" and "SC_x509_certificates" in tests
   :style: table
   :columns: id;status
