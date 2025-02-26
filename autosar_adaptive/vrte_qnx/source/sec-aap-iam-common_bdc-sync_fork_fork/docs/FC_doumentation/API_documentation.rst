#################
API Documentation
#################

----------
Public API
----------
The IsGrantExist method for each grant type shall check for the existence of the grant in the grant store.

GetIamInstance
``````````````
Instantiate IAM module.

Init
````
Initialise the grant lookup table by reading the grant deployment.

GenerateGrantRequestPIPC
````````````````````````
Interface to create GrantRequestPIPC object.

GenerateGrantRequestSomeIP
``````````````````````````
Interface to create GrantRequestSomeIP object.

IsGrantExists
`````````````
Check of grant exists for the Local communication (Local COM PIPC) and SOME/IP IP address.

Deatils of Public API of a IAM is documented in the section “Detailed Design -> Software Components”.

-----------
Private API
-----------
Private API of a IAM is documented in the section “Detailed Design -> Software Components”.