====================================   
IAM Config Reader Software Component    
====================================    
The Config Reader Software Component of IAM provides an interface to read the configuration from a flatcfg bin file.    

Config Reader contains the following classes and namespace.  

IamFlatcfgReader    
****************  
.. doxygenclass:: ara::iam::config::IamFlatcfgReader
   :members:
   :protected-members:
   :private-members:
   :project: sec-aap-iam-common

IGrantParser    
*************  
.. doxygenclass:: ara::iam::config::IGrantParser
   :members:
   :protected-members:
   :private-members:
   :project: sec-aap-iam-common

GrantParserPIPC    
****************  
.. doxygenclass:: ara::iam::config::GrantParserPIPC
   :members:
   :protected-members:
   :private-members:
   :project: sec-aap-iam-common

GrantParserSomeIP    
******************  
.. doxygenclass:: ara::iam::config::GrantParserSomeIP
   :members:
   :protected-members:
   :private-members:
   :project: sec-aap-iam-common

FlatCfgUtils    
*************
.. doxygennamespace:: ara::iam::config
   :members:
   :protected-members:
   :private-members:
   :project: sec-aap-iam-common
    
Class diagram of the classes within the IAM Config Reader component can be found below.  
    .. uml:: uml/config-class.puml