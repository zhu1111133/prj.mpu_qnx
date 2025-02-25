#ifndef LCM_TESTER_LIBRARIES_INCLUDE_COMMAND_PARSER_HPP
#define LCM_TESTER_LIBRARIES_INCLUDE_COMMAND_PARSER_HPP

#include <csignal>
#include <cstdlib>
#include <cstdint>
#include <functional>

#include "global_config.hpp"
#include "utilitymacros.hpp"
#include "LcmCore.hpp"
#include "CommandSet.hpp"

#include "ecu_state/EcuState_Enum.hpp"

namespace stm
{
namespace tester
{

template<typename Receiver>
class CommandParser
{
  public:
    CommandParser(Receiver *receiver)
    : _receiver{receiver}
    {

    }
    ~CommandParser()
    {
    }
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CommandParser);

    template<typename T1, typename T2, typename... Args>
    void Execute(const std::tuple<T1, T2, Args...> &full_cmd)
    {
        const std::string &command_name = std::get<0>(full_cmd);
        const std::string &command_type = std::get<1>(full_cmd);

        constexpr std::size_t ArgSize = sizeof...(Args);
        auto args = ExtractArgs(full_cmd, std::make_index_sequence<ArgSize>{});        
       
        _receiver->Execute(command_name, command_type, args);
    }

private:
    template <std::size_t... Indices, typename Tuple>
    ParamType ExtractArgs(const Tuple &tuple, std::index_sequence<Indices...>)
    {
        return std::make_tuple(std::get<Indices + 2>(tuple)...);
    }
private:
    Receiver *_receiver;
};

template<typename Receiver>
std::unique_ptr<CommandParser<Receiver>> CreateCommandParser(Receiver *receiver)
{
    return std::make_unique<CommandParser<Receiver>>(receiver);
}


}  // namespace tester
}  // namespace stm

#endif // LCM_TESTER_LIBRARIES_INCLUDE_COMMAND_PARSER_HPP
