
#ifndef MOCK_DELEGATEE_H
#define MOCK_DELEGATEE_H
/*
 * This is a helper class to mock free-standing functions (as e.g. plain
 * C functions) or static function (i.e. class member functions) using Gmock.
 * The general idea is to create a usual Gmock mock class providing the
 * according mock functions as normal member function and to implement
 * free-standing functions that call those mock functions from an
 * instance of the mock class (as propsed by Zhanyong:
 * https://groups.google.com/forum/?fromgroups=#!topic/googlemock/CVdeuQ0e6OI ).
 *
 * We will call this mock class the `delegatee' of those free-standing functions.
 *
 * The MockDelegatee class implements some mechanism to make valid
 * instances of its child classes accessible through static member functions.
 * (It is similar to the singleton desing pattern in some ways, quite different
 * though. For example, MockDelegatee objects may (and shall) be
 * deleted. Also we have to take some tweaks to make good portions of the
 * instance creation supervision mechanisms inheritable.)
 *
 * It implements some mechanisms to detect and warn about common cases of
 * misuse of the derived classes.
 *
 * A basic usage example is given below. Find some more example code in
 * MockDelegatee.utest.cpp.
 *
 * Example:
 * =======
 *
 * For a `class FooMock' mocking the free-standing function
 * `int foo(int i, bool b)' you should code:
 *
 * ** FooMock.h **
 *
 * class FooMock : public MockDelegatee<FooMock> {
 *   public:
 *    static inline const char *GetMockName() { return "FooMock"; }
 *    static FooMock &GetDelegatee() {
 *       return MockDelegatee<FooMock>::GetDelegatee();
 *    }
 *    MOCK_METHOD2(foo, int(int i, bool b));
 * };
 *
 * ** FooMock.cpp **
 *
 * int foo(int i, bool b) {
 *    return FooMock::GetDelegatee().foo(i, b);
 * }
 *
 * **
 *
 * You could then write a test like
 * **
 * TEST(FooTest, foo_bar_baz) {
 *    FooMock fooMock;
 *    EXPECT_CALL(fooMock, foo(_, _));
 *    [...]
 * }
 * **
 *
 * If you write a test using test fixtures you could also add a member
 * variable of type FooMock to your fixture and use that member without
 * further need for initialisation/deinitialisation like
 * **
 * class TestFixture : public ::testing:Test {
 * protected:
 *    virtual void SetUp() { [...] }
 *    virtual void TearDown() { [...] }
 *    FooMock fooMock;
 * };
 * TEST_F(TestFixture, foo_bar_baz) {
 *    EXPECT_CALL(fooMock, foo(_, _));
 *    [...]
 * }
 */
// TODO: investigate whether to rework by taking advantage of Google Test EventListners (?) => http://code.google.com/p/googletest/wiki/V1_6_AdvancedGuide#Extending_Google_Test_by_Handling_Test_Events
/* ************** */
/*  declarations  */
/* ************** */
#include <exception>
#include <string> 
class MockDelegateeNoTestException : public std::exception
{
   virtual const char* what() const throw() {
      return "Accessed mock object outside of test scope.";
   }
};
template<class Concrete> class MockDelegatee
{
  public:
   MockDelegatee();
   virtual ~MockDelegatee();
   static bool DestroyInstance();
  protected:
   static Concrete &GetDelegatee();
  private:
   static std::string GetCurrentTestName();
   static Concrete *Instance;
   std::string TestName;
   bool implicitlyCreated;
};
/* ************* */
/*  definitions  */
/* ************* */
#include "gmock/gmock.h"
template<class Concrete>
MockDelegatee<Concrete>::MockDelegatee()
: TestName(GetCurrentTestName()), implicitlyCreated(false)
{
   if (Instance != NULL) {
      if (Instance->implicitlyCreated) {
         delete Instance;
      } else {
         std::cout << "MOCK_DELEGATEE WARNING:" << std::endl
                   << TestName << ": tried to instantiate " << Concrete::GetMockName() << " multiple times." << std::endl;
      }
   }
   Instance = static_cast<Concrete*>(this);
}
template<class Concrete>
MockDelegatee<Concrete>::~MockDelegatee()
{
   Instance = NULL;
}
template<class Concrete>
bool MockDelegatee<Concrete>::DestroyInstance()
{
   if (Instance != NULL)
   {
      delete Instance;
      return true;
   }
   else
   {
      return false;
   }
}
template<class Concrete>
Concrete &MockDelegatee<Concrete>::GetDelegatee()
{
   std::string CurrentTestName = GetCurrentTestName();
   if (Instance == NULL)
   {
      // current test has not (yet) created a mock object
      std::cout << "MOCK_DELEGATEE WARNING:" << std::endl
                << CurrentTestName << ": " << "Unexpected usage of " << Concrete::GetMockName() << "." << std::endl;
      new Concrete(); // will assign itself to Instance
      Instance->implicitlyCreated = true;
      ::testing::Mock::AllowLeak(Instance);
   }
   else if (Instance->TestName.compare(CurrentTestName) != 0)
   {
      if (Instance->implicitlyCreated)
      {
         // Accessing mock object created implicitly by previous test.
         // This mock object should not have any expectations set by user
         // (as it is not visible to the user as long as he does not misuse
         // the GetDelegatee method).
         std::cout << "MOCK_DELEGATEE WARNING:" << std::endl
                   << CurrentTestName << ": " << "Unexpected usage of " << Concrete::GetMockName() << "." << std::endl;
      }
      else
      {
         // Got a instance of mock object from a previous test
         // which has been created explicitly by the user.
         // The user might have set expectations on this object within the
         // previous test, so this instance should not be used;
         // the user might also have set expectations on this object
         // within the current test, so a newly created instance of the
         // mock class must not be used (as it would not have these
         // expectations anymore).
         // => making the test fail is the only sensable conclusion.
         ::testing::Mock::VerifyAndClear(Instance);
         ADD_FAILURE() << "MOCK_DELEGATEE:" << std::endl
                       << "Found " << Concrete::GetMockName() << " instance leftover from test '" << Instance->TestName << "'. "
                       << "Cannot check expectations => force test failure.";
      }
   }
   return *Instance;
}
/**
 * @return Test name of current test if called from test context,
 *         empty string otherwise.
 */
template<class Concrete>
std::string MockDelegatee<Concrete>::GetCurrentTestName()
{
   std::string TestName = "";
   const ::testing::TestInfo* const TestInfo =
      ::testing::UnitTest::GetInstance()->current_test_info();
   if (TestInfo == NULL)
   {
      std::string ErrorMessage("MOCK_DELEGATEE:\nMock class ");
      ErrorMessage.append(Concrete::GetMockName()).append(" used outside of test scope.\n");
      ADD_FAILURE() << ErrorMessage;
      std::cout << ErrorMessage;
      throw new MockDelegateeNoTestException();
   }
   else
   {
      TestName = std::string() + TestInfo->test_case_name() + "." + TestInfo->name();
   }
   return TestName;
}
template<class Concrete>
Concrete *MockDelegatee<Concrete>::Instance = NULL;
#endif // MOCK_DELEGATEE_H