
#include <iomanip>
#include <iostream>

#include "IamFactory.hpp"
#include "IamLogger.hpp"

using namespace std;
using namespace ara::iam::grantrequest;
using namespace ara::iam;

int main() {
  /* The functionlaity below mimics a IAM PEP (Policy Enforcement Point)*/

  ara::iam::Iam &IamObj = GetIamInstance();
  IamObj.Init();
  LOG_DEBUG << "HI from Logger";

  auto grant_1 = IamObj.GenerateGrantRequestPIPC();

  /* Display true/false instead of 1/0 for bool types*/
  cout << boolalpha;

  /* Check if the grants are available*/
  cout << "Expected True: " << endl
       << grant_1->IsGrantedOfferService(122, 101, 201) << endl;
  // cout << "Expected True: " << endl
  //      << grant_1->IsGrantExists(123, 101, 201, 1,
  //      ara::iam::grant::Operations::Event) << endl;

  return 0;
}
