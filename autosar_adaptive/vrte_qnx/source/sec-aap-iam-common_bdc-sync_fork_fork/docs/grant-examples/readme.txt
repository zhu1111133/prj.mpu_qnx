2.2.2.3	Grant Deployment File 
For an easy look up a grant table with following items can be foreseen.
Two Tables defined one for Local IAM and another for Remote IAM. The presence of these tables establish if the local or remote IAM is supported. The reason for separate tables is the handle the case where there could be a clash in the Unique IDs of local and remote domain. In addition, Remote domain Unique IDs might need additional information depending on the middleware (TLS, IPSEC). Since the remote subject is out of scope for the POC, it shall not be defined now.
The table shall have the format as a list of:
Requestor Unique ID: list of Allowed Services
List of Allowed Services: Service ID, List of Service Instances
List of Service Instances: Service Instance ID:  List of Resources
List of Resources: SD ID: SD operations
List of Resources: method ID: method operations
List of Resources: event ID: event operations
List of Resources: field ID: field operations (There is no explicit field ID in deployment but method and event Ids of the fields are used)
SD operations: offer, find
Method operations: call
Event operations: subscribe, send
Field operations: get, set, update, subscribe

ASN1 format, a json and yaml example of this are found in the same repo folder.