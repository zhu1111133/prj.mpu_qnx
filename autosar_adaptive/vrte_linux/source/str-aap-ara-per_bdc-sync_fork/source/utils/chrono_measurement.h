/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef UTILS_CHRONO_MEASUREMENT_H
#define UTILS_CHRONO_MEASUREMENT_H

#ifndef ENABLE_LOGGER                 /// "ENABLE_LOGGER" is not active for UTs, so "CHRONO" is disabled in UTs

    #undef ENABLE_CHRONO_MEASUREMENT  /// activate the CHRONO subsystem
#endif

#ifdef ENABLE_CHRONO_MEASUREMENT

    /// switches

    /// enable this for enhance naming prinit for functions
    #define PRETTY_FUNCTION_SUPPORTED
    /// enable this to get an output for each measurement time point. If this is disabled, only the statistics at end is
    /// printed
    #undef ENABLE_CHRONO_PRINT_EACHLINE

namespace utils
{

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief   This class contains the both static function "startMeasure" and "stopMeasure"
/// @details This class is the entry API class to access the chrono time measurement subsystem.
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class ChronoMeasurement final
{
public:
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief start measurement
    /// @details activates a new measurement starting point. The current measurements "netto" measurement will be
    ///          stopped, but the "brutto" measurement of the current measurement will go on. A new "ChronoMeasurePoint"
    ///          will be create and will be pushed to the "chronoHistory" stack.
    /// @param[in] function function name of the measure point
    /// @param[in] file file name where the measure start point is located
    /// @param[in] lineno line number where the measure start point is located
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    static void
    startMeasure(const char* function, const char* file, const int lineno) noexcept;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief stop measurement
    /// @details The last measurement point will be stopped, add to the statistics and popped from the "chronoHistory"
    ///          stack.
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    static void
    stopMeasure() noexcept;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief reset measurement
    /// @details all entries of the "chronoStatistic" will be eliminated
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    static void
    resetMeasure() noexcept;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief print out measurement
    /// @details all entries of the "chronoStatistic" will be put to stderr
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    static void
    printoutMeasure() noexcept;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief print out call order
    /// @details all entries of the call order in "chronoStatistic" will be put to stderr
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    static void
    printoutCallOrder(const unsigned int limit = 0) noexcept;
};

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief Guard class for "ChronoMeasurement" "startMeasure" and "stopMeasure" method.
/// @details This class is a guard to make the "ChronoMeasurement" function calls easier to handle. Its handling is
///          similar to the handling of a LockGuard of the "std" library
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class ChronoMeasureGuard final
{
public:
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief default constructor
    /// @details calls "startMeasure" to create a new "ChronoMeasurePoint". The "stopMeasure" will be automatically
    ///          called in the destructor of this class.
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    ChronoMeasureGuard(const char* function, const char* file, const int lineno)
    {
        ChronoMeasurement::startMeasure(function, file, lineno);
    }

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief destructor
    /// @details call the "stopMeasure" of the current activate measure point.
    ///          The destructor is not virtual because "ChronoMeasureGuard" is final
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    ~ChronoMeasureGuard()
    {
        ChronoMeasurement::stopMeasure();
    }
};

}  // namespace utils

    #ifdef PRETTY_FUNCTION_SUPPORTED

        ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        /// @brief CHRONO_MEASUREMENT macro with "__PRETTY_FUNCTION__"
        /// @details add this at the beginning of the function to measure to define a start point at the start of the function.
        ///          The stop point at leaving of the function will be created automatically
        ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

        #define CHRONO_MEASUREMENT utils::ChronoMeasureGuard chronoGuard(__PRETTY_FUNCTION__, __FILE__, __LINE__);

        ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        /// @brief CHRONO_MEASUREMENT_START macro with "__PRETTY_FUNCTION__"
        /// @details define start point for measurement. "CHRONO_MEASUREMENT_STOP" must be set adequate
        ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

        #define CHRONO_MEASUREMENT_START \
            utils::ChronoMeasurement::startMeasure(__PRETTY_FUNCTION__, __FILE__, __LINE__);

    #else  // PRETTY_FUNCTION_SUPPORTED

        ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        /// @brief CHRONO_MEASUREMENT macro with "__func__"
        /// @details add this at the beginning of the function to measure to define a start point at the start of the function.
        ///          The stop point at leaving of the function will be created automatically
        ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        #define CHRONO_MEASUREMENT utils::ChronoMeasureGuard chronoGuard(__func__, __FILE__, __LINE__);

        ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        /// @brief CHRONO_MEASUREMENT_START macro with "__func__"
        /// @details define start point for measurement. "CHRONO_MEASUREMENT_STOP" must be set adequate
        ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

        #define CHRONO_MEASUREMENT_START utils::ChronoMeasurement::startMeasure(__func__, __FILE__, __LINE__);

    #endif  // PRETTY_FUNCTION_SUPPORTED

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief CHRONO_MEASUREMENT macro with user defined name
    /// @details add this at the beginning of the function to measure to define a start point at the start of the function.
    ///          The stop point at leaving of the function will be created automatically
    /// @param[in] name user defined name of the measure point as C string
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    #define CHRONO_NAMED_MEASUREMENT(name) utils::ChronoMeasureGuard chronoGuard(name, __FILE__, __LINE__);

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief CHRONO_MEASUREMENT_START macro with user defined name
    /// @details define start point for measurement. "CHRONO_MEASUREMENT_STOP" must be set adequate
    /// @param[in] name user defined name of the measure point as C string
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    #define CHRONO_MEASUREMENT_NAMED_START(name) utils::ChronoMeasurement::startMeasure(name, __FILE__, __LINE__);

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief CHRONO_MEASUREMENT_STOP macro
    /// @details the "closing bracket" of a "CHRONO_MEASUREMENT_START" or "CHRONO_MEASUREMENT_NAMED_START" call.
    ///          If the start macro is missing, it will result in buggy behavior.
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    #define CHRONO_MEASUREMENT_STOP utils::ChronoMeasurement::stopMeasure();

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief CHRONO_MEASUREMENT_RESET macro
    /// @details reset the current measurement
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    #define CHRONO_MEASUREMENT_RESET utils::ChronoMeasurement::resetMeasure();

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief CHRONO_MEASUREMENT_PRINTOUT macro
    /// @details Print out the measurement
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    #define CHRONO_MEASUREMENT_PRINTOUT utils::ChronoMeasurement::printoutMeasure();

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief CHRONO_MEASUREMENT_PRINTCALLORDER macro
    /// @details Print out the call order
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    #define CHRONO_MEASUREMENT_PRINTCALLORDER utils::ChronoMeasurement::printoutCallOrder();

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief CHRONO_MEASUREMENT_PRINTCALLORDER_LIMIT macro
    /// @details Print out the call order with limit as an argument. If limit is zero, all stored call order are printed
    /// @param[in] limit number of call order to be printed
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    #define CHRONO_MEASUREMENT_PRINTCALLORDER_LIMIT(limit) utils::ChronoMeasurement::printoutCallOrder(limit);

#else  // ENABLE_CHRONO_MEASUREMENT

    /// empty CHRONO macros for disabled CHRONO subsystem

    #define CHRONO_MEASUREMENT (void)(0)
    #define CHRONO_NAMED_MEASUREMENT(name)
    #define CHRONO_MEASUREMENT_START
    #define CHRONO_MEASUREMENT_NAMED_START(name)
    #define CHRONO_MEASUREMENT_STOP

    #define CHRONO_MEASUREMENT_RESET
    #define CHRONO_MEASUREMENT_PRINTOUT
    #define CHRONO_MEASUREMENT_PRINTCALLORDER
    #define CHRONO_MEASUREMENT_PRINTCALLORDER_LIMIT(limit)

#endif  // ENABLE_CHRONO_MEASUREMENT
#endif  // UTILS_CHRONO_MEASUREMENT_H
