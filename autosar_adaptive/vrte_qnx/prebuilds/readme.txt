Version 02 - QNX8 POC

The files are stored at the below location.
   \\BOSCH.COM\DfsRB\DfsDE\DIV\CS\DE_CS$\Exchange\delete_after_10days\CAP-SST_MPC3\WAVE3\VRTE_QNX8_Horizon\V02_06122024

 Two sub folders for 
                  QNX8_Armv8   (Target ) with source code included 
				  Update_DiagFix   this is the new fix with Dia changes
				  
				  

                  

The required packages are available in these folders.


Changes included in this Version 
 All Modules compiled enabling with C++17
 STM Crash issue Fix Included 
 DIA Changes donme in 24-08 for QNX& has been integrated 
    Solution Doip features 
	1.	rb-dm should pass the UDS 19/14/85/28 message to app layer 
	2.	rb-dm should give notification to app layer when receive functional address request UDS service 3e80 (no matter there are other UDS req) 
	3.	doip tester arbitrate by logical address 
 PIPC update 

   
Comoile Time issues
In Diagnosis module of Wave3 based on QNX7 we have added a new interface SO_BINDTODEVICE for  setsockopt, 
But this interface is not available in QNX8 , Now this needs to provided with a new code refactoring and new interafce, 
Issue fix of this is commented out :   VRTE DoIP uses invalid IP Address for Vehicle Announcement Messages  
Observed result or behavior:
The Vehicle Announcement Messages are sent with IP address 10.43.0.255, UDP, port 13400.
Expected result or behavior:
The Vehicle Announcement Messages are sent in vlan69, such as 192.168.69.255.


Testing on x86

We have done a quick test for the x86 with QEMU and the VRTE starts execution.
No issues observed

Testing on HW not yet done as on 9th Dec 
observations made : 
       to be updated

