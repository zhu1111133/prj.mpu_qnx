.. _SHUTDOWN_PROXIES_SKELETONS:

How to cleanup Proxy/Skeletons on shutdown
******************************************

Users must be careful when deleting Proxy/Skeletons. They must be destroyed before the COM runtime gets destroyed. If this is not done, then there is the possibility of the app crashing on shutdown.
Consider the following example:

.. code-block:: c++

    class UserClass
    {
    public:
        void init()
        {
            // FindService() will cause the COM Runtime to be created if the user
            // didn't use ara::Runtime::GetInstance() in main()
            auto result = Proxy::FindService("1");
            
            // assuming that the result has one element
            proxy = std::make_shared<Proxy>(result.Value()[0]);
        }
        
        void doStuff()
        {
            proxy->someEvent.Subscribe(10);
            // ...
        }
        
    private:
        std::shared_ptr<Proxy> proxy;
    };


    // global instance
    UserClass g_instance;

    int main()
    {
        // This will create the COM Runtime. It can be omitted if the app
        // is started by EXM and PROCESSIDENTIFIER env variable is set,
        // in which case the COM Runtime will be created on first API Call.
        ara::Runtime::GetInstance(APP_NAME);
        
        g_instance.init();
        
        g_instance.doStuff();

        return 0;
    }

In the above example, the app will crash on shut down because the COM Runtime will be destroyed first and then the g_instance which will destroy the proxy. When the proxy is destroyed, it will try to access the COM Runtime, which was already destroyed, causing a SIGSEGV.

In order to fix this, the Users must destroy the Proxy/Skeletons before the global variables are destroyed (before main finishes):

.. code-block:: c++

    class UserClass
    {
    public:
        void init()
        {
            // FindService() will cause the COM Runtime to be created if the user
            // didn't use ara::Runtime::GetInstance() in main()
            auto result = Proxy::FindService("1");
            
            // assuming that the result has one element
            proxy = std::make_shared<Proxy>(result.Value()[0]);
        }

        void deinit()
        {
            proxy.reset();
        }
        
        void doStuff()
        {
            proxy->someEvent.Subscribe(10);
            // ...
        }
        
    private:
        std::shared_ptr<Proxy> proxy;
    };


    // global instance
    UserClass g_instance;

    int main()
    {
        // This will create the COM Runtime. It can be omitted if the app
        // is started by EXM and PROCESSIDENTIFIER env variable is set,
        // in which case the COM Runtime will be created on first API Call.
        ara::Runtime::GetInstance(APP_NAME);
        
        g_instance.init();
        
        g_instance.doStuff();

        g_instance.deinit();

        return 0;
    }

With these changes, the Proxy is no longer destroyed at the time when g_instance is destroyed.


How to destroy Skeletons with Methods
*************************************

An issue could occur when Users are using Skeletons with methods which use class members inside of the method call. Consider the following scenario:

.. code-block:: c++

    class UserSkeleton : public Skeleton
    {
    public:
        ara::core::Future<MethodOutput> userMethod() override
        {
            ara::core::Promise<MethodOutput> promise;
            promise.set_value(member.getValue());
            return promise.get_future();
        }

    private:
        SomeOtherClass member;
    }

    int main()
    {
        UserSkeleton skeleton("<some instance specifier>");
        skeleton.OfferService();

        // Wait for some method calls.

        return 0;
    }

What could happen is that there could be a method call during the UserSkeleton destruction. The method call will access SomeOtherClass which may not exist, which can cause a SIGSEGV crash.

To avoid this, the User must explicitly call .StopOfferService() which will block until all ongoing methods are executed. See example:

.. code-block:: c++

    int main()
    {
        UserSkeleton skeleton("<some instance specifier>");
        skeleton.OfferService();

        // Wait for some method calls.

        // Explicitly call .StopOfferService() so that all ongoing method calls are executed.
        skeleton.StopOfferService();

        return 0;
    }


