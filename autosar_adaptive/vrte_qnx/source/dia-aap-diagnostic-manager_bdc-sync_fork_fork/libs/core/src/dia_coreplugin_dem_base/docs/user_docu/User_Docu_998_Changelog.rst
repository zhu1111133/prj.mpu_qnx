..
   (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Changelog
=========


2023-07-17
----------

* Add possibility to immediate EventMemory on first occurrence.


2023-06-22
----------

* Extend :code:`IDemEventMemoryListener`: Memory Id added to :code:`onSetControlDTC`

* Close DEM Engine queue on shutdown (:code:`initiateThreadShutdown(...)`)