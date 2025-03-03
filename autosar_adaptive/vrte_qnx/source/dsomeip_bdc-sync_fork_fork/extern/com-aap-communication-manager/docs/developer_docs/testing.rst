Testing
*******

You can find some general information and Best Practices about Testing within Communication-manager here.


Mocks & Mockins (& Stubs & Fakes & Spies & ...)
================================================

All mocks available for testing are provided in the folder tests/common/include/mocks.

**To mock or not to mock?**

If you want to use mocks, your code needs to be specifically crafted
to inject them. You can typically only inject mocks in one of two ways:

*Using classes with virtual functions and inject mocks somehow, e.g. via constructor parameters*:

This is probably the most common way mocks are used:
You define an interface with all the API functions you require, then the mock implements against
this interface. This way you can choose between the mock or any other implementation whenever you use
a pointer or reference to the interface.

If you need virtual functions anyway, because you do have one interface and need to provide different
implementations for it, this is easy and rather straight-forward.
But if you have to introduce virtual functions just for injecting mocks, this
method can become rather cumbersome. You also add overhead due to runtime polymorphism, which you don't actually need.

*Using a template parameter and inject mocks e.g. during template instantiation*:

Using template parameters to inject mocks follows the same goal of mocking an interface, but it does so
with a different mechanism: In the above method you define an interface with an abstract class and choose the implementation
at runtime, while with a template parameter you can already choose the implementation at compile time.

This practice doesn't lead to any performance penalties due to the absence of runtime polymorphism induced by using virtual functions,
under the assumption that you do not use an abstract class to define your interface. This means the implementation and the mock
are not inheriting from the same interface class but still provide the same public API functions.
But it can, again, be cumbersome and pollute your code if you apply templates everywhere just to be able to inject mocks.
Also note that you might have to move your implementation into a header in order to apply mocking via template parameters.


**Using mockins as alternative:**

Mockins are a custom approach, the word is derived from "mock" and "plugin". Mockins provide an alternative to mocks with certain benefits.
They are located in tests/common/include/mockins. They are essentially mocks, but their implementation replaces the implementation of the original
functionality by overshadowing it.

So the mockin headers are similar to the usual mock implementations with the following two additions:

- The #ifndef preprocessor macro exactly matches the header that needs to be replaced
- An alias for the mock is placed under the namespace of the original classes

*How to:*

This way the mockins can be used to inject mocks without requiring source code modifications!
In tests where mock injection via mockins is desired, make sure that the mockins are included
at the very beginning of the compilation units. The #ifndef preprocessor macros serves a "first come, first serve"
policy, meaning if the real implementation is included first, the mockin will not be used.

You can even use mockins for a special testing use case which is usually hard (if not impossible) to test otherwise:

If a temporary object of a mock is created inside of a function we want to test (like a variable on stack), it is impossible to set any EXPECT_CALLs for it.
For the sake of not having to adapt the code in unintuitive ways just to make it testable, the mockins in this folder present another option:
One static mock object is created and objects of the original class are just mockins, which redirect all calls to this static mock object.
For such use cases, you can include headers ending with ``*_Static.hpp``. Take a look at an existing test using them for a more detailed example.

*Limitations:*

Mockins follow an all-or-nothing principle: You cannot selectively decide to have one dependency using a real
implementation and the other one a mock. For unit tests it is usually desired to fully replace a certain class with a mock, though.

*Known Issues:*

Also be careful if you combine a test with a mockin of a certain object with another test using the real object. 
The linker will get confused about this and the tests will not behave as expected.


**What else is there and what should I use?**

Mocks are just one instrument of many, which you can use for testing your classes. The terms for what these things
are and do is not uniform, but to give you an idea about the most common terms and definitions:

- Stubs: Blocks with no real dynamics, programmed to react with the same responses
- Fakes: Blocks providing some simplified functionality
- Spies: Blocks anywhere between Stubs and the real objects, with additional means to record how the block was used and called

