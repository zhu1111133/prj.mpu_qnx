#ifndef _SLM_NODE_H_
#define _SLM_NODE_H_

#include <string>
#include <vector>

#include "tools_common.h"
#include "node.h"
   
class SLMNode : public Node
{
public:
    enum class WaitType : char
    {
        PATHNAME,
        EXITS,
        DELAY,
    };
    struct Waitfor
    {
        WaitType type;
        std::string polltime; // PATHNAME/EXITS: "100:50000" DELAY: 60000
        std::string timeout;
        std::string value;
    };

    typedef std::vector<Waitfor> Waitfors;

    SLMNode(LaunchMode mode)
        : Node(mode) {}

    std::vector<std::string> dependencies;         
    Waitfors waitfors;
    std::string repair;

    void reset()
    {
        Node::reset();
        dependencies.clear();
        waitfors.clear();
        repair.clear();
    }

    const Waitfors& get_waitfors() const { return waitfors; }

};

typedef std::vector<SLMNode> SLMNodes;

class ISNodeGetter
{
public:
    virtual const SLMNodes& get_nodes() const = 0;
};

static constexpr const unsigned char REPAIR[] = "repair";
static constexpr const unsigned char REPAIR_REPLACE[] = "replace";

static constexpr const unsigned char WAITFOR[] = "waitfor";
static constexpr const unsigned char WAITFOR_WAIT[] = "wait";
static constexpr const unsigned char WAITFOR_WAIT_PATHNAME[] = "pathname";
static constexpr const unsigned char WAITFOR_WAIT_POLLTIME[] = "polltime";
static constexpr const unsigned char WAITFOR_WAIT_EXITS[] = "exits";
static constexpr const unsigned char WAITFOR_WAIT_DELAY[] = "delay";

static constexpr const char DEFAULT_POLLTIME[] = "100";
static constexpr const char DEFAULT_TIMEOUT[] = "50000";

static constexpr const unsigned char NONE[] = "none";
static constexpr const unsigned char NO_OP[] = "no_op";

#endif
