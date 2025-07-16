// @copyright (c) 2023 ETAS GmbH . All rights reserved.

#ifndef GRANT_HPP
#define GRANT_HPP

#include <iostream>
#include <utility>

namespace ara {
namespace iam {
namespace grant {

/// @class Grant
/// @brief Handle subject and object of request

template <typename T1, typename T2>
/* Pair of grant Subject and Object */
class Grant {
private:
  std::pair<T1, T2> subjectObjectPair{};

public:
  Grant(T1 subject, T2 object)
      : subjectObjectPair(
            std::make_pair(std::move(subject), std::move(object))){};

  /// @brief Check if subject and object matches in subject object pair
  /// @param[in] grant
  /// @retval  true if subject and object matches
  /// @retval  false if subject and object matches

  bool operator==(const Grant &gr) {
    if ((gr.getSubject() == std::get<0>(subjectObjectPair)) &&
        (gr.getObject() == std::get<1>(subjectObjectPair))) {
      return true;
    }
    return false;
  };

  /// @brief Returns subject from subject object pair
  /// @retval  Returns subject

  T1 getSubject(void) const { return (std::get<0>(subjectObjectPair)); };

  /// @brief Returns object  from subject object pair
  /// @retval  Returns object

  T2 getObject(void) const { return (std::get<1>(subjectObjectPair)); };

  virtual ~Grant() = default;

  //   Copy Constructor: Necessary to comply with coding rule A12-8-6
  Grant(const Grant<T1, T2> &) = default;

  //  Copy Assignment operator : Necessary to comply with coding rule A12-8-6
  Grant<T1, T2> &operator=(Grant<T1, T2> const &) = default;

  // Move Constructor: Necessary to comply with coding rule A12-8-6
  Grant(Grant<T1, T2> &&) = default;

  // Move Assignment operator: Necessary to comply with coding rule A12-8-6
  Grant<T1, T2> &operator=(Grant<T1, T2> &&) = default;
};

/// @brief method overide for cout of subject and object
/// @param[in] grant
/// @retval  ostream
template <typename T1, typename T2>
std::ostream &operator<<(std::ostream &os, const Grant<T1, T2> &grant) {
  os << "Subject-> " << grant.getSubject() << " Object-> " << grant.getObject()
     << std::endl;
  return os;
}
} // namespace grant
} // namespace iam
} // namespace ara

#endif