What to use is a rather controversial topic and 3 people might state 3 different opinions about this.
What might help you in deciding for a given test is to strive for a good balance between the factors: Simplicity, usability, maintainability.
Don't try to thrive on using only mocks or stubs everywhere, instead think about what helps your needs the most. 
If you need a level of dynamic response, prefer a mock over a stub. 
If you require a certain fixed set of behaviors which are hard to represent with a gmock object, use a fake.
If you simply need an object with default behavior where you read a certain value from, maybe a stub works best.
At the end remember that they are simply enablers to help you to get your class into a certain state and verify its behavior.

There is a very interesting article about testing methodology, recommended for everyone to read to get more insights:
https://martinfowler.com/articles/mocksArentStubs.html

**Tipps and Tricks**

*Getting a GMOCK_WARNING due to EXPECT_CALL in Constructor/Destructor*
If you work on a Test which has any EXPECTATION or ASSERTION in the test constructor or destructor you might get a GMOCK_WARNING.
This might happen if a specific test does not test the 'unit under test' and constructs test local objects which are destructed already when the tests destructor is called.
Then you might expect a call on a mocked or mockin function which is "uninteresting", means not called because not in scope.
A workaround is, to add a default expectation to your mockin's constructor or destructor which expects anyNumber() of calls.
Your mockin object will be desctructed with the "default expectation" then, and just in case you use the 'unit under test', the expectation is overwritten by your test's constructor/destructor.
With this, you do not weaken the strict mockin, but you also do not receive the GMOCK_WARNING anymore.
The behaviour follows then a NiceMock http://google.github.io/googletest/gmock_cook_book.html#NiceStrictNaggy where you can think of, if it would fit to your testcase and omits the workaround.


Creating tests using someip mock lib
====================================

The following diagram shows how the real SOMEIP lib can be replaced with a mock lib.

.. figure:: someip_mock.drawio.svg

When LD_PRELOAD is set to the mock lib, the Gateway will load first the symbols from it (the symbols from the real libraries will be ignored). 
The real libraries still need to be on the target for the Gateway to start. 

The mock lib exchanges information with the Tester_App via a p-ipc socket. 
When the gateway calls the SOMEIP API, a notification associated to that API will be sent to the Tester_App. The Tester_App must use a SomeipMockClient object,
and setup expect calls on MockFunctions.
The Tester_App can also send triggers to the Gateway, in order to simulate real SOMEIP lib behaviour, by using SomeipMockClient trigger functions.

The notifications that can be received by the Tester_App are defined in tests/VRTE_BT/someip_mock/common/ServerMsgs.hpp.

The triggers that can be sent to the Gateway are defined in tests/VRTE_BT/someip_mock/common/ClientMsgs.hpp

.. code-block:: C++
    :caption: Example on how to use SomeipMockClient in Tester_App

    SomeipMockClient mockClient;
    pipc::utils::Semaphore sendMessage{0, false};
    EXPECT_CALL(mockClient.offer_service, Call(<expected params>));
    EXPECT_CALL(mockClient.send_message, Call(<expected params>)).WillOnce([&]() { sendMessage.post(); });
    SomeSkeleton skeleton;
    skeleton.OfferService();
    skeleton.SomeEvent.Send(value);
    ASSERT_TRUE(sendMessage.waitFor(10s));
    

In the above example we are creating the SomeipMockClient and setting up the expected calls. When the skeleton 
performs .OfferService(), the message will reach the Gateway and the Gateway will call the SOMEIP API. Because the SOMEIP is mocked, a OfferServiceNotification
will be sent by the Gateway to the Tester_App which will satisfy the mockClient.offer_service expectation. Similar for .SomeEvent.Send(value).

In order to perform tests with the someip mock lib, the test must be added to tests/VRTE_BT/pytatoo/test_BT_SomeIp_mock.py

Test Examples
=============

**TODO**
