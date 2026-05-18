#ifndef SM_MANAGER_STUB_HPP_
#define SM_MANAGER_STUB_HPP_

#include <string>

class SMManager {
public:
    static SMManager& Instance()
    {
        static SMManager instance;
        return instance;
    }

    bool IsReady() const
    {
        return true;
    }

    void Initialize() {}

    bool GetCurrentState(std::string& state, bool& inTransition)
    {
        state = "S_On";
        inTransition = false;
        return true;
    }

    std::string TriggerOnToOta()
    {
        return "S_Ota";
    }
};

#endif // SM_MANAGER_STUB_HPP_
