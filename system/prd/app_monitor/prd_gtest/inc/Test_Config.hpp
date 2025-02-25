#ifndef _TEST_CONFIG_HPP_
#define _TEST_CONFIG_HPP_


namespace prd
{
namespace testing
{

enum class Config
{
    StartReturnsOK = 0,
    StartReturnsError,
};


}
} /* all namespaces */

extern prd::testing::Config MfeConfig;

#endif // _TEST_CONFIG_HPP_
