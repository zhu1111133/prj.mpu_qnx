#ifndef TESTS_GTEST_COMMON_SYNC_POINT_HPP
#define TESTS_GTEST_COMMON_SYNC_POINT_HPP
#include "EventHelper.hpp"
#include "EventLoop.hpp"

namespace stm
{

inline void Sync(msg_loop::EventHelper &event_helper)
{
    event_helper._event->_event_base._worker.flush();
}

inline void Sync(msg_loop::EventLoop &event_loop)
{
    event_loop._event_base._worker.flush();
}

} // namespace stm
#endif // TESTS_GTEST_COMMON_SYNC_POINT_HPP
