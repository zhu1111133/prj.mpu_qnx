..
   (c) 2022 Robert Bosch GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Design Decisions
================

Here you find an overview with decisions regarding software design.

.. des_dec:: Introduce UpDownloadManager
   :id: DD_dia_coreplugin_updownload_01
   :status: accepted
   :relates_to: SC_dia_coreplugin_updownload

   To support and manage different download strategies, we need a central responsible manager. 
   Thus we introduce UpDownloadManager. Additionally, we add a number of different strategies like 
   data sets, files and remote server (number may be extended in the future).

.. des_dec:: Add service handler for UpDownload.
   :id: DD_dia_coreplugin_updownload_02
   :status: accepted
   :relates_to: SC_dia_coreplugin_updownload

   To interact with the UpDownload plugin we add service handlers e.g. :code:`ServiceHandlerGenericRequestDownload`,
   :code:`ServiceHandlerGenericRequestFileTransfer`, :code:`ServiceHandlerGenericRequestUpload` and more.