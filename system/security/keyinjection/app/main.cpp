#include "security_app_rpmb_keyinjection.hpp"

int main()
{
    uint8_t payload[5] = {0,1,2,3,4};
    uint8_t x=0;
    security_app::KeyInjectHandle KeyInjectHandle_o; 
    x = KeyInjectHandle_o.InitKeyInjection(&payload[0]);
    x = KeyInjectHandle_o.InjectKeyIntoRPMB(&payload[0], 5);
}
