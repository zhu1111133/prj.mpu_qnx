#include <chrono>
#include <thread>

#include "MutexProtected.hpp"
#include "gtest/gtest.h"

namespace ara
{
namespace crypto
{
namespace ut
{

// verified with ThreadSanitizer and valgrind drd/helgrind
TEST(MutextProtected_UT, Counter)
{
    MutexProtected<int> counter{0};

    constexpr auto nthreads = 20;

    std::vector<std::thread> threads;
    threads.reserve(nthreads);

    const auto setter = [](auto& v) {
        ++v;
    };
    const auto getter = [](auto v) {
        return v;
    };

    for (int i = 0; i < nthreads; ++i)
    {
        threads.emplace_back(std::thread{[&counter, setter]() {
            std::this_thread::sleep_for(std::chrono::milliseconds{200});
            counter.WithUnique(setter);
        }});
    }

    for (auto& t: threads)
    {
        t.join();
    }

    const auto finalValue = counter.WithShared(getter);

    ASSERT_EQ(finalValue, nthreads);
}

TEST(MutextProtected_UT, IncrementAndTestIfEven)
{
    MutexProtected<int> counter{0};

    const auto incrementAndTestIfEven = [](auto& v) {
        ++v;
        return (v % 2 == 0);
    };

    ASSERT_FALSE(counter.WithUnique(incrementAndTestIfEven));
    ASSERT_TRUE(counter.WithUnique(incrementAndTestIfEven));
    ASSERT_FALSE(counter.WithUnique(incrementAndTestIfEven));
    ASSERT_TRUE(counter.WithUnique(incrementAndTestIfEven));
}

TEST(MutextProtected_UT, Vector)
{
    MutexProtected<std::vector<size_t>> vec{};

    constexpr size_t n = 10;

    // add some elements
    vec.WithUnique([n](auto& v) {
        v.resize(n);
        for (size_t i = 0; i < n; ++i)
        {
            v[i] = i;
        }
    });

    // check size
    ASSERT_EQ(vec.WithShared([](const auto& v) { return v.size(); }), n);

    // check elements
    for (size_t i = 0; i < n; ++i)
    {
        const auto elem = vec.WithShared([i](const auto& v) { return v[i]; });
        ASSERT_EQ(elem, i);
    }
}

} // namespace ut
} // namespace crypto
} // namespace ara
