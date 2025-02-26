****************************
serviceAvailabilityCallback
****************************

Structure of proxy_control
===========================

The structure of proxy used in serviceAvailabilityCallback and defined in header file of fusion_activity is formed by:

* m_proxy_mutex, mutex which used concurrent access the common resource, m_proxy.
* m_proxy_cv, conditional variable used to notify all threads after the proxy was done.
* usable, atomic flag used to report the current status of proxy.
* m_proxy, the effective proxy of type ``aubist::com_app::proxy::RadarSwcInterfaceProxy`` on which the operations are used.

The usage of serviceAvailabilityCallback and m_proxy
=====================================================

 - ServiceAvailabilityCallback is a callback function which creates the m_proxy and also set the atomic variable usable to be enable or disable.
 - At the first call, the service must be requested by the client side, by calling **StartFindService**, where the the requested instance is specified.
 - As the service is requested and the handles is not empty by receiving an OfferService with the **requested Instance_id**, the m_proxy is created successfully and the usable flag is set to true.
 - After the proxy is created, the callback will send a confirmation named conventionally ``RECEIVED_OFFER`` using control_channel to the python test.
 - From that moment on the m_proxy can be done operations as :
#. For SOMEIP messages :
    #. Send request methods.
    #. Get requested events.
#. For SOMEIP/SD messages :
    #. Send subscribe messages.
    #. Send unsubscribe messages.
 - After the proxy was created, the mutex will unlock the access of other threads to proxy in order to avoid modifying the proxy unexpectedly, and also m_proxy_cv will notify act thread that m_proxy is ready and usable.
 - By using the atomic flag that guarantees the current status of the proxy, even in a scenario where multiple proxies are created and used, cases like deadlocks or race conditions are completely avoided, since within each atomic flag that belongs to one proxy, there is a pending blocking point on the act thread that waits for the proxy to be created or reset.
 - For a better understanding of how proxy can be available or not please check the following state machine diagram

.. uml:: serviceAvailabilityCallback.plantuml

Explanation of the state diagram 
=================================

- First transition : From the initial point the next transition is **Proxy_before_callback** where the proxy is not done and usable flag is unusable.
- Second transition : By calling StartFindService, the service is requested on a specific Instance_id or not, and receiving the service by an OfferService, handles map is bigger than 0 (value depends on the services requested in OfferService) the proxy is created and the usable flag is changed to true (to be enabled).
- The next transition is done by receiving an StopOfferService or a Link_down or a Reboot or by expiring the OfferService TTL, when the handles map is cleaned up and the proxy is made to be disabled by changing the value of usable flag to false.
- Proxy is not reset, it is just changed its state to an inactive one by setting the usable flag to false. This implementation was done based on the statement from ``Explanation of ara::com API`` document which says:
 
    #. *But what happens if the service instance goes down and later comes up again e.g.
       due to some life cycle state changes? Can the existing proxy instance at the service
       consumer side still be re-used later, when the service instance gets available again?*
    #. *The good news is: The ara::com design team decided to require this re-use possibility 
       from the binding implementation as it eases the typical task of implementing service consumers.*
    #. *In the service based communication universe it is expected, that during the life time of
       the entire system (e.g. vehicle) service provider and consumer instances are starting
       up and going down again due to their own life cycle concepts frequently.*
- Proxy is made usable again by receiving OfferService or if the link was down by changing the link to be up again where the handles won't be 0 and flag will be set to true again.