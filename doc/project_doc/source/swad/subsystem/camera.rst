.. include:: /swad/common_includes.txt

Camera
~~~~~~~~~~~~~~~~~

Camera Overview
*********************

Camera is important function in ADAS project , We have 11 Cameras in J6E project. 11 Camera is below:
Front Wide(8M)、Front Tele(8M)、Rear(2M)、4*Wing(2M)、NRCS(3M)

The main design of camera is how to obtain data from camera sensor , and how to provide camera data to software modules

.. image:: https://inside-docupedia.bosch.com/confluence2/download/attachments/220470413/1.png
   :alt: Camera Overview
   :align: center
   :width: 7.0in

* Camera Service: Provides camera data and camera diagnostic functions, and includes PMT test tools for camera data recording and playback. Camera Service uses iceoryx for external communication.
* Vio_driver_ (Camera Data Provider): Provides pipleline creation (currently include CIM -> ISP -> PYM), provides camera data stream to timesync module for clock synchronization, and then to the GDC module for processing. The GDC module sends the processed image to Viper or native image module through iceoryx.
* Diagnostic: Get diagnostic from BSP through libvio. include fusa fuction, camera internal parameters,external parameters.
* Camera Driver: This is Horzion camera driver , get camera data stream and config serialization and deserialization.
* UFS: Storage function, used for file of after encode. This is PMT function.
* DiagService: Diagnostic function. get diagnostic data from camera service, include camera driver part and camera service.

Camera Pipeline
********************
Horizon camera pipeline mainly includes CIM、PYM、ISP、GPU、GDC、VPU、IDU. Different requirement with different pipeline, In Jetour Project camera piplelien asbelow:

.. image:: https://inside-docupedia.bosch.com/confluence2/download/attachments/320367712/BSW_Pipeline_Design.png
   :alt: Camera Overview
   :align: center
   :width: 7.0in

* Camera pipeline configuration of CIM and ISP and PYM in 'Camera Data Provider' that have been mentioned in Camera overview.
* From the daigram block we will focus on CIM and ISP and PYM.
* Fisheye (AVM) Camera: used offline mode.
* Front Wide Camera: used offline mode.
* TeleCAM Camera: used online mode.
* Rear View Camera:used online mode.
* SVC Camera: used online mode.
* DVR would send the stream out directly w/o local temp. storage, for more information, please refer to SWCDD_MidTrim_RTSP_.