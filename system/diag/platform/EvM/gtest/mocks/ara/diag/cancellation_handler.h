#ifndef CANCELLATION_HANDLER_H_INCLUDED
#define CANCELLATION_HANDLER_H_INCLUDED

namespace ara
{
namespace diag
{

class CancellationHandler
{
public:
    CancellationHandler() = default;

    ~CancellationHandler() = default;

    bool IsCanceled()
    {
        return true;
    }
};
}  // namespace diag
}  // namespace ara

#endif  // CANCELLATION_HANDLER_H_INCLUDED
