/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "config/_detail/init_value_parser.h"

#include "tests/common/result_helper.h"

#include "tests/mocks/mock_logging.h"

#include <gtest/gtest.h>

#include <algorithm>
#include <type_traits>
#include <utility>

using ::testing::Return;

using InitValueParser = config::_detail::InitValueParser;
using DataRequiredComSpecT = STRFlatBuffer::PersistencyDataRequiredComSpec;
using DataDeploymentT = STRFlatBuffer::PersistencyKeyValuePair;

using ara::per::PerErrc;

template <class T>
using InitArrayT = typename std::remove_const<typename std::remove_pointer<typename std::remove_reference<decltype(std::declval<T>().initValue_array())>::type>::type>::type;

template <class T>
using InitArrayElemT = typename InitArrayT<T>::value_type::element_type;


/// @brief Test suite fixture
template <class T>
class ConfigInitValueParser_UT : public ::testing::Test
{ };

TYPED_TEST_SUITE_P(ConfigInitValueParser_UT);


/// @brief DataT initValue_text is null, interpreted as empty string.
TYPED_TEST_P(ConfigInitValueParser_UT, ParseText_InitValueNull)
{
    using DataT = TypeParam;

    // setup
    DataT data;

    // expectations
    EXPECT_CALL(data, initValue_text()).WillRepeatedly(Return(nullptr));

    // test
    auto res = InitValueParser::parseInitValueText(data, "", "", "");
    EXPECT_EQ("", res);
}

/// @brief DataT initValue_text is empty.
TYPED_TEST_P(ConfigInitValueParser_UT, ParseText_InitValueEmpty)
{
    using DataT = TypeParam;

    // setup
    DataT data;
    std::string emptyInit;

    // expectations
    EXPECT_CALL(data, initValue_text()).WillRepeatedly(Return(&emptyInit));

    // test
    auto res = InitValueParser::parseInitValueText(data, "", "", "");
    EXPECT_EQ(emptyInit, res);
}

/// @brief DataT initValue_text is non-empty.
TYPED_TEST_P(ConfigInitValueParser_UT, ParseText_NonEmpty)
{
    using DataT = TypeParam;

    // setup
    DataT data;
    std::string goodInit = "success";

    // expectations
    EXPECT_CALL(data, initValue_text()).WillRepeatedly(Return(&goodInit));

    // test
    auto res = InitValueParser::parseInitValueText(data, "", "", "");
    EXPECT_EQ(goodInit, res);
}


