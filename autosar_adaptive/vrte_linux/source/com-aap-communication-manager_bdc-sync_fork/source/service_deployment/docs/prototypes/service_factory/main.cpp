#include <iostream>
#include <cstdint>

#include "Service1Skeleton.hpp"
#include "Service2Skeleton.hpp"

// User (application developer) code 

int main() {
    service1::Service1Skeleton myService1Skeleton(1);
    service2::Service2Skeleton myService2Skeleton(1);
    Bar myBar {1,2};
    
    myService1Skeleton.myBarEvent->do_work(myBar); 
    myService2Skeleton.myBarEvent->do_work(myBar); 
    return 0;
}
