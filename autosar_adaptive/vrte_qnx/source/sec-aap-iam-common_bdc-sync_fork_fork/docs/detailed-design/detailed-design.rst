###############
Detailed Design
###############

*******************
Software Components
*******************
Software Components within IAM are

1.grantrequest  

2.grantstore  

3.config  

4.grant  

5.iam  


.. toctree::
    :maxdepth: 1

.. include:: ../../source/ara/iam/config/docs/config-design.rst
.. include:: ../../source/ara/iam/grantrequest/docs/grantrequest-design.rst
.. include:: ../../source/ara/iam/grantstore/docs/grantstore-design.rst
.. include:: ../../source/ara/iam/grant/docs/grant-design.rst
.. include:: ../../source/ara/iam/iam/docs/iam-design.rst

Sequence Diagram for parsing and checking Grant is shown below
    .. uml:: uml/parsing-sequence-diagram.puml