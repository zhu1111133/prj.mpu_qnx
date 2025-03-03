// @copyright (c) 2023 ETAS GmbH . All rights reserved.

#include "grantParserSomeIP.hpp"
#include "FlatCfgUtils.hpp"
#include "MockGrantParserSomeIP.hpp"
MockGrantParserSomeIP *MockGrantParserSomeIP::MockGrantParserSomeIPPtr = nullptr;

namespace ara
{
    namespace iam
    {
        namespace config
        {

            GrantParserSomeIP::GrantParserSomeIP(
                std::shared_ptr<
                    ara::iam::grantstore::GrantStore<ara::iam::grant::GrantSomeIP>>
                    SomeIP_store)
                : m_SomeIPStore(SomeIP_store) {}
            // Copy constructor
            GrantParserSomeIP::GrantParserSomeIP(const GrantParserSomeIP &rhs) : IGrantParser(rhs), m_SomeIPStore(rhs.m_SomeIPStore)
            {
            }

            GrantParserSomeIP::GrantParserSomeIP(GrantParserSomeIP &&rhs) : IGrantParser(std::move(rhs)), m_SomeIPStore(std::move(rhs.m_SomeIPStore))
            {
            }
            GrantParserSomeIP::GrantParserSomeIP() : IGrantParser(), m_SomeIPStore(nullptr)
            {
            }
            GrantParserSomeIP &GrantParserSomeIP::operator=(GrantParserSomeIP const &rhs)
            {
                if (this != &rhs)
                {
                    // IGrantRequest::operator=(rhs);
                    m_SomeIPStore = rhs.m_SomeIPStore;
                }
                return *this;
            }
            // Move assignment operator
            GrantParserSomeIP &GrantParserSomeIP::operator=(GrantParserSomeIP &&rhs)
            {
                if (this != &rhs)
                {
                    m_SomeIPStore = std::move(rhs.m_SomeIPStore);
                }
                return *this;
            }

            bool GrantParserSomeIP::parse(const IAMFlatBuffer::IAMEcuCfg *buffer)
            {
                return MockGrantParserSomeIP::MockGrantParserSomeIPPtr->parse(buffer);
            }
        } // namespace config
    }     // namespace iam
} // namespace ara