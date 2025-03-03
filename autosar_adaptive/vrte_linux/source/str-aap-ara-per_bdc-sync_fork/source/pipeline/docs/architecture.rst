########
Pipeline
########

.. sw_comp:: SW component Pipeline
   :id: SC_PER_PIPELINE
   :status: accepted
   
   Contains the handling of recovery and redundancy and the file system abstraction

   **Detailed Design**: :doc:`detailed_design`

*****************
Design  Decisions
*****************

.. des_dec:: Create Pipeline component
    :id: DD_CREATE_SC_PER_PIPELINE
    :status: accepted
    :relates_to: SC_PER_PIPELINE

    Common PipeLine is created for FS and KVS , enabling both to use Implicit Recovery .

   FS Pipeline: 

   .. uml::

      package "ara::per" as P1{
      component FS
      }
      package pipeline{
      component CBlk2Io
      component Redundancy
      component CBlockDriver
      CBlk2Io->Redundancy
      Redundancy->CBlockDriver
      }

      FS .-> pipeline:createFsPipe


   KVS Pipeline:

   .. uml::

      package "key_value_storage" as P1{
      component KvsImpl
      }
      package pipeline{
      component CBlockDriver
      component Redundancy
      Redundancy->CBlockDriver
      }

      KvsImpl .-> pipeline:createKvsPipe
      
.. des_dec:: WriteBinary supports zero bytes
   :id: DD_WRITE_BINARY_ZERO_BYTES
   :status: accepted
   :relates_to: SC_PER_PIPELINE

   In the absence of any other errors, PipeLine shall not throw error when WriteBinary is called with zero bytes.
   The behavior of WriteBinary with zero bytes as argument is not defined in AUTOSAR specification.
   It is decided that error shall not be thrown, as it eases application development.

.. des_dec:: minimumSustainedSize
   :id: DD_MINIMUM_SUSTAINED_SIZE
   :status: draft
   :relates_to: SC_PER_PIPELINE
   
   - Approach 1 **minimumSustainedSize use file system** use a file system on a file for all data 
     that has as initial size the `minimumSustainedSize`. If the needed size grows over that minimal size,
     the size must be adjusted
     
   - Approach 2 **minimumSustainedSize using dummy file** create a dummy file next to the copies of redundancy
     data files that has the initial size of `minimumSustainedSize`. If the content in the data files grows,
     shrinking the size of the dummy file must be done correspondingly.
     If the data files are bigger than `minimumSustainedSize`, the dummy size has to have the size of zero.

     **Decision** 

        Approach 1 has the disadvantage that a posix system must not support a file system that supports
        creation on a file and also resizing in run time.
        Approach 2 depends only on the ability of resizing of a file, which is done by the posix function
        `truncate`
     
        Approach 2 is the preferred solution because it uses only functions that are supported by all posix
        systems.

**********************
Satisfies Requirements
**********************

.. needtable::
   :filter: type == "sw_req" and "SC_PER_PIPELINE" in satisfied_by
   :style: table
   :columns: id;status,title


***************
Tested by (SCT)
***************

.. needtable::
   :filter: type == "test_spec" and "SC_PER_PIPELINE" in tests
   :style: table
   :columns: id;status
