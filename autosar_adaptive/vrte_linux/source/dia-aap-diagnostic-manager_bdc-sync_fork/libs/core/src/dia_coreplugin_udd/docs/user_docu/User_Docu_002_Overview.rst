.. 
   (c) 2021 Robert Bosch GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4
   
.. warning::
   This document is still under development and therefore serious changes are to be expected. 
   If you have any questions, please contact the diagnostics team.


Limitations
===========

NA

High-Level Design Overview 
==========================

The plugin (:term:`UDD`) provides a facade to decouple Clients (e.g. engines) and concrete communication 
channel implementations from each other. The facade provides methods to add and register communication 
channels, to query for them and to connect to a certain communication channel. Interactions with a 
concrete communication channel instance are realized via a callback interface by passing generic message
items. A generic message provided by the µCore is used to avoid depependencies to concrete plugins to 
enable an incremental startup of the diagnostic application. 