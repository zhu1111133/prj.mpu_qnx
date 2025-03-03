//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © [2022-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <typeinfo>

#include "ara/core/core_error_domain.h"
#include "log_cfg_adaptor_error.h"

using namespace ::testing;
using namespace ara::core;
using namespace bosch::vrte::log::core;
using ::testing::Eq;
using ::testing::Lt;
using ::testing::Ne;
using ::testing::Not;

class LogCfgAdaptorErrorDomain_UT : public Test {
   public:
    LogCfgAdaptorErrorDomain LogCfgAdaptorErrorDomain_instance;
    static const char* domain_name;
    static const char* ok_message;
    static const char* invalid_param_message;
    static const char* default_value_message;
    static const char* initialization_error_message;
    static const char* loading_config_error_message;
    static const char* memory_allocation_failure_message;
    static const char* unknown_error_message;
};

const char* LogCfgAdaptorErrorDomain_UT::domain_name = "LogCfgAdaptor";
const char* LogCfgAdaptorErrorDomain_UT::ok_message = "method completed successfully";
const char* LogCfgAdaptorErrorDomain_UT::invalid_param_message = "an invalid parameter was passed to a method";
const char* LogCfgAdaptorErrorDomain_UT::default_value_message =
    "config could not be loaded, defaults are being returned";
const char* LogCfgAdaptorErrorDomain_UT::initialization_error_message =
    "config initialization with flatcfg ran into an error";
const char* LogCfgAdaptorErrorDomain_UT::loading_config_error_message = "config load with flatcfg ran into an error";
const char* LogCfgAdaptorErrorDomain_UT::memory_allocation_failure_message = "failed to allocate memory";
const char* LogCfgAdaptorErrorDomain_UT::unknown_error_message = "unknown log_cfg_adaptor error";

TEST_F(LogCfgAdaptorErrorDomain_UT, Name_ReturnsLogCfgAdaptorDomainName) {
    // Arrange, Act, Assert
    ASSERT_STREQ(domain_name, LogCfgAdaptorErrorDomain_instance.Name());
}

TEST_F(LogCfgAdaptorErrorDomain_UT, Message_ReturnsLogCfgAdaptorErrcMessage) {
    // Arrange, Act, Assert
    ASSERT_STREQ(ok_message, LogCfgAdaptorErrorDomain_instance.Message(static_cast<int>(log_cfg_adaptor_errc::kOk)));
    ASSERT_STREQ(invalid_param_message,
                 LogCfgAdaptorErrorDomain_instance.Message(static_cast<int>(log_cfg_adaptor_errc::kInvalidParam)));
    ASSERT_STREQ(default_value_message,
                 LogCfgAdaptorErrorDomain_instance.Message(static_cast<int>(log_cfg_adaptor_errc::kDefaultValue)));
    ASSERT_STREQ(initialization_error_message, LogCfgAdaptorErrorDomain_instance.Message(
                                                   static_cast<int>(log_cfg_adaptor_errc::kInitializationError)));
    ASSERT_STREQ(loading_config_error_message,
                 LogCfgAdaptorErrorDomain_instance.Message(static_cast<int>(log_cfg_adaptor_errc::kLoadConfigError)));
    ASSERT_STREQ(
        memory_allocation_failure_message,
        LogCfgAdaptorErrorDomain_instance.Message(static_cast<int>(log_cfg_adaptor_errc::kMemoryAllocationFailed)));
    ASSERT_STREQ(unknown_error_message, LogCfgAdaptorErrorDomain_instance.Message(10054));
}

TEST_F(LogCfgAdaptorErrorDomain_UT, ThrowAsException_ThrowsLogCfgAdaptorException) {
    // Arrange
    ErrorCode const error_code(log_cfg_adaptor_errc::kInitializationError);
    constexpr LogCfgAdaptorErrorDomain cfg_adaptor_error_domain;

    ASSERT_THROW(
        try { cfg_adaptor_error_domain.ThrowAsException(error_code); } catch (const LogCfgAdaptorException& cfg_ex) {
            // Assert
            ASSERT_STREQ(initialization_error_message, cfg_ex.what());
            throw;
        },
        LogCfgAdaptorException);  // Assert
}

TEST_F(LogCfgAdaptorErrorDomain_UT, GetLogCfgAdaptorErrorDomain_ReturnsLogCfgAdaptorErrorDomain) {
    // Arrange, Act, Assert
    ASSERT_STREQ(domain_name, GetLogCfgAdaptorErrorDomain().Name());
}

