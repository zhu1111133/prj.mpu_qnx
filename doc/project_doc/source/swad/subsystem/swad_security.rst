The security system concept is described inside following document 'SWCDD_MidTrim_Security.docx'`[0010] <SWCDD_Security>`_.
This document describes the high level security concept for the Mid Trim Project.
It has been created according to Bosch and customer requirements.
This document contains information about:

- Customer requirements
- Mid Trim Specific Threat and Risk Analysis
- Security rationale
- Residual risks
- Security feature description

Attack Mitigations
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Refer to Security feature description chapter inside Security system concept.
Besides related implementation concepts are described inside the SWCDD document with the name 'SWCDD_MidTrim_Security'`[0010] <SWCDD_Security>`_.


Vulnerability Management
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Within any system there is a set of vulnerabilities either discovered or not, which could be exploited as an attack on the system.
Bosch XC-CP has mandated that every project must implement a vulnerability management process (Intermediate Process for Vulnerability Handling)
in order to scan, track, and patch these.

For the case of the ADCC Mid Trim project, libraries implemented in the software are checked against the NIST National Vulnerability Database (https://nvd.nist.gov/).
Researchers, labs, and others add vulnerabilities they find into the database in order to publicly disclose information about them.
The goal is that this database can be used to check which vulnerabilities are publicly released and which affect a certain system.

this link records information about the Vulnerability Management `[011] <Ref_Vulnerability_Management>`_.

Software BOM (Security)
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The Software BOM releated security needed for Vulnerability Management is created based on the OSS scan report and OSS information provided by the 3rd party companies
(refer also to Bosch XC-CP Wiki page with SW-BOM requirements `[008] <Ref_SWBOM_template>`_).

The OSS_SCAN reports are stored inside following folder: `[009] <OSS_SCAN>`_.

