// @copyright (c) 2023 ETAS GmbH . All rights reserved.
#include <gmock/gmock.h>

namespace IAMFlatBuffer
{
    class IAMEcuCfg;
    class EProcess;
    class ECustomNodeForGrantedUserDefinedCom;
    class EIamModuleInstantiation;
} // namespace IAMFlatBuffer
 namespace flatbuffers
    {
        class String
        {
        public:
            String(const char *str)
                : m_string(str)
            {
            }

            String(std::string &str)
                : m_string(str)
            {
            }

            const std::string &str() const
            {
                return m_string;
            }

            const char *c_str() const
            {
                return m_string.c_str();
            }

        private:
            std::string m_string;
        };
        template <typename T>
        class Vector
        {
        public:
            Vector<T>()
                : m_vector()
            {
            }

            Vector<T>(std::vector<T> vector)
                : m_vector(vector)
            {
            }

            T Get(std::size_t f_index) const
            {
                return m_vector[f_index];
            }

            void push_back(T *f_param)
            {
                m_vector.push_back(f_param);
            }

            std::size_t size() const
            {
                return m_vector.size();
            }

            bool empty()
            {
                return m_vector.empty();
            }

            typename std::vector<T *>::const_iterator begin() const
            {
                return m_vector.begin();
            }

            typename std::vector<T *>::const_iterator end() const
            {
                return m_vector.end();
            }

            void clear()
            {
                return m_vector.clear();
            }

        private:
            std::vector<T *> m_vector;
        };
        
        template <typename T>
        class Offset;
    } // namespace flatBuffer
class IAMFlatBufferMock
{
public:
    static IAMFlatBufferMock *IAMFlatBufferMockPtr;
    IAMFlatBufferMock()
    {
        IAMFlatBufferMockPtr = this;
    }
    ~IAMFlatBufferMock()
    {
        IAMFlatBufferMockPtr = nullptr;
    }
    MOCK_CONST_METHOD1(GetIAMEcuCfg, const IAMFlatBuffer::IAMEcuCfg *(const void *buf));
    MOCK_METHOD0(IAMModuleInstantiation, const flatbuffers::Vector<IAMFlatBuffer::EIamModuleInstantiation> *());
    MOCK_CONST_METHOD0(process, const flatbuffers::Vector<IAMFlatBuffer::EProcess> *());
    MOCK_CONST_METHOD0(comUserDefinedGrantCont, const flatbuffers::Vector<IAMFlatBuffer::ECustomNodeForGrantedUserDefinedCom> *());
    MOCK_CONST_METHOD0(uid, int());
    MOCK_CONST_METHOD0(serviceID, int());
    MOCK_CONST_METHOD0(instanceID, int());
    MOCK_CONST_METHOD0(comOperationID, int());
    MOCK_CONST_METHOD0(comOperationType, const flatbuffers::String *());
    MOCK_CONST_METHOD0(localComAccessControlEnabled, const bool());
    MOCK_CONST_METHOD0(remoteAccessControlEnabled, const bool());
};