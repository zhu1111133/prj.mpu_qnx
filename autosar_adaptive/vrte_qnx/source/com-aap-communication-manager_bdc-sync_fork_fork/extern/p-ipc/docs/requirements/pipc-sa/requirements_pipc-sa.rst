#####################################
PIPC-SA (Standalone) SWS Requirements
#####################################

PIPC-SA is a standalone implementation of the low-level Software Components of PIPC and consists of a set of source files.
The Goal of the standalone PIPC Version is to provide a performant and thread-safe implementation for the internal VRTE function clusters. 
All public APIs are encapsulated in the *pipc_sa* namespace. 

PIPC-SA allows bidirectional communication between processes. It uses specific keywords to express the requirements.
To illustrate the difference between the keywords, the below picture shows the communication between two processes. The keywords are defined in the `pipc-sa_glossary`_.

.. image:: pipc-sa_overview.drawio.svg
   :width: 60%
   :align: center


PIPC-SA Requirement Chapters
============================

The list of Requirements Chapters:

.. toctree::
      requirements_pipc-sa_general.rst
      requirements_pipc-sa_socket.rst
      requirements_pipc-sa_shmem_mapping.rst
      requirements_pipc-sa_security.rst
      change_history_requirements_pipc-sa.rst


.. _pipc-sa_glossary:

PIPC-SA Glossary
================

.. glossary::

    Segment
      Data unit used by sockets to exchange information.

    Socket
      A socket describes a connection point over which Segments can be exchanged.

    Message
      A message is a data unit that is exchanged between sockets.
