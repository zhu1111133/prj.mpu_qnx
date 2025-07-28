###
iam
###

.. sw_comp:: iam
    :id: SC_COM_IAM
    :status: accepted
 
    Provision of the COM::IAM API.

    Detailed Design: :doc:`../../detailed_design/iam/detailed_design`

****************
Design Decisions
****************

.. des_dec:: Need for Local IAM.
    :id: DD_COM_IAM_NEED
    :status: accepted
    :relates_to: SC_COM_IAM

    In order to prevent that unauthorized entities gain access to communication services, a mechanism shall be implemented to assure only authorized components can interact with these services.    
    This problem is solved by implementing a local IAM component, since it prevents unauthorized access and enhances the overall security.
    IAM allows specific access control to specific components by granting only the minimum level of access required, thus protecting against unauthorized access and potential cyber threats, while also identifying what components have access to the communication services.

.. des_dec:: Granularity of subject identification in IAM.
    :id: DD_COM_IAM_IDENTIFICATION
    :status: accepted
    :relates_to: SC_COM_IAM

    To implement local IAM it is needed to manage access to resources for security and enforce access controls.
    Alternatives to solve this problem are UID (User Identification) and Certificate-Based Authentication system.
    UID benefit is that it serves as a unique identifier assigned to each user, making easier to have granular control over privileges and permissions. Additionally, UID suits well with the already available OS-mechanisms for enforcement. A minor disadvantage is that if UID is compromised or unavailable due to system failures, functionality can be disrupted.    
    The Certificate-Based Authentication system requires to issue digital certificates to users, these are used for authentication purposes. The main difference with UID is that, these need to be created, managed, and security could be compromised if the certificates are used wrongly.
    The selected solution was the UID. The rationale behind this is that processes with the same UID have the same rights, this makes sure that only authorized roles are granted access to specific resources, plus, it is already available in the OS.

.. des_dec:: A component is provided for execution once the containing service is offered.
    :id: DD_COM_IAM_COMPONENT_EXECUTION
    :status: accepted
    :relates_to: SC_COM_IAM

    If a component is contained in a service, and this one is offered, the component is provided for execution. It is not possible to have a component which offers without the service offer grant because there is a throw in the skeleton construction in case no grant is defined. Thus, no component is even created.
    A risk of this approach is the possibility that a malicious process just offers the component, skipping the service offer altogether. An additional check has been implemented for this one case, but additionally, no further checks are performed.
    The rationale is because there are no requirements against it.

.. des_dec:: Multiple InstanceIDs with different grants when calling FindService() or StartFindService().
    :id: DD_COM_IAM_MULTIPLE_INSTANCE_ID_FIND_SERVICE
    :status: accepted
    :relates_to: SC_COM_IAM

    It is possible that FindService() or StartFindService() calls result in requests to arapipcd containing one or more InstanceIDs. The problem here is what happens when there are multiple InstanceIds, and at least one InstanceId is not granted.
    In this case, the FindService() or StartFindService() shall not be done and an error shall be reported back.
    The rationale behind this is that, if a grant is missing there is an issue with the configuration or the implementation which shall be fixed. Otherwise intended fallback options might be missing when needed.

**********************
Satisfies Requirements
**********************

.. needtable::
   :filter: type == "sw_req" and "SC_COM_IAM" in satisfied_by
   :style: table
   :columns: id;content

*********
Tested by
*********

.. needtable::
   :filter: type == "test_spec" and "SC_COM_IAM" in tests
   :style: table
   :columns: id;status
