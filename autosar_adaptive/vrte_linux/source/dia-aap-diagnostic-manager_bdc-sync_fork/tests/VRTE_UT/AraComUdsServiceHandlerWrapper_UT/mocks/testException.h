#ifndef TESTS_VRTE_UT_TESTEXCEPTION_H_
#define TESTS_VRTE_UT_TESTEXCEPTION_H_

class TestException: public std::exception {
public:
    TestException(const std::string& message) : m_message(message) {}
    virtual ~TestException() {}
    virtual const char* what() {
        return m_message.c_str();
    }

    std::string m_message;
};

#endif // include protection
