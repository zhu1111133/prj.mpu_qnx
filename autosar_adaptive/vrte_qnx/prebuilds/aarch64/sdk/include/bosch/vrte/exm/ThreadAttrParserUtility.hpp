//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file         ThreadAttrParserUtility.hpp
/// @brief        Provides interfaces to gather the user configured thread attributes
/// @author

#ifndef _THREADATTRPARSERUTILITY_HPP_INCLUDED
#define _THREADATTRPARSERUTILITY_HPP_INCLUDED

#include "IThreadAttrParserUtility.hpp"
#include "utils/String.hpp"
#include "utils/PrimaryConfig.hpp"

namespace bosch
{
namespace vrte
{
namespace exm
{

/// @brief Class which provides interfaces to gather the user configured thread attributes
class ThreadAttrParserUtility : public IThreadAttrParserUtility
{
public:
    /// @brief Constructor
    ThreadAttrParserUtility() : IThreadAttrParserUtility(), jsonString(), json_char_count(0U) {}

    /// @brief Destructor
    ~ThreadAttrParserUtility() noexcept override = default;

    /// @brief prevent copy construction
    /// @private
    ThreadAttrParserUtility(const ThreadAttrParserUtility& other) = delete;

    /// @brief prevent copy assignment
    /// @private
    ThreadAttrParserUtility& operator=(const ThreadAttrParserUtility& other) = delete;

    /// @brief Intended for adding sub-node array encountered during thread attribute parsing to an object
    /// @details However, it intentionally ignores the provided parameter
    /// Instead, it logs a warning message indicating the presence of an unexpected JSON object
    /// @param name The parameter is intentionally ignored
    /// @return Always returns false, signifying an error condition or an unexpected situation during parsing
    virtual bool CreateAndEnterSubnodeArrayToObject(const char* name) noexcept override;

    /// @brief Create and enter a subnode array into an array during thread attribute parsing.
    /// @details Logs a warning message indicating the presence of an unexpected JSON object during the parsing process
    /// @return Always returns false
    virtual bool CreateAndEnterSubnodeArrayToArray() noexcept override;

    /// @brief Intended for creating and adding a sub-node object encountered during thread attribute parsing to an object
    /// @details However, it intentionally ignores the provided parameter
    /// Instead, it logs a warning message indicating the presence of an unexpected JSON object
    /// @param name The parameter is intentionally ignored
    /// @return Always returns false, signifying an error condition or an unexpected situation during parsing
    virtual bool CreateAndEnterSubnodeObjectToObject(const char* name) noexcept override;

    /// @brief Create and enter a subnode object into an array during thread attribute parsing.
    /// @details Logs a warning message indicating the presence of an unexpected JSON object during the parsing process
    /// @return Always returns false
    virtual bool CreateAndEnterSubnodeObjectToArray() noexcept override;

    /// @brief Intended for adding string value encountered during thread attribute parsing to an array
    /// @details However, it intentionally ignores the provided parameter
    /// Instead, it logs a warning message indicating the presence of an unexpected JSON object
    /// @param value The parameter is intentionally ignored
    /// @return Always returns false, signifying an error condition or an unexpected situation during parsing
    virtual bool AddStringToArray(const char* value) noexcept override;

    /// @brief Intended for adding boolean values encountered during thread attribute parsing to an array
    /// @details However, it intentionally ignores the provided boolean value
    /// Instead, it logs a warning message indicating the presence of an unexpected JSON object
    /// @param value The boolean value that is intentionally ignored
    /// @return Always returns false, signifying an error condition or an unexpected situation during parsing
    virtual bool AddBoolToArray(const bool value) noexcept override;

    /// @brief Intended for adding double encountered during thread attribute parsing to an array
    /// @details However, it intentionally ignores the provided parameter
    /// Instead, it logs a warning message indicating the presence of an unexpected JSON object
    /// @param value The parameter is intentionally ignored
    /// @return Always returns false, signifying an error condition or an unexpected situation during parsing
    virtual bool AddDoubleToArray(const double value) noexcept override; // PRQA S 2427 # This is an abstract interface defined outside ExM.
                                                                         // Furthermore, this interface function will not be used by ExM.