/// @brief DataT initValue_numerical is null.
TYPED_TEST_P(ConfigInitValueParser_UT, ParseNumerical_InitValueNull)
{
    using DataT = TypeParam;

    // setup
    DataT data;

    // expectations
    EXPECT_CALL(data, initValue_numerical()).WillRepeatedly(Return(nullptr));

    // test
    auto res = InitValueParser::parseInitValueNumerical(data, "", "", "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief DataT initValue_numerical is empty.
TYPED_TEST_P(ConfigInitValueParser_UT, ParseNumerical_InitValueEmpty)
{
    using DataT = TypeParam;

    // setup
    DataT data;
    std::string emptyInit;

    // expectations
    EXPECT_CALL(data, initValue_numerical()).WillRepeatedly(Return(&emptyInit));

    // test
    auto res = InitValueParser::parseInitValueNumerical(data, "", "", "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(emptyInit, res.Value());
}

/// @brief DataT initValue_numerical has a non-numerical string.
TYPED_TEST_P(ConfigInitValueParser_UT, ParseNumerical_InitValueNonNumerical)
{
    using DataT = TypeParam;

    // setup
    DataT data;
    std::string nonNumericalInit = "not a number";

    // expectations
    EXPECT_CALL(data, initValue_numerical()).WillRepeatedly(Return(&nonNumericalInit));

    // test
    auto res = InitValueParser::parseInitValueNumerical(data, "", "", "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(nonNumericalInit, res.Value());
}

/// @brief DataT initValue_numerical is non-empty with a numerical value.
TYPED_TEST_P(ConfigInitValueParser_UT, ParseNumerical_InitValueNumerical)
{
    using DataT = TypeParam;

    // setup
    DataT data;
    std::string numericalInit = "not a number";

    // expectations
    EXPECT_CALL(data, initValue_numerical()).WillRepeatedly(Return(&numericalInit));

    // test
    auto res = InitValueParser::parseInitValueNumerical(data, "", "", "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(numericalInit, res.Value());
}


/// @brief DataT initValue_array is null.
TYPED_TEST_P(ConfigInitValueParser_UT, ParseArray_InitValueNull)
{
    using DataT = TypeParam;

    // setup
    DataT data;

    // expectations
    EXPECT_CALL(data, initValue_array()).WillRepeatedly(Return(nullptr));

    // test
    auto res = InitValueParser::parseInitValueArray(data, "", "", "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res.Value().empty());
}

/// @brief DataT initValue_array is empty.
TYPED_TEST_P(ConfigInitValueParser_UT, ParseArray_InitValueEmpty)
{
    using DataT = TypeParam;
    using ArrT = InitArrayT<DataT>;  // vector<unique_ptr<T>>

    // setup
    DataT data;
    ArrT emptyArray;

    // expectations
    EXPECT_CALL(data, initValue_array()).WillRepeatedly(Return(&emptyArray));

    // test
    auto res = InitValueParser::parseInitValueArray(data, "", "", "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res.Value().empty());
}

/// @brief DataT initValue_array element is null.
TYPED_TEST_P(ConfigInitValueParser_UT, ParseArray_InitValueElementNull)
{
    using DataT = TypeParam;
    using ArrT = InitArrayT<DataT>;  // vector<unique_ptr<T>>

    // setup
    DataT data;
    ArrT badArray;
    badArray.emplace_back(nullptr);

    // expectations
    EXPECT_CALL(data, initValue_array()).WillRepeatedly(Return(&badArray));

    // test
    auto res = InitValueParser::parseInitValueArray(data, "", "", "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief DataT initValue_array element value_kind is null.
TYPED_TEST_P(ConfigInitValueParser_UT, ParseArray_InitValueElementKindNull)
{
    using DataT = TypeParam;
    using ArrT = InitArrayT<DataT>;       // vector<unique_ptr<T>>
    using ElemT = InitArrayElemT<DataT>;  // T

    // setup
    DataT data;
    ArrT badArray;
    badArray.emplace_back(std::make_unique<ElemT>());

    // expectations
    EXPECT_CALL(data, initValue_array()).WillRepeatedly(Return(&badArray));
    EXPECT_CALL(*badArray.front(), value_kind()).WillRepeatedly(Return(nullptr));

    // test
    auto res = InitValueParser::parseInitValueArray(data, "", "", "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief DataT initValue_array element value_kind is unsupported.
TYPED_TEST_P(ConfigInitValueParser_UT, ParseArray_InitValueElementKindUnsupported)
{
    using DataT = TypeParam;
    using ArrT = InitArrayT<DataT>;       // vector<unique_ptr<T>>
    using ElemT = InitArrayElemT<DataT>;  // T

    // setup
    DataT data;
    ArrT badArray;
    std::string unsupportedKind = "bad";
    badArray.emplace_back(std::make_unique<ElemT>());

    // expectations
    EXPECT_CALL(data, initValue_array()).WillRepeatedly(Return(&badArray));
    EXPECT_CALL(*badArray.front(), value_kind()).WillRepeatedly(Return(&unsupportedKind));


    // test
    auto res = InitValueParser::parseInitValueArray(data, "", "", "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigParsingFailed);
}

/// @brief DataT initValue_array is not homogenous.
TYPED_TEST_P(ConfigInitValueParser_UT, ParseArray_NotHomogenous)
{
    using DataT = TypeParam;
    using ArrT = InitArrayT<DataT>;       // vector<unique_ptr<T>>
    using ElemT = InitArrayElemT<DataT>;  // T

    // setup
    DataT data;
    ArrT heteroArray;
    std::string textKind = "TextValueSpecification";
    std::string textValue = "some text";
    std::string numericalKind = "NumericalValueSpecification";
    heteroArray.emplace_back(std::make_unique<ElemT>());
    heteroArray.emplace_back(std::make_unique<ElemT>());

    // expectations
    EXPECT_CALL(data, initValue_array()).WillRepeatedly(Return(&heteroArray));
    EXPECT_CALL(*heteroArray[0], value_kind()).WillRepeatedly(Return(&textKind));
    EXPECT_CALL(*heteroArray[0], value_text()).WillRepeatedly(Return(&textValue));
    EXPECT_CALL(*heteroArray[1], value_kind()).WillRepeatedly(Return(&numericalKind));

    // test
    auto res = InitValueParser::parseInitValueArray(data, "", "", "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigParsingFailed);
}

/// @brief DataT initValue_array is homogenous
TYPED_TEST_P(ConfigInitValueParser_UT, ParseArray_Homogenous)
{
    using DataT = TypeParam;
    using ArrT = InitArrayT<DataT>;       // vector<unique_ptr<T>>
    using ElemT = InitArrayElemT<DataT>;  // T

    // setup
    DataT data;
    ArrT homoArray;
    std::string textKind = "TextValueSpecification";
    std::vector<std::string> output { "a", "b", "c", "hello", "world", "bye"};

    // expectations
    EXPECT_CALL(data, initValue_array()).WillRepeatedly(Return(&homoArray));
    for (auto&& elem : output)
    {
        homoArray.emplace_back(std::make_unique<ElemT>());
        EXPECT_CALL(*homoArray.back(), value_kind()).WillRepeatedly(Return(&textKind));
        EXPECT_CALL(*homoArray.back(), value_text()).WillRepeatedly(Return(&elem));
    }

    // test
    auto res = InitValueParser::parseInitValueArray(data, "", "", "");
    ASSERT_RESULT_SUCCESS(res);
    ASSERT_EQ(output.size(), res.Value().size());
    EXPECT_TRUE(std::equal(output.begin(), output.end(), res.Value().begin()));
}

/// @brief DataT initValue_array element is Text, value_text is null.
TYPED_TEST_P(ConfigInitValueParser_UT, ParseArray_TextValueNull)
{
    using DataT = TypeParam;
    using ArrT = InitArrayT<DataT>;       // vector<unique_ptr<T>>
    using ElemT = InitArrayElemT<DataT>;  // T

    // setup
    DataT data;
    ArrT array;
    std::string textKind = "TextValueSpecification";
    array.emplace_back(std::make_unique<ElemT>());

    // expectations
    EXPECT_CALL(data, initValue_array()).WillRepeatedly(Return(&array));
    EXPECT_CALL(*array.back(), value_kind()).WillRepeatedly(Return(&textKind));
    EXPECT_CALL(*array.back(), value_text()).WillRepeatedly(Return(nullptr));

    // test
    auto res = InitValueParser::parseInitValueArray(data, "", "", "");
    ASSERT_RESULT_SUCCESS(res);
    ASSERT_EQ(1U, res.Value().size());
    EXPECT_EQ("", res.Value().back());
}

/// @brief DataT initValue_array element is Text, value_text is empty.
TYPED_TEST_P(ConfigInitValueParser_UT, ParseArray_TextValueEmpty)
{
    using DataT = TypeParam;
    using ArrT = InitArrayT<DataT>;       // vector<unique_ptr<T>>
    using ElemT = InitArrayElemT<DataT>;  // T

    // setup
    DataT data;
    ArrT array;
    std::string textKind = "TextValueSpecification";
    std::string textValueEmpty;
    array.emplace_back(std::make_unique<ElemT>());

    // expectations
    EXPECT_CALL(data, initValue_array()).WillRepeatedly(Return(&array));
    EXPECT_CALL(*array.back(), value_kind()).WillRepeatedly(Return(&textKind));
    EXPECT_CALL(*array.back(), value_text()).WillRepeatedly(Return(&textValueEmpty));

    // test
    auto res = InitValueParser::parseInitValueArray(data, "", "", "");
    ASSERT_RESULT_SUCCESS(res);
    ASSERT_EQ(1U, res.Value().size());
    EXPECT_EQ(textValueEmpty, res.Value().back());
}

/// @brief DataT initValue_array element is Text, value_text is non-empty.
TYPED_TEST_P(ConfigInitValueParser_UT, ParseArray_TextValueNonEmpty)
{
    using DataT = TypeParam;
    using ArrT = InitArrayT<DataT>;       // vector<unique_ptr<T>>
    using ElemT = InitArrayElemT<DataT>;  // T

    // setup
    DataT data;
    ArrT array;
    std::string textKind = "TextValueSpecification";
    std::string textValue = "not empty";
    array.emplace_back(std::make_unique<ElemT>());

    // expectations
    EXPECT_CALL(data, initValue_array()).WillRepeatedly(Return(&array));
    EXPECT_CALL(*array.back(), value_kind()).WillRepeatedly(Return(&textKind));
    EXPECT_CALL(*array.back(), value_text()).WillRepeatedly(Return(&textValue));

    // test
    auto res = InitValueParser::parseInitValueArray(data, "", "", "");
    ASSERT_RESULT_SUCCESS(res);
    ASSERT_EQ(1U, res.Value().size());
    EXPECT_EQ(textValue, res.Value().back());
}

/// @brief DataT initValue_array element is Numerical, value_numerical is null.
TYPED_TEST_P(ConfigInitValueParser_UT, ParseArray_NumericalValueNull)
{
    using DataT = TypeParam;
    using ArrT = InitArrayT<DataT>;       // vector<unique_ptr<T>>
    using ElemT = InitArrayElemT<DataT>;  // T

    // setup
    DataT data;
    ArrT array;
    std::string numericalKind = "NumericalValueSpecification";
    array.emplace_back(std::make_unique<ElemT>());

    // expectations
    EXPECT_CALL(data, initValue_array()).WillRepeatedly(Return(&array));
    EXPECT_CALL(*array.back(), value_kind()).WillRepeatedly(Return(&numericalKind));
    EXPECT_CALL(*array.back(), value_numerical()).WillRepeatedly(Return(nullptr));

    // test
    auto res = InitValueParser::parseInitValueArray(data, "", "", "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief DataT initValue_array element is Numerical, value_numerical is empty.
TYPED_TEST_P(ConfigInitValueParser_UT, ParseArray_NumericalValueEmpty)
{
    using DataT = TypeParam;
    using ArrT = InitArrayT<DataT>;       // vector<unique_ptr<T>>
    using ElemT = InitArrayElemT<DataT>;  // T

    // setup
    DataT data;
    ArrT array;
    std::string numericalKind = "NumericalValueSpecification";
    std::string numericalValueEmpty;
    array.emplace_back(std::make_unique<ElemT>());

    // expectations
    EXPECT_CALL(data, initValue_array()).WillRepeatedly(Return(&array));
    EXPECT_CALL(*array.back(), value_kind()).WillRepeatedly(Return(&numericalKind));
    EXPECT_CALL(*array.back(), value_numerical()).WillRepeatedly(Return(&numericalValueEmpty));

    // test
    auto res = InitValueParser::parseInitValueArray(data, "", "", "");
    ASSERT_RESULT_SUCCESS(res);
    ASSERT_EQ(1U, res.Value().size());
    EXPECT_EQ(numericalValueEmpty, res.Value().back());
}

/// @brief DataT initValue_array element is Numerical, value_numerical is non-numerical string.
TYPED_TEST_P(ConfigInitValueParser_UT, ParseArray_NumericalValueNonNumerical)
{
    using DataT = TypeParam;
    using ArrT = InitArrayT<DataT>;       // vector<unique_ptr<T>>
    using ElemT = InitArrayElemT<DataT>;  // T

    // setup
    DataT data;
    ArrT array;
    std::string numericalKind = "NumericalValueSpecification";
    std::string numericalValueBad = "not a number";
    array.emplace_back(std::make_unique<ElemT>());

    // expectations
    EXPECT_CALL(data, initValue_array()).WillRepeatedly(Return(&array));
    EXPECT_CALL(*array.back(), value_kind()).WillRepeatedly(Return(&numericalKind));
    EXPECT_CALL(*array.back(), value_numerical()).WillRepeatedly(Return(&numericalValueBad));

    // test
    auto res = InitValueParser::parseInitValueArray(data, "", "", "");
    ASSERT_RESULT_SUCCESS(res);
    ASSERT_EQ(1U, res.Value().size());
    EXPECT_EQ(numericalValueBad, res.Value().back());
}

/// @brief DataT initValue_array element is Numerical, value_numerical is numerical string.
TYPED_TEST_P(ConfigInitValueParser_UT, ParseArray_NumericalValueNumerical)
{
    using DataT = TypeParam;
    using ArrT = InitArrayT<DataT>;       // vector<unique_ptr<T>>
    using ElemT = InitArrayElemT<DataT>;  // T

    // setup
    DataT data;
    ArrT array;
    std::string numericalKind = "NumericalValueSpecification";
    std::string numericalValueGood = "12345";
    array.emplace_back(std::make_unique<ElemT>());

    // expectations
    EXPECT_CALL(data, initValue_array()).WillRepeatedly(Return(&array));
    EXPECT_CALL(*array.back(), value_kind()).WillRepeatedly(Return(&numericalKind));
    EXPECT_CALL(*array.back(), value_numerical()).WillRepeatedly(Return(&numericalValueGood));

    // test
    auto res = InitValueParser::parseInitValueArray(data, "", "", "");
    ASSERT_RESULT_SUCCESS(res);
    ASSERT_EQ(1U, res.Value().size());
    EXPECT_EQ(numericalValueGood, res.Value().back());
}


// clang-format off
REGISTER_TYPED_TEST_SUITE_P(ConfigInitValueParser_UT,
    ParseText_InitValueNull,
    ParseText_InitValueEmpty,
    ParseText_NonEmpty,
    ParseNumerical_InitValueNull,
    ParseNumerical_InitValueEmpty,
    ParseNumerical_InitValueNonNumerical,
    ParseNumerical_InitValueNumerical,
    ParseArray_InitValueNull,
    ParseArray_InitValueEmpty,
    ParseArray_InitValueElementNull,
    ParseArray_InitValueElementKindNull,
    ParseArray_InitValueElementKindUnsupported,
    ParseArray_NotHomogenous,
    ParseArray_Homogenous,
    ParseArray_TextValueNull,
    ParseArray_TextValueEmpty,
    ParseArray_TextValueNonEmpty,
    ParseArray_NumericalValueNull,
    ParseArray_NumericalValueEmpty,
    ParseArray_NumericalValueNonNumerical,
    ParseArray_NumericalValueNumerical
);
// clang-format on

using types = ::testing::Types<DataRequiredComSpecT , DataDeploymentT>;
INSTANTIATE_TYPED_TEST_SUITE_P(T, ConfigInitValueParser_UT, types);

/// @brief Generic main for tests, returns 0 if all tests run successfully
int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
