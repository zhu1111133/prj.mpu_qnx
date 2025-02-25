#ifndef INC_APP_SLAY_HELPER_HPP_
#define INC_APP_SLAY_HELPER_HPP_

namespace prd
{
class AppSlayHelper final
{
public:
    AppSlayHelper() = default;
    ~AppSlayHelper() = default;
    AppSlayHelper(const AppSlayHelper&) = delete;
    AppSlayHelper(const AppSlayHelper&&) = delete;
    const AppSlayHelper& operator=(const AppSlayHelper&) = delete;
    const AppSlayHelper& operator=(const AppSlayHelper&&) = delete;
    void SlayAll();
private:
};

} // namespace prd
#endif /* INC_APP_SLAY_HELPER_HPP_ */