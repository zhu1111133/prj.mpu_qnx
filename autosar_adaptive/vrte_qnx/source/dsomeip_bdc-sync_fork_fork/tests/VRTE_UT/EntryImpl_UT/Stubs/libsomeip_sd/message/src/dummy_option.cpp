#include "dummy_option.h"

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Constructor
 */
dummy_option::dummy_option()
{
    set_type(option_type::UNKNOWN);
}

/**
 * \brief Destructor
 */
dummy_option::~dummy_option()
{
}

void dummy_option::convert_to_bytes(ara::core::Vector<uint8_t>& p_vector)
{

}
} // namespace someip
} // namespace com
} // namespace ara