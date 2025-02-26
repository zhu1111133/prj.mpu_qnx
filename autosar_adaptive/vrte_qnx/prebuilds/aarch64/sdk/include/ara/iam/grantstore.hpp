// @copyright (c) 2023 ETAS GmbH . All rights reserved.

#ifndef GRANTSTORE_HPP
#define GRANTSTORE_HPP

#include "grant.hpp"
#include <map>
#include <mutex>
#include <utility>
#include <vector>

namespace ara {
namespace iam {
namespace grantstore {

/// @class GrantStore
/// @brief Stores a multimap of grant subject and object that are parsed from
/// the grant deployment flagcfg

/* GrantStore : Stores a multimap of grant subject and object that are
 * parsed from the grant deployment flagcfg */
template <typename GrantType> class GrantStore {
public:
  using SubjectType = typename GrantType::SubjectType;

  /// @brief Injects a grant into the lookup buffer.
  ///
  /// @param[in] grantObj The GrantType object to inject.
  void InjectGrant(GrantType &grantObj) {
    std::lock_guard<std::mutex> lock{m_mutex};
    auto grant {grantObj.getGrant()};
    std::cout << "Injecting a Grant to the lookup buffer " << grant
              << std::endl;
    auto subject {grant.getSubject()};
    lookUp[subject].push_back(grantObj);
    (void)lock;//Added to solve coverity issue-variable "lock" was declared but never referenced
  }

  /// @brief Clears the store by removing all grants.
  void ClearStore() {
    std::lock_guard<std::mutex> lock{m_mutex};
    lookUp.clear();
    (void)lock;//Added to solve coverity issue-variable "lock" was declared but never referenced
  }

  /// @brief Checks if a lookup map is empty
  /// @returns true if the lookup map is empty, otherwise false.
  bool IsEmpty() {
    std::lock_guard<std::mutex> lock(m_mutex);
    (void)lock;//Added to solve coverity issue-variable "lock" was declared but never referenced
    return lookUp.empty();
  }

  /// @brief Checks if a grant exists in the store.
  ///
  /// @param[in] grantObj The GrantType object to check.
  ///
  /// @returns true if the grant exists, otherwise false.
  bool IsGrantExists(GrantType &grantObj) const {
    std::cout << "<---------------------------------- New Request "
                 "------------------------------------>"
              << std::endl;

    auto grant {grantObj.getGrant()};
    std::cout << "Requested Grant: " << grant << std::endl;

    auto subject {grant.getSubject()};
    auto object {grant.getObject()};

    std::lock_guard<std::mutex> lock{m_mutex};
    auto it {lookUp.find(subject)};
    if (it != lookUp.end()) {
      for (auto &grantElement : it->second) {
        auto reqInstanceid {object.getInstanceId()};
        auto reqServiceId {object.getServiceId()};
        auto reqOperationID {object.getOperationId()};

        // Handle FindService with instance ID as ANY =0xFF
        if (reqInstanceid == static_cast<uint64_t>(0xFF)) {
          const auto lookupObject {grantElement.getGrant().getObject()};
          auto lookUpServiceID {lookupObject.getServiceId()};
          auto lookUpOperationID {lookupObject.getOperationId()};

          if ((reqServiceId == lookUpServiceID) &&
              (reqOperationID == lookUpOperationID)) {
            return true;
          }
        } else {

          if (grantObj == grantElement) {
            std::cout << "!!!!!!------ Grant Match ------!!!!!" << std::endl;
            return (true);
          }
        }
      }
    } else {
      // The subject was not found in lookUp.
      std::cout << "Subject not found in lookUp." << std::endl;
    }
    (void)lock;//Added to solve coverity issue-variable "lock" was declared but never referenced
    return (false);
  }

private:
  /// The map to store grants, with the key being the SubjectType and the
  /// value being a vector of GrantType.
  std::map<SubjectType, std::vector<GrantType>> lookUp{};

  /// The mutex to ensure thread-safety when accessing the store.
  mutable std::mutex m_mutex{};
};

} // namespace grantstore
} // namespace iam
} // namespace ara

#endif
