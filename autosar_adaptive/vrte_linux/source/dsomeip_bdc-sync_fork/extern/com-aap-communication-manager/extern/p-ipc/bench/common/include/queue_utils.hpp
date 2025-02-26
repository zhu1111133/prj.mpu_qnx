#ifndef QUEUE_UTILS_HPP
#define QUEUE_UTILS_HPP

#include <cstddef>

/** @brief Fill queue with N_Threads threads and N_Values values. */
template<size_t N_Threads = 1U, size_t N_Values>
static inline void fill()
{
    static_assert(N_Values % N_Threads == 0, "N_Threads must be a multiple of N_Values.");
    std::vector<std::thread> threads;
    Barrier barrier{N_Threads};
    ClockTimer timers[N_Threads];
    bool successChecks[N_Threads];
    for (size_t i = 0; i < N_Threads; i++)
    {
        successChecks[i] = true;
    }

    auto lambda = [this](Barrier& barrier, size_t start, size_t end, ClockTimer& timer, bool& success) {
        barrier.wait();
        bool tmp = true;
        timer.start();
        for (size_t i = start; i < end; i++)
        {
            success &= (boundedMpMcQueue.try_push(indices[i]) == ReturnCode::kOk);
        }
        timer.stop();
    };

    const size_t steps = N_Values / N_Threads;
    if (N_Threads == 1)
    {
        lambda(std::ref(barrier), 0, steps, std::ref(timers[0]), std::ref(successChecks[0]));
    }
    else
    {
        for (size_t i = 0; i < N_Threads; i++)
        {
            threads.emplace_back(lambda,
                                 std::ref(barrier),
                                 i * steps,
                                 (i + 1) * steps,
                                 std::ref(timers[i]),
                                 std::ref(successChecks[i]));
        }
    }

    double totalTime = 0.;
    for (size_t i = 0; i < N_Threads; i++)
    {
        if (N_Threads > 1)
            threads[i].join();
        totalTime += timers[i].timeInNs();
        // EXPECT_TRUE(successChecks[i]);
    }

    // std::cout << "Total time pushing: " << totalTime << " ns." << std::endl;
    // std::cout << "Time per push: " << totalTime / N_Values << " ns." << std::endl;
}

template<size_t N_Threads, size_t N_Values = QUEUE_SIZE>
void fillAndDrain()
{
    uint8_t indexChecks[N_Values] = {0U};
    ClockTimer timer;
    // Fill up
    fill<N_Threads, N_Values>();

    // Drain
    timer.start();
    bool success = true;
    for (size_t i = 0; i < N_Values; i++)
    {
        DATA_CONTAINER tmp;
        success &= (boundedMpMcQueue.try_pop(tmp) == ReturnCode::kOk);
        indexChecks[tmp.payload[0]]++;
    }
    timer.stop();
    EXPECT_TRUE(success);

    // Check indices
    for (size_t i = 0; i < N_Values; i++)
    {
        ASSERT_EQ(indexChecks[i], 1U);
    }

    // std::cout << "Total time popping: " << timer.timeInNs() << " ns." << std::endl;
    // std::cout << "Time per pop: " << timer.timeInNs() / N_Values << " ns." << std::endl;
}

#endif // QUEUE_UTILS_HPP
