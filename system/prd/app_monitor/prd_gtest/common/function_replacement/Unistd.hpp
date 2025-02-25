#ifndef COMMON_FUNCTION_REPLACEMENT_UNISTD_HPP_
#define COMMON_FUNCTION_REPLACEMENT_UNISTD_HPP_

namespace prd
{
namespace testing
{

void FailGetGroupsIn(int callCount);
void FailGetGroupListIn(int callCount);
void FailSetGroupsIn(int callCount);

} // namespace testing
} // namespace prd
#endif