TEST_F(LogCfgAdaptorErrorDomain_UT, MakeErrorCode_ReturnsValidErrorCodeInstance_CreateErrorCode) {
    // Arrange
    const std::int32_t random_data_test = 452;

    // Act
    ErrorCode constexpr m_err = MakeErrorCode(log_cfg_adaptor_errc::kInvalidParam, random_data_test);
    ErrorCode constexpr m_err2 = MakeErrorCode(log_cfg_adaptor_errc::kDefaultValue, 854);

    // Assert
    ASSERT_EQ(m_err.Value(), 1);
    ASSERT_STREQ(m_err.Domain().Name(), domain_name);
    ASSERT_EQ(m_err.SupportData(), random_data_test);
    ASSERT_EQ(m_err.Message(), invalid_param_message);

    ASSERT_EQ(m_err2.Value(), 2);
    ASSERT_EQ(m_err2.Message(), default_value_message);

    ASSERT_NO_THROW(MakeErrorCode(log_cfg_adaptor_errc::kInvalidParam, random_data_test));
}

TEST_F(LogCfgAdaptorErrorDomain_UT, ErrorDomainIdentifier_IsUnique) {
    // Arrange, Act
    ErrorDomain const& cfg_adaptor = GetLogCfgAdaptorErrorDomain();

    // Assert
    ASSERT_TRUE(sizeof(uint64_t) == sizeof(cfg_adaptor.Id()));
    ASSERT_EQ(0x8000000000000017, cfg_adaptor.Id());
    ASSERT_TRUE(cfg_adaptor.Id() != GetCoreErrorDomain().Id());
}

TEST_F(LogCfgAdaptorErrorDomain_UT, ErrorDomainRange) {
    // Arrange, Act
    ErrorDomain const& cfg_adaptor = GetLogCfgAdaptorErrorDomain();
    auto num = cfg_adaptor.Id();
    auto bitIsSet = [&](const int& bit_position) -> bool {
        auto new_num = num >> (bit_position - 1);
        return (new_num & 1);
    };

    // Assert
    ASSERT_TRUE(bitIsSet(64));   // checks if bit #63 is set
    ASSERT_FALSE(bitIsSet(63));  // cheks if bit #62 is unset
}

TEST_F(LogCfgAdaptorErrorDomain_UT, ErrorDomainTypeProperties) {
    // Arrange, Act, Assert
    ASSERT_TRUE((std::is_literal_type<LogCfgAdaptorErrorDomain>::value));
}

TEST_F(LogCfgAdaptorErrorDomain_UT, StaticTypeProperties) {
    // Arrange, Act, Assert
    ASSERT_TRUE((std::is_same<LogCfgAdaptorErrorDomain::Errc, log_cfg_adaptor_errc>::value));
    ASSERT_TRUE((std::is_same<LogCfgAdaptorErrorDomain::Exception, LogCfgAdaptorException>::value));
}

TEST_F(LogCfgAdaptorErrorDomain_UT, LogCfgAdaptorErrorDomain_ConstructLogCfgAdaptorErrorDomainInstance) {
    // Arrange, Act
    constexpr LogCfgAdaptorErrorDomain cfg_adaptor_error_domain;

    // Assert
    ASSERT_EQ(GetLogCfgAdaptorErrorDomain().Id(), cfg_adaptor_error_domain.Id());
    ASSERT_TRUE((std::is_base_of<ErrorDomain, LogCfgAdaptorErrorDomain>::value));
}

TEST_F(LogCfgAdaptorErrorDomain_UT, LogCfgAdaptorException_ConstructLogCfgAdaptorExceptionInstance) {
    // Arrange, Act
    constexpr ErrorCode ec = MakeErrorCode(log_cfg_adaptor_errc::kOk, 0);
    LogCfgAdaptorException cfg_adaptor_exception(ec);

    // Assert
    ASSERT_TRUE((std::is_base_of<Exception, LogCfgAdaptorException>::value));
    ASSERT_EQ(static_cast<ErrorDomain::CodeType>(log_cfg_adaptor_errc::kOk), cfg_adaptor_exception.Error().Value());
}

TEST_F(LogCfgAdaptorErrorDomain_UT, LogCfgAdaptorErrorDomain_IdentifierComparision) {
    // Arrange
    constexpr CoreErrorDomain core;
    constexpr LogCfgAdaptorErrorDomain cfg_adaptor1;
    constexpr LogCfgAdaptorErrorDomain cfg_adaptor2;

    // Act & Assert
    ASSERT_TRUE(cfg_adaptor1 == cfg_adaptor1);
    ASSERT_FALSE(cfg_adaptor1 == core);
    ASSERT_TRUE(cfg_adaptor1 != core);
    ASSERT_FALSE(cfg_adaptor1 != cfg_adaptor2);
}
