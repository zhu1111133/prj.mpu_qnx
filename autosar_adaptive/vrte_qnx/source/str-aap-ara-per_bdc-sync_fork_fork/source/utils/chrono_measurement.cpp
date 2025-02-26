/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "utils/chrono_measurement.h"

#include "utils/common.h"

#ifdef ENABLE_CHRONO_MEASUREMENT

    #include "ara/core/map.h"

    #include <chrono>
    #include <cstdint>
    #include <cstring>
    #include <iomanip>
    #include <iostream>
    #include <mutex>
    #include <stack>
    #include <string>
    #include <vector>

namespace utils
{

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief   class for statistic entries
/// @details This class is used to handle the statistics of a measurement point
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class ChronoStatisticEntry final
{
public:
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief default constructor
    /// @details resets all values for the statistics
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    ChronoStatisticEntry()
    {
        numberOfCalls = 0U;
        timeNettoMax = std::chrono::microseconds::zero();
        timeNettoAll = std::chrono::microseconds::zero();
        timeBruttoMax = std::chrono::microseconds::zero();
        timeBruttoAll = std::chrono::microseconds::zero();
    }

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief const copy constructor
    /// @details default implementation
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    ChronoStatisticEntry(const ChronoStatisticEntry& c) = default;
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief copy constructor
    /// @details default implementation
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    ChronoStatisticEntry(ChronoStatisticEntry&& c) = default;
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief const assignment operator
    /// @details default implementation
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    ChronoStatisticEntry&
    operator=(const ChronoStatisticEntry& c) = default;
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief assignment operator
    /// @details default implementation
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    ChronoStatisticEntry&
    operator=(ChronoStatisticEntry&& c) = default;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief destructor
    /// @details not virtual because this class is final and not derived
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    ~ChronoStatisticEntry()
    { }

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief add values to statistics
    /// @details add new brutto/netto value to this statistic entry and increase the "numberOfCalls". The overall sum
    ///         and the maximum values are calculated
    /// @param[in] timeBrutto that was measured
    /// @param[in] timeNetto that was measured
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    void
    addToStatistic(const std::chrono::microseconds& timeBrutto, const std::chrono::microseconds& timeNetto) noexcept
    {
        ++numberOfCalls;

        EXCLUDE_COVERAGE_START("This file is planned to be removed, so there is no gain from covering this");
        if (timeBrutto > timeBruttoMax)
        {
            timeBruttoMax = timeBrutto;
        }
        if (timeNetto > timeNettoMax)
        {
            timeNettoMax = timeNetto;
        }
        EXCLUDE_COVERAGE_END();

        timeBruttoAll += timeBrutto;
        timeNettoAll += timeNetto;
    }

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief print out the current statistic entry
    /// @details print out the current statistic entry with the given name to "stderr". The maximal and the average
    ///          values for brutto and netto are printed.
    /// @param[in] name of the entry
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    void
    printStatistic(const std::string& name) const noexcept
    {
        std::cerr << "#CHRONO#  brutto = " << std::setw(8) << timeBruttoAll.count() << ", netto = " << std::setw(8)
                  << timeNettoAll.count() << ", calls = " << std::setw(8) << numberOfCalls
                  << ", brutto(av)=" << std::setw(8) << timeBruttoAll.count() / numberOfCalls
                  << ", netto(av)=" << std::setw(8) << timeNettoAll.count() / numberOfCalls
                  << ", brutto(max)=" << std::setw(8) << timeBruttoMax.count() << ", netto(max)=" << std::setw(8)
                  << timeNettoMax.count() << " " << name << "\n";
    }

private:
    uint64_t numberOfCalls;                   ///< number of calls
    std::chrono::microseconds timeBruttoMax;  ///< maximal value for brutto
    std::chrono::microseconds timeBruttoAll;  ///< sum of all brutto values
    std::chrono::microseconds timeNettoMax;   ///< maximal value for netto
    std::chrono::microseconds timeNettoAll;   ///< sum of all netto values
};

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief   class for statistic
/// @details This class handles the overall statistic. There is only one instance of this class for the process.
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class ChronoStatistic final
{
public:
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief default constructor
    /// @details statistic is empty after construction
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    ChronoStatistic()
    { }

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief destructor, prints out the statistic
    /// @details not virtual because this class is final and not derived
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    ~ChronoStatistic()
    {
        printStatistic();
    }

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief const copy constructor
    /// @details default implementation
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    ChronoStatistic(const ChronoStatistic& c) = delete;
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief copy constructor
    /// @details default implementation
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    ChronoStatistic(ChronoStatistic&& c) = delete;
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief const assignment
    /// @details default implementation
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    ChronoStatistic&
    operator=(const ChronoStatistic& c) = delete;
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief assignment
    /// @details default implementation
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    ChronoStatistic&
    operator=(ChronoStatistic&& c) = delete;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief add values to statistic
    /// @details creates a new entry if no entry with the given name exists, else it take the existing one.
    ///          calls "addToStatistic" for this entry
    /// @param[in] name of the entry
    /// @param[in] timeBrutto that was measured
    /// @param[in] timeNetto that was measured
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    void
    addToStatistic(const std::string& name,
                   const std::chrono::microseconds& timeBrutto,
                   const std::chrono::microseconds& timeNetto) noexcept
    {
        const std::lock_guard<std::mutex> lock(mutex);
        auto it = entryTab.find(name);

        EXCLUDE_COVERAGE_START("This file is planned to be removed, so there is no gain from covering this");
        if (it == entryTab.end())
        {
            entryTab[name] = ChronoStatisticEntry();
            it = entryTab.find(name);
        }
        EXCLUDE_COVERAGE_END();

        it->second.addToStatistic(timeBrutto, timeNetto);

    #ifdef ENABLE_CHRONO_CALLORDER
        // add the invoked function to call graph
        callOrder.push_back(name);
    #endif
    }

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief print out the complete statistics
    /// @details print out the current statistic to "stderr".
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    void
    printStatistic() const noexcept
    {
        const std::lock_guard<std::mutex> lock(mutex);
        for (const auto it : entryTab)
        {
            it.second.printStatistic(it.first);
        }
    }

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief print out the call order
    /// @details print out the stored function call order to "stderr". If 0 or no argument is passed all the stored will
    ///          be printed out. If a any other positive number is passed as an argument, then that number of call
    ///          orders will be printed out
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    void
    printCallOrder(const unsigned int limit) const noexcept
    {
    #ifdef ENABLE_CHRONO_CALLORDER
        const std::lock_guard<std::mutex> lock(mutex);
        // Print the function order
        auto callEntryIterator = callOrder.rbegin();
        unsigned int callCount = 0U;
        while ((callEntryIterator != callOrder.rend()) && ((limit == 0) || (callCount++ < limit)))
        {
            // Print each element
            std::cerr << "#CALLGRAPH#  " << *callEntryIterator << "\n";
            ++callEntryIterator;
        }
    #else
        (void)limit;
    #endif
    }

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief reset statistics
    /// @details erase the statistics
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    void
    reset() noexcept
    {
        const std::lock_guard<std::mutex> lock(mutex);
        entryTab.clear();

    #ifdef ENABLE_CHRONO_CALLORDER
        callOrder.clear();
    #endif
    }

private:
    mutable std::mutex mutex;                                    ///< mutex
    ara::core::Map<std::string, ChronoStatisticEntry> entryTab;  ///< map that represents all values<
    std::vector<std::string> callOrder;                          ///< stores the function call order<
};

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief   statistic
/// @details This is the only instance of the class "ChronoStatistic"
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

static ChronoStatistic chronoStatistic;

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief   measurement point
/// @details This class hold the information of the active measurement point.
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class ChronoMeasurePoint final
{
public:
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief constructor
    /// @details start timepoints are setr to the current value of the steady clock
    /// @param[in] function function name of the entry
    /// @param[in] file filename where the mesurement point is assigned to in the source
    /// @param[in] lineno line number where the mesurement point is assigned to in the source
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    ChronoMeasurePoint(const char* function, const char* file, const int lineno)
    {
        timePoint = std::chrono::steady_clock::now();
        timeLastStart = timePoint;
        // search for last slash
        const char* baseName = strrchr(file, '/');
        if (!baseName)
        {
            baseName = file;
        }
        else
        {
            // rip off leading slash
            ++baseName;
        }
        timeMeasureName = "(" + std::string(baseName) + ":" + std::to_string(lineno) + ")" + std::string(function);
        timeNetto = std::chrono::microseconds::zero();
    }

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief const copy constructor
    /// @details default implementation
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    ChronoMeasurePoint(const ChronoMeasurePoint& c) = default;
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief copy constructor
    /// @details default implementation
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    ChronoMeasurePoint(ChronoMeasurePoint&& c) = default;
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief const assignment operator
    /// @details default implementation
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    ChronoMeasurePoint&
    operator=(const ChronoMeasurePoint& c) = default;
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief assignment operator
    /// @details default implementation
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    ChronoMeasurePoint&
    operator=(ChronoMeasurePoint&& c) = default;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief destructor
    /// @details not virtual because this class is final and not derived
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    ~ChronoMeasurePoint()
    { }

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief get time point
    /// @details returns the time when this object was created
    /// @return time point of the creation of this object
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    const std::chrono::time_point<std::chrono::steady_clock>&
    getTimePoint() const
    {
        return timePoint;
    }

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief stop
    /// @details stop the measurement for this entry and add it to the statistics
    /// @param[in] currentTime current time, needed for calculation of duration.
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    void
    stop(const std::chrono::time_point<std::chrono::steady_clock>& currentTime) noexcept
    {
        std::chrono::microseconds timeBrutto =
            std::chrono::duration_cast<std::chrono::microseconds>(currentTime - timePoint);
        stopNetto(currentTime);
    #ifdef ENABLE_CHRONO_PRINT_EACHLINE
        std::cerr << "#CHRONO# " << timeMeasureName << ": brutto time = " << timeBrutto.count()
                  << ", netto time = " << timeNetto.count() << "\n";
    #endif
        chronoStatistic.addToStatistic(timeMeasureName, timeBrutto, timeNetto);
    }

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief stop netto
    /// @details stop the netto time calculation. This is done because a "ChronoMeasurePoint" lower in the call
    ///          hierarchy will be measured now
    /// @param[in] currentTime current time, needed for calculation of duration.
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    void
    stopNetto(const std::chrono::time_point<std::chrono::steady_clock>& currentTime) noexcept
    {
        timeNetto += std::chrono::duration_cast<std::chrono::microseconds>(currentTime - timeLastStart);
    }

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief restart netto
    /// @details restart tne the netto time calculation. This is done because a "ChronoMeasurePoint" lower in the call
    ///          hierarchy was stopped.
    /// @param[in] currentTime current time, needed for calculation of duration.
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    void
    restartNetto(const std::chrono::time_point<std::chrono::steady_clock>& currentTime) noexcept
    {
        timeLastStart = currentTime;
    }

private:
    std::chrono::time_point<std::chrono::steady_clock> timePoint;  ///< start time point, needed for brutto time measurement
    std::chrono::time_point<std::chrono::steady_clock> timeLastStart;  ///< time point for last start, needed for netto time measurement
    std::chrono::microseconds timeNetto;                               ///< accumulated times for netto timing
    std::string timeMeasureName;                                       ///< name of this entry
};

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief measurement caller history.
/// @details this stack holds the current measurement point at the top and the still activate measurement points of
///          the calling instances on a stack. Each thread has its own stack (implemented via "thread local storage"),
///          so there is no mutex needed to access to the stack.
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

static thread_local std::stack<ChronoMeasurePoint> chronoHistory;

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief start measurement
/// @details activates a new measurement starting point. The current measurements "netto" measurement will be stopped,
///          but the "brutto" measurement of the current measurement will go on. A new "ChronoMeasurePoint" will be
///          create and will be pushed to the "chronoHistory" stack.
/// @param[in] function function name of the measure point
/// @param[in] file file name where the measure start point is located
/// @param[in] lineno line number where the measure start point is located
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void
ChronoMeasurement::startMeasure(const char* function, const char* file, const int lineno) noexcept
{
    ChronoMeasurePoint newMeasure(function, file, lineno);
    if (!chronoHistory.empty())
    {
        chronoHistory.top().stopNetto(newMeasure.getTimePoint());
    }
    chronoHistory.push(newMeasure);
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief stop measurement
/// @details The last measurement point will be stopped, add to the statistics and popped from the "chronoHistory"
///          stack.
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void
ChronoMeasurement::stopMeasure() noexcept
{
    if (chronoHistory.empty())
    {
        std::cerr << "********** empty ChronoMeasurement stack, should never happen\n";
        exit(-1);
    }
    const std::chrono::time_point<std::chrono::steady_clock> actualTime = std::chrono::steady_clock::now();
    chronoHistory.top().stop(actualTime);
    chronoHistory.pop();
    if (!chronoHistory.empty())
    {
        chronoHistory.top().restartNetto(actualTime);
    }
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief reset measurement
/// @details all entries of the "chronoStatistic" will be eliminated
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void
ChronoMeasurement::resetMeasure() noexcept
{
    chronoStatistic.reset();
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief print out measurement
/// @details all entries of the "chronoStatistic" will be put to stderr
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void
ChronoMeasurement::printoutMeasure() noexcept
{
    chronoStatistic.printStatistic();
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief print out call order
/// @details call order stored in "chronoStatistic" will be put to stderr. If limit is zero, all stored call order are
///          printed
/// @param[in] limit number of call order to be printed
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void
ChronoMeasurement::printoutCallOrder(const unsigned int limit) noexcept
{
    chronoStatistic.printCallOrder(limit);
}

}  // namespace utils

#endif  // ENABLE_CHRONO_MEASUREMENT
