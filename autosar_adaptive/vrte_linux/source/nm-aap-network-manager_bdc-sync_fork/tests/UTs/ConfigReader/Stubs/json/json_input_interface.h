#ifndef JSON_INPUT_INTERFACE_H_23849784978432
#define JSON_INPUT_INTERFACE_H_23849784978432

#include <cstdint>
namespace std
{
    class istreamNM
{
public:
    explicit
    istreamNM(const char* __s) : m_openState(1)
    {
        if(__s != nullptr)
        {
          if(__s[0] == 'n')
          {
            // not open
            m_openState = 0;
          }
          else if(__s[0] == 'i')
          {
            // invalid format
            m_openState = 2;
          }
          else if(__s[0] == 'p')
          {
            // parse error
            m_openState = 3;
          }
        }
    }
    ~istreamNM(){ }
    int32_t getOpenState(){ return m_openState; }
    bool is_open() { return (m_openState != 0); }
private:
    int32_t m_openState;
};
class ifstreamNM : public std::istreamNM
{
public:
    explicit
    ifstreamNM(const char* __s) : istreamNM(__s){}

    ~ifstreamNM(){ }
};
}

namespace bosch
{
namespace vrte
{
namespace json
{

class JsonInputInterface
{
public:
    JsonInputInterface(){}
    virtual ~JsonInputInterface() = default;
    int32_t dummy;
};

} // namespace json
} // namespace vrte
} // namespace bosch

#endif