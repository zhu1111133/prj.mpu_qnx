.. _swad-section-cover:

Software Architecture Documentation <J6E Jetour D01>
=====================================================
.. list-table::
   :widths: auto
   :header-rows: 1
   :align: left

   * - **Document**
     - **Author(s)** 
     - **Date**
     - **Version**
     - **Status**
   * - Title of Document
     - CHEN Rongyong (XC-CP/ESA-CN)
       Email: Rongyong.CHEN@cn.bosch.com
       TANG Ping (XC-CP/ESA-CN)
       Email: Ping.Tang3@cn.bosch.com
       LU Bin (XC-CP/ESA-CN)
       Email: Bin.LU4@cn.bosch.com
       LI Hongji (XC-CP/ESA-CN)
       Email: Hongji.LI@cn.bosch.com
       LUO Neero (XC-CP/ESA-CN)
       Email: Liang.LUO2@cn.bosch.com
       XU Dong (XC-CP/ESA-CN)
       Email: Dong.Xu5@cn.bosch.com
     - 08.11.2024
     - Version 1.0
     - :red:`DRAFT`

Docs-As-Code Source: `Source of Document in Version Control <hyperlink path to git snapshot>`

.. list-table:: General Approval form
   :widths: 25 10 10 25
   :header-rows: 1
   :align: left

   * - Approval:
     - Date:
     - Version:
     - Review:
   * - LI Hongshun (XC-CP/ESA-CN); Project SW Architect
     - 20.12.2024
     - Version 1.0
     - Link to collaborator


.. list-table:: Distribution list
   :widths: auto
   :header-rows: 1
   :align: left

   * - Name / Department
     - Role in project
   * - LI David (BCSC/EPA4-Sgh,XC-CP/EPM-CN)
     - TPM
   * - CHEN Grant (XC-CP/EPM-CN)
     - TPM
   * - MEI Alex (XC-CP/ESR-CN)
     - System Manager
   * - YU Harris (XC/ESS7-CN)
     - Security Manager
   * - JIAO Johnson (XC/ESS5-CN)
     - Safety Manager
   * - LI Easley (XC-CP/ESA-CN)
     - System Architect
   * - CHEN Rongyong (XC-CP/ESA-CN)
     - Software Architect

.. Note:: 
   Please check stages for the list of roles in the project that should be notified about releases.
   The list is found https://abt-prolib.de.bosch.com/stages/#/workspace/459/_vv/process/activity/_qBnnQOR5FAS7earngfBtMw under "Informed". 


.. list-table:: Reviewer list
   :widths: 25 25 25
   :header-rows: 1
   :align: left

   * - Name / Department
     - Role in project
     - Reviewer or approver
   * - LI Hongshun (XC-CP/ESA-CN)
     - Architecture Director
     - Approver
   * - TANG Ping (XC-CP/ESA-CN)
     - Architecture Peer
     - Approver
   * - LU Bin (XC-CP/ESA-CN)
     - Architecture Peer
     - Approver
   * - LUO Neero (XC-CP/ESA-CN)
     - Architecture Peer
     - Approver
   * - ZHAO Megan (XC-CP/ESI-CN)
     - SW Integration Engineer
     - Reviewer
   * - GONG Guan (XC-CP/ESW2-CN)
     - SW Development FO
     - Reviewer
   * - ZHOU Tony (XC-CP/ESW1-CN)
     - SW Development FO
     - Reviewer
   * - WANG Zhongxin (XC-CP/ESW5-CN)
     - SW Development FO
     - Reviewer
   * - CAI Jiachao (XC-CP/ESW2-CN)
     - SW Development FO
     - Reviewer
   * - LIU Jiamin (BCSC/EPA4-Sgh)
     - SW Development FO
     - Reviewer
   * - WAN Yvan (XC-CP/ESW3-CN)
     - SW Development FO
     - Reviewer
   * - MENG Shuo (XC-CP/ESW3-CN)
     - SW Development FO
     - Reviewer
   * - ZHAN Haibo (XC-CP/ESW5-CN)
     - SW Development FO
     - Reviewer
   * - LIANG George (XC-CP/ESW5-CN)
     - SW Development FO
     - Reviewer
   * - WEI Jiajia (XC-CP/ESW5-CN)
     - SW Development FO
     - Reviewer
   * - DAI Dailey (XC-CP/ESW3-CN)
     - SW Development FO
     - Reviewer
   * - MIAO Baihui (XC-CP/ESW1-CN)
     - SW Development FO
     - Reviewer
   * - YU Harris (XC/ESS7-CN)
     - Security Manager
     - Reviewer
   * - JIAO Johnson (XC/ESS5-CN)
     - Safety Manager
     - Reviewer
   * - XU Joe (XC-CP/ESW5-CN)
     - SW Development FO
     - Reviewer
   * - ZHAO Chloe (XC-CP/EST3-CN)
     - SW Test FO
     - Reviewer

.. Note::
   Please check stages for the list of required reviewers.
   The list is found https://abt-prolib.de.bosch.com/stages/#/workspace/388/_vv/process/artifact/_kzFVgBbPEmmw66SadyAocQ under "Reviewers"


+-----------+-----------+-----------+-----------+------------+------------+-----------+-----------+
| template  | Name of   | Status    | Version   | Date       | Author     | standard  | standard  |
|           | Doc\-type |           |           |            |            | template  | template  |
|           |           |           |           |            |            |           | version   |
|           +-----------+-----------+-----------+------------+------------+-----------+-----------+
|           |  SWAD     | REL       | v05.16    | 19.03.2024 | XC-CP/ESA1,| Standard  | v03.03    |
|           |           |           |           |            | XC-CP/ESC, | DocTmpl   |           |
|           |           |           |           |            | XC-CP/ESY1 |           |           |
+-----------+-----------+-----------+-----------+------------+------------+-----------+-----------+
| Standard\-| Projectfolder\\05_Software\\04_Work_Products\\01_Main_Workpackages\\                |
| Directory | 01_Main_Workpackage_xxx\\01_Architecture_Documents                                  |
+-----------+-------------------------------------------------------------------------------------+

