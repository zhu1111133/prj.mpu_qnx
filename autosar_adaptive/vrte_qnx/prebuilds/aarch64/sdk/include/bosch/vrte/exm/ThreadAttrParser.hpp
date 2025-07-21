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
/// @file         ThreadAttrParser.hpp
/// @brief        Provides interfaces to parse a thread attribute
/// @author

#ifndef _THREADATTRPARSER_HPP_INCLUDED
#define _THREADATTRPARSER_HPP_INCLUDED

#include "utils/StdReturnType.hpp"
#include "IThreadAttrParserUtility.hpp"
#include "json/json_parser_interface.h"
#include <pthread.h>

namespace bosch
{
namespace vrte
{
namespace exm
{

/// @brief Class which provides interfaces to parse a thread attribute
class ThreadAttrParser
{
public:
    /// @brief Constructor
    ThreadAttrParser(IThreadAttrParserUtility& parserUtility);

    /// @brief Destructor
    ~ThreadAttrParser();

    /// @brief prevent copy construction
    /// @private
    ThreadAttrParser(const ThreadAttrParser& other) = delete;

    /// @brief prevent copy assignment
    /// @private
    ThreadAttrParser& operator=(const ThreadAttrParser& other) = delete;

    /// @brief      Parses the given thread attribute reference
    /// @param[in]  threadAttrRef Thread attribute reference
    /// @param[out] threadAttr Pointer to pthread attributes
    /// @return     OK on success, GENERAL_ERROR on failure.
    ::exm::StdReturnType parseAttr(const char* threadAttrRef, pthread_attr_t* threadAttr);

    /// @brief Gets the thread name prefix
    /// @return Pointer to string holding thread name prefix
    /// @retval Empty if not configured
    const ThreadNamePrefix* getThreadNamePrefix() const;

    /// @brief Gets the thread runmask
    /// @return Thread runmask
    /// @retval All cores if not configured
    const RunMask* getThreadRunmask() const;

    /// @brief Gets the thread stack size
    /// @return Thread stack size
    /// @retval nullptr if not configured
    const uint32_t* getThreadStackSize() const;

private:
    /// @brief Stores thread attributes
    ::exm::StdReturnType storeAttr(pthread_attr_t* threadAttr);

    /// @brief Stores scheduling policy in pthreadSchedPol
    ::exm::StdReturnType storeAttrSchedPol(pthread_attr_t* threadAttr);

    /// @brief Parses thread attributes using json parser
    ::exm::StdReturnType doParsing(const char* threadAttrRef);

    /// @brief Verifies json parser error
    /// @param[in] errorCode One of JSON_xxx_ERROR values
    /// @return exm::StdReturnType::OK if errorCode is JSON_NO_ERROR, otherwise exm::StdReturnType::GENERAL_ERROR
    static ::exm::StdReturnType verifyJsonParserError(bosch::vrte::json::JsonError const& errorCode);

    IThreadAttrParserUtility& attrParserUtility;        ///< Interface to thread attribute parser utility
    ::exm::utils::AlignedStorage_t<1024U> parserMemory; ///< Memory space for parsing process
    bosch::vrte::json::JsonParserInterface* jsonParser; ///< Json parser interface
};
} // namespace exm
} // namespace vrte
} // namespace bosch

#endif // _THREADATTRPARSER_HPP_INCLUDED
