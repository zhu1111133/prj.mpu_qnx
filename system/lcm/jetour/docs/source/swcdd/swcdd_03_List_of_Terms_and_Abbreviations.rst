.. include:: common_includes.txt

.. _swcdd-list-of-terms-and-abbreviations:

List of Terms and Abbreviations
===============================

*List of Terms and Abbreviations shall be added here.*

For terms mentioned in this document (e.g. SW domain or SW subsystem), please refer to the EPL glossary `Ref_epl_glossary`_.

.. _swcdd-annotations:

Annotations
-----------

===================== ======================================================================================
Annotation            Description
===================== ======================================================================================
@ASSUMPTION           This annotation at the beginning of a sentence, paragraph or statement marks the 
                      |br| following description as something that the author assumed as true, although it 
                      |br| is not (yet) proven.
@PRELIMINARY          This annotation at the beginning of a sentence, paragraph or statement marks the
                      |br| following description as something that is true at time of writing, but might 
                      |br| change in the (near) future or still needs clarification.
@TODO                 This annotation at the beginning of a sentence, paragraph or statement marks 
                      |br| something that needs to be described. Used by the author to mark open topics.
===================== ======================================================================================



.. CAUTION::
     .. image:: /img/iso_26262.jpg
       :width: 200
       :alt: ISO 26262

   For functional safety related parts, none of the annotations is allowed at time of release.

Abbreviations
-------------
===================== ======================================================================================
Term or Abbreviation  Description
===================== ======================================================================================
StateMachine          Collection of modelled StateMachine States, each associated with an ActionList, where 
                      TransitionRequestTable and ErrorRecoveryTable are defining possible StateMachine State transitions. 
                      A StateMachine can be used to control a set of software in a configurable way.
                      StateMachine is represented by meta-class ModeDeclarationGroupPrototype. 
                      The StateManagementStateNotification.stateMachine.category for each StateMachine has to be configured.
StateMachine State    A modelled state of a StateMachine which can be entered based on StateMachine inputs. 
                      Each StateMachine State has an associated ActionList. 
                      StateMachine State is represented by meta-class ModeDeclaration.
Function Group        A Function Group is a set of coherent Processes, which need to be controlled consistently. 
                      Depending on the state of the Function Group, Processes are started or terminated
PHM                   Platform Health Management
EINC                  Ethernet Inner Node Communication
LCM                   Life Cycle Management
SOH                   State of Health
EM                    Execution Management
===================== ======================================================================================
