//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
/// @copyright (c) [2023] by Robert Bosch GmbH and ETAS GmbH
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <cstddef>

#include <ara/core/string.h>
#include <ara/core/pmr/safe_memory_resource.h>

using PmrString =
    ara::core::internal::basic_string<char, std::char_traits<char>, ara::core::pmr::polymorphic_allocator<char>>;
    
int main() {
  // Working with large string objects, e.g. long paths,
  // a buffer on the stack is sufficient
  // creating the buffer
  // required capacity in bytes
  constexpr std::size_t cap = 1024;
  // sufficient for the path lengths expected. Ensure that the buffer is properly aligned.
  alignas(alignof(std::max_align_t)) std::uint8_t str_buff[cap];
  // passing the buffer to the safe memory resource
  ara::core::pmr::safe_memory_resource smr(str_buff, cap);
  ara::core::pmr::polymorphic_allocator<char> allocator(&smr);
  // creating the string object
  PmrString path_to_x("/usr/share/", allocator);
  path_to_x.append("some surprising long name for path to X anyway, this is not a problem anymore :)!");
}