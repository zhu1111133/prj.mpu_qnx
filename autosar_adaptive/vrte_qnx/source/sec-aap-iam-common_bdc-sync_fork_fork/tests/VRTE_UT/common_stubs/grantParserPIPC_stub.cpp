// @copyright (c) 2023 ETAS GmbH . All rights reserved.
#include "grantParserPIPC.hpp"
#include "FlatCfgUtils.hpp"
#include <iostream>
#include "MockGrantParserPIPC.hpp"
MockGrantParserPIPC *MockGrantParserPIPC::MockGrantParserPIPCPtr = nullptr;

namespace ara
{
    namespace iam
    {
        namespace config
        {

            GrantParserPIPC::GrantParserPIPC(
                std::shared_ptr<grantstore::GrantStore<grant::GrantPIPC>> PIPC_store)
                : m_PIPCStore(PIPC_store) {}
            // Copy constructor
            GrantParserPIPC::GrantParserPIPC(const GrantParserPIPC &rhs) : IGrantParser(rhs), m_PIPCStore(rhs.m_PIPCStore)
            {
            }

            GrantParserPIPC::GrantParserPIPC() : IGrantParser(), m_PIPCStore(nullptr)
            {
            }

            GrantParserPIPC::GrantParserPIPC(GrantParserPIPC &&rhs) : IGrantParser(std::move(rhs)), m_PIPCStore(std::move(rhs.m_PIPCStore))
            {
            }
            GrantParserPIPC &GrantParserPIPC::operator=(GrantParserPIPC const &rhs)
            {
                if (this != &rhs)
                {
                    // IGrantRequest::operator=(rhs);
                    m_PIPCStore = rhs.m_PIPCStore;
                }
                return *this;
            }
            // Move assignment operator
            GrantParserPIPC &GrantParserPIPC::operator=(GrantParserPIPC &&rhs)
            {
                if (this != &rhs)
                {
                    m_PIPCStore = std::move(rhs.m_PIPCStore);
                }
                return *this;
            }
            bool GrantParserPIPC::parse(const IAMFlatBuffer::IAMEcuCfg *buffer)
            {

                std::cout << "Inside GrantParserPIPC::parse" << std::endl;
                return MockGrantParserPIPC::MockGrantParserPIPCPtr->parse(buffer);
            }
        } // namespace config
    }     // namespace iam
} // namespace ara