    /// @brief Add an int32_t value to an array
    /// @details It intentionally ignores the provided value and logs a warning message about encountering an unexpected JSON object
    /// @param value The int32_t value to be ignored (unused parameter)
    /// @return Always returns false
    virtual bool AddInt32ToArray(const int32_t value) noexcept override;

    /// @brief Add a null value to an array
    /// @details It intentionally ignores the provided value and logs a warning message about encountering an unexpected JSON object
    /// @return Always returns false
    virtual bool AddNullToArray() noexcept override;

    /// @brief Add a string key-value pair to an json object
    /// @param name The name of the string key to be added
    /// @param value The value associated with the string key
    /// @return true if the operation was successful, otherwise false
    virtual bool AddStringToObject(const char* name, const char* value) noexcept override;

    /// @brief Add a boolean value to an array
    /// @details The parameters are intentionally ignored within the function. It logs a warning message about encountering an unexpected
    /// JSON object
    /// @param name Unused parameter
    /// @param value Unused parameter
    /// @return Always returns false
    virtual bool AddBoolToObject(const char* name, const bool value) noexcept override;

    /// @brief Add a double value to an json object
    /// @details The parameters are intentionally ignored within the function. It logs a warning message about encountering an unexpected
    /// JSON object
    /// @param name Unused parameter
    /// @param value Unused parameter
    /// @return Always returns false
    virtual bool AddDoubleToObject(
            const char* name, const double value) noexcept override; // PRQA S 2427 # This is an abstract interface defined outside ExM.
                                                                     // Furthermore, this interface function will not be used by ExM.

    /// @brief Add an integer value with a specified name to an json object
    /// @param name The name to associate with the integer value in the JSON object
    /// @param value The integer value to be added to the JSON object
    /// @return true if the operation was successful, otherwise false
    virtual bool AddInt32ToObject(const char* name, const int32_t value) noexcept override;

    /// @brief Add a null value to a JSON object with the specified name
    /// @details It intentionally ignores the provided value and logs a warning message about encountering an unexpected JSON object
    /// @param name The name identifying the attribute in the JSON object
    /// @return Always returns false
    virtual bool AddNullToObject(const char* name) noexcept override;

    /// @brief Close an array and leave the current subnode in the thread attribute parser utility
    /// @details This function only logs a warning about encountering an unexpected json object
    /// @return Always returns false
    virtual bool CloseArrayAndLeaveSubnode() noexcept override;

    /// @brief Close an json object and leave the current subnode in the thread attribute parser utility
    /// @details This function only logs a warning about encountering an unexpected json object
    /// @return Always returns false
    virtual bool CloseObjectAndLeaveSubnode() noexcept override;

    /// @brief Get the next character from the JSON string during parsing
    /// @param c A reference to a character variable where the next character will be stored
    /// @return true if the operation was successful, otherwise false
    virtual bool getc_implementation(char& c) noexcept override;

    // @brief Set the input string for the thread attribute parser
    /// @param inputString A pointer to the input string to be processed by the parser
    /// @return ::exm::StdReturnType::OK if the input string is successfully set and is not empty
    ///         ::exm::StdReturnType::INVALID_ARGUMENTS if the input string pointer is nullptr
    ///         ::exm::StdReturnType::NOT_APPLICABLE if the input string is successfully set but is empty
    virtual ::exm::StdReturnType setInputString(const char* inputString) override;

private:
    ::exm::utils::String<::exm::utils::ARG_ENV_SIZE> jsonString; ///< String to store json input
    uint32_t json_char_count;                                    ///< json char counter
};
} // namespace exm
} // namespace vrte
} // namespace bosch

#endif // _THREADATTRPARSERUTILITY_HPP_INCLUDED
