#####################
Software Architecture
#####################

IAM (Identity and Access Management) provides access control (grants) for Adaptive applications to certain resources. e.g. COM Service Interfaces.

********
Packages
********
.. package:: iam
    :id: SP_IAM
    :status: accepted
    :includes: SB_LIB_ARA_IAM

        ``iam-common`` Conan Package.

        Here is the provided binaries:

.. needflow::
     :link_types: includes
     :types: package, sw_bin
     :show_link_names:
     :scale: 70%

********
Binaries
********

.. sw_bin:: libiam
    :id: SB_LIB_ARA_IAM
    :status: accepted
    :bin_type: static_lib
    :safety_level: QM
    :includes: SC_IAM_GRANT_REQUEST, SC_IAM_GRANT_STORE, SC_IAM_GRANT, SC_IAM_CONFIG, SC_IAM, PUB_IAM_INSTANCE, PUB_IAM_INIT, PUB_COMPIPC_LOCAL_GENERATE_GRANT_REQUEST, PUB_COMPIPC_LOCAL_GRANT_OFFERSERVICE_CHECK, PUB_COMPIPC_LOCAL_GRANT_FINDSERVICE_CHECK, PUB_COMPIPC_LOCAL_GRANT_REQUIREDCOMPONENT_CHECK
       
    """"""""""""
    Description
    """"""""""""
    ARA IAM library to check if grant definitions exists.

    """"""""""""""""""""
    Provided Interfaces
    """"""""""""""""""""
    .. needflow::
        :filter: id in ['SB_LIB_ARA_IAM', PUB_IAM_INSTANCE, PUB_IAM_INIT, 'PUB_COMPIPC_LOCAL_GENERATE_GRANT_REQUEST', 'PUB_COMPIPC_LOCAL_GRANT_OFFERSERVICE_CHECK', 'PUB_COMPIPC_LOCAL_GRANT_FINDSERVICE_CHECK', 'PUB_COMPIPC_LOCAL_GRANT_REQUIREDCOMPONENT_CHECK']
        :show_link_names:
        :scale: 80%
        :config: lefttoright

    """"""""""""""""""""
    Required Interfaces
    """"""""""""""""""""


    """""""""""""""""
    Dynamic Behavior
    """""""""""""""""
    .. uml::

           PEP --> grantRequest : Create Grant Object
           PEP --> grantRequest : Query if grant exists
           grantRequest --> grantStore : Check in Grant Store for the grant
           grantStore --> grantDeployment : Parse the grant deployment
           PEP <-- grantRequest : Grant allowed or denied.

Configuration
=============

.. config:: IAM configuration
    :id: CFG_IAM
    :status: accepted
    :cfg_type: file, env, argument

    See :ref:`IAM Configuration`.

*****************
Public Interfaces
*****************

The IsGrantExist method for each grant type shall check for the existence of the grant in the grant store.

IAMFactory
``````````
.. pub_if:: GetIamInstance
	:id: PUB_IAM_INSTANCE
	:status: accepted
	:realized_by: SC_IAM

        Instantiate IAM module.

Init
````
.. pub_if:: Init
	:id: PUB_IAM_INIT
	:status: accepted
	:realized_by: SC_IAM

        Initialise the grant lookup table by reading the grant deployment.

IAM 
````
.. pub_if:: GenerateGrantRequestPIPC
	:id: PUB_COMPIPC_LOCAL_GENERATE_GRANT_REQUEST
	:status: accepted
	:realized_by: SC_IAM_GRANT

        Generate grant request for the Local communication (Local COM PIPC).

.. pub_if:: GenerateGrantRequestSomeIP
	:id: PUB_COMPIPC_SOMEIP_IP_GENERATE_GRANT_REQUEST
	:status: draft
	:realized_by: SC_IAM_GRANT

        Generate grant request for the Remote COM PIPC for SOME/IP IP address.

