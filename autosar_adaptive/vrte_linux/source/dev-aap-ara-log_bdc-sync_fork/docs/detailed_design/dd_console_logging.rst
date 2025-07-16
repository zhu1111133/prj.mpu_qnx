Console Logging Detailed Design
===============================

Console logging is implemented as a :cpp:class:`bosch::vrte::log::ILogSink` that
forwards :cpp:class:`bosch::vrte::log::LogMessageData` to an
:cpp:class:`std::ostream`.
Currently :cpp:class:`std::cout` with default buffering is configured.

StreamSink
----------

:cpp:class:`bosch::vrte::log::StreamSink` is the final class for the console
logging functionality.
It implements the :cpp:class:`bosch::vrte::log::ILogSink` interface and
transforms :cpp:class:`bosch::vrte::log::LogMessageData` into text that is then
written to a :cpp:class:`std::ostream`.
Wide characters are not supported.

The :cpp:class:`std::ostream` interface can be used to configure different IO
functionality for the console logging.
An example for this could be the usage of different underlying file
descriptors by passing :cpp:class:`std::cerr` or a :cpp:class:`std::ofstream`
for file logging.
:cpp:class:`std::ostream` also offers a flush function
:cpp:class:`std::basic_ostream<CharT,Traits>::flush`.

The buffer management functionality of
:cpp:class:`std::ostream` can be used to change the buffering.
The underlying :cpp:class:`std::basic_streambuf` window can be increased or
decreased.
If no buffering is wanted, either the window can be shrunk gobaly or
:cpp:class:`std::unitbuf` and :cpp:class:`std::nounitbuf` can be injected into
the stream to change this on the fly.

There is no need for dynamic allocation after
:cpp:class:`ara::core::Initialize()`, because the :cpp:class:`std::ostream`
objects and their associated buffers are initialized at startup, or with the
:cpp:class:`bosch::vrte::log::LogManager`.

Writing to the stream will block when the window is full.
This will not interfere with the application, because it is executed in a
seperate Thread (:cpp:class:`bosch::vrte::log::ConsumerThread`).

:cpp:class:`std::cout` per default does not throw exceptions, except if the user
configures them.
This could happen when using locales or the exception mask on the
:cpp:class:`std::basic_ios` was changed.

Initialization
--------------

The StreamSink is created during initialization and owned by the
:cpp:class:`bosch::vrte::log::LogManager`.

.. uml::

    App -> "ara::core" : Initialize()
    "ara::core" -> "ara::log" : ara_core_fcinit()
    "ara::log" -> LogManager ++ : initialize()
    LogManager --> LogManager : StreamSink(std::cout)
    LogManager --> "ara::log" --
    "ara::log" --> "ara::core"
    "ara::core" --> App

Adding a :cpp:class:`bosch::vrte::log::StreamSink` to the sink chain of an
:cpp:class:`bosch::vrte::log::LoggerImpl` object will enable console logging.

.. uml::

    "ara::log" -> LogManager ++ : CreateLogger()
    LogManager --> LogManager : sink_chain = OrderedSinkSet(console_sink, ...)
    LogManager --> LogManager : LoggerImpl(sink_chain, ...)
    LogManager --> "ara::log" --

Runtime
-------

Messages are passed to the Console Logging Sink from the
:cpp:class:`bosch::vrte::log::ConsumerThread`, which will deque them from the
:cpp:class:`bosch::vrte::log::Ringbuffer`.

.. uml::

    ConsumerThread -> RingBuffer ++ : deque()
    RingBuffer --> ConsumerThread --
    ConsumerThread -> LoggerImpl ++ : get_sink()
    LoggerImpl --> ConsumerThread --
    ConsumerThread -> OrderedSinkSet ++ : sendMessage(...)
    OrderedSinkSet -> StreamSink ++ : sendMessage(...)
    StreamSink --> OrderedSinkSet --
    OrderedSinkSet --> ConsumerThread --


TODO: activate after doxygen setup .. doxygennamespace:: bosch::vrte::log :project: VRTE
