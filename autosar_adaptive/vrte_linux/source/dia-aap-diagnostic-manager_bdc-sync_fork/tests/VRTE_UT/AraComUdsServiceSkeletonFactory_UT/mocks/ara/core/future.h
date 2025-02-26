
#ifndef APD_ARA_CORE_FUTURE_HPP_
#define APD_ARA_CORE_FUTURE_HPP_

#include <future>

namespace ara
{
namespace core
{

template<class T> using Future = std::future<T>;

}  // namespace core
}  // namespace ara

#endif  // APD_ARA_CORE_FUTURE_HPP_
