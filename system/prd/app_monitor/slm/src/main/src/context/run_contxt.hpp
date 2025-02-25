#ifndef SRC_MAIN_SRC_CONTEXT_RUN_CONTEXT_HPP
#define SRC_MAIN_SRC_CONTEXT_RUN_CONTEXT_HPP

namespace prd
{
class Context
{
public:
    Context() = default;

    ~Context()
    {
        const auto ignored = DestroyContext();
        static_cast<void>(ignored);        
    }

    Context(const Context&) = delete;
    Context& operator=(const Context&) = delete;
    Context(Context&&) = delete;
    Context& operator=(Context&&) = delete;
    bool CreateContext();
    bool DestroyContext();    

};
}  // namespace prd

#endif  // SRC_MAIN_SRC_CONTEXT_RUN_CONTEXT_HPP