GrantRequestPIPC
`````````````````
.. pub_if:: GrantRequestPIPC::IsGrantedOfferService
	:id: PUB_COMPIPC_LOCAL_GRANT_OFFERSERVICE_CHECK
	:status: accepted
	:realized_by: SC_IAM_GRANT_REQUEST

        Check permission for OfferService request based on grant for the Local communication (Local COM PIPC).

.. pub_if:: GrantRequestPIPC::IsGrantedFindService
	:id: PUB_COMPIPC_LOCAL_GRANT_FINDSERVICE_CHECK
	:status: accepted
	:realized_by: SC_IAM_GRANT_REQUEST

        Check permission for FindService request based on grant for the Local communication (Local COM PIPC).

.. pub_if:: GrantRequestPIPC::IsGrantedRequiredComponent
	:id: PUB_COMPIPC_LOCAL_GRANT_REQUIREDCOMPONENT_CHECK
	:status: accepted
	:realized_by: SC_IAM_GRANT_REQUEST

        Check permission for method, event, field request based on grant for the Local communication (Local COM PIPC).

GrantRequestSomeIP
``````````````````
.. pub_if:: GrantRequestSomeIP::IsGrantedOfferService
        :id: PUB_COMPIPC_SOMEIP_IP_GRANT_OFFERSERVICE_CHECK
        :status: draft
	:realized_by: SC_IAM_GRANT_REQUEST

        Check permission for OfferService request based on grant for the Remote COM PIPC for SOME/IP IP address.

.. pub_if:: GrantRequestSomeIP::IsGrantedFindService
        :id: PUB_COMPIPC_SOMEIP_IP_GRANT_FINDSERVICE_CHECK
	:status: draft
	:realized_by: SC_IAM_GRANT_REQUEST

        Check permission for FindService request based on grant for the Remote COM PIPC for SOME/IP IP address.

.. pub_if:: GrantRequestSomeIP::IsGrantedRequiredComponent
        :id: PUB_COMPIPC_SOMEIP_IP_GRANT_REQUIREDCOMPONENT_CHECK
	:status: draft
	:realized_by: SC_IAM_GRANT_REQUEST

        Check permission for method, event, field request based on grant for the Remote COM PIPC for SOME/IP IP address.


*******************
Software Components
*******************
.. sw_comp:: ara::iam::grant
       :id: SC_IAM_GRANT
       :status: accepted

       This component shall create the Grant object containing subject and object pair.
       
.. sw_comp:: ara::iam::grantRequest
       :id: SC_IAM_GRANT_REQUEST
       :status: accepted

       This component shall enable the PEP (Policy Enforcement Point) to request a existence of grant.

.. sw_comp:: ara::iam::grantStore
       :id: SC_IAM_GRANT_STORE
       :status: accepted

       This component parses the configuration (grant deployment flatcfg) and stores the grant deployment for lookup.

.. sw_comp:: ara::iam::iam
       :id: SC_IAM
       :status: accepted

       This component shall initialise the IAM by reading the configuration and create PIPC ,SomeIP instance for checking grant.
       This component shall create the IAM object.

.. sw_comp:: ara::iam::config
       :id: SC_IAM_CONFIG
       :status: accepted

       This component shall reads the flatcfg configuration

*******************
Design Decisions
*******************


.. des_dec:: IAM as library for COM as COM is already a secure environment.
    :id: DD_IAM_LIBRARY
    :status: accepted
    :relates_to: SC_IAM_GRANT_REQUEST, SC_IAM_GRANT_STORE, SC_IAM, SC_IAM_CONFIG, SC_IAM_GRANT

    The IAM will be provided as a library to be integrated in the COM daemon. This is more efficient than having another IAM PDP (Policy Decision point) daemon. Also, it is confirmed from COM that the COM daemon is a isolated secure environment.

.. des_dec:: Each grant type checking shall support native types instead of generic types.
    :id: DD_IAM_REQUEST_TYPE
    :status: accepted
    :relates_to: SC_IAM_GRANT_REQUEST, SC_IAM_GRANT_STORE, SC_IAM, SC_IAM_CONFIG, SC_IAM_GRANT

    The grant request can use different data types based on the grant being checked. The COMPIPC Local, SOME/IP and DDS have different data types for (service, event, method, field) Identifiers. For e.g. PIPC local uses uint64 as grant object and SOME/IP uses string of a IP address (IP address use case).

.. des_dec:: Check for grant exists is handled by 3 interfaces IsGrantedOfferService, IsGrantedFindService, IsGrantedRequiredComponent.
    :id: DD_IAM_REQUEST_HANDLING
    :status: accepted
    :relates_to: SC_IAM_GRANT_REQUEST, SC_IAM, SC_IAM_CONFIG, SC_IAM_GRANT

    Since user doesn't provide OperationId for OfferService and FindService, the interfaces are split into 3, IsGrantedOfferService, IsGrantedFindService, IsGrantedRequiredComponent. 
    OperationId for IsGrantedOfferService, IsGrantedFindService will be internally derived and for IsGrantedRequiredComponent it will be derived from user input.  
