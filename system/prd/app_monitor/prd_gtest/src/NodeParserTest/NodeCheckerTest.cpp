#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include "prd_gtest_context.hpp"

#define private public
#define protected public
#include "NodeChecker.hpp"
#include "NodeDepAdjuster.hpp"
#include "ParserFactory.hpp"
#undef protected
#undef private
#include "mocks/stub.h"
namespace prd
{
namespace testing
{
class NodeCheckerTest : public ::testing::Test
{
public:
    NodeCheckerTest()
    : node_check_{}
    , node_adjuster_{}
    {
    }
    ~NodeCheckerTest() noexcept override
    {
    }
    static void SetUpTestCase()
    {
    }

    static void TearDownTestCase()
    {
    }

    virtual void SetUp() override
    {
    }

    virtual void TearDown() override
    {
    }

protected:
    node_adjuster::NodeChecker node_check_;
    node_adjuster::NodeDepAdjuster node_adjuster_;
};

TEST_F(NodeCheckerTest, SanityCheckCircleDependenciesDetect)
{
    PrdNodes nodes;
    PrdNode node;
    node.component = "app1";
    node.index = 0;
    node.dependencies.push_back({"app2", Dependency::Type::RUNNING});
    nodes.push_back(node);

    node.component = "app2";
    node.index = 1;
    node.dependencies.push_back({"app1", Dependency::Type::RUNNING});
    nodes.push_back(node);

    EXPECT_FALSE(node_check_.SanityCheck(nodes));
}

TEST_F(NodeCheckerTest, translate_dependent_component_name_2_indexDependOnNotInitNode)
{
    PrdNodes nodes;
    PrdNode node;
    node.component = "app1";
    node.index = 0;
    node.dependencies.push_back({"app2", Dependency::Type::NOT_INIT});
    nodes.push_back(node);

    node.component = "app2";
    node.index = 1;
    nodes.push_back(node);

    node_adjuster_.translate_dependent_component_name_2_index(nodes);
}

TEST_F(NodeCheckerTest, remove_illegal_dependency_relationship)
{
    PrdNodes nodes;
    PrdNode node;
    node.component = "app1";
    node.index = 0;
    Dependency dependency{"app2", Dependency::Type::TERMINATED};
    dependency.index_ = 1;
    node.dependencies.push_back(dependency);

    node.dependencies.push_back({"non_existed_app3", Dependency::Type::TERMINATED});
    nodes.push_back(node);

    node.component = "app2";
    node.index = 1;
    node.oneshot = false;
    nodes.push_back(node);

    node_adjuster_.remove_illegal_dependency_relationship(nodes);
}

TEST_F(NodeCheckerTest, remove_duplicate_dependency)
{
    PrdNodes nodes;
    PrdNode node;
    node.component = "app1";
    node.index = 0;

    Dependency dependency{"app2", Dependency::Type::TERMINATED};
    dependency.index_ = 1;
    node.dependencies.push_back(dependency);
    node.dependencies.push_back(dependency);
    nodes.push_back(node);

    node.component = "app2";
    node.index = 1;
    nodes.push_back(node);
    node_adjuster_.remove_duplicate_dependency(nodes);
}

TEST_F(NodeCheckerTest, remove_duplicate_dependencyWithDifferentType)
{
    PrdNodes nodes;
    PrdNode node;
    node.component = "app1";
    node.index = 0;

    Dependency dependency{"app2", Dependency::Type::TERMINATED};
    dependency.index_ = 1;
    node.dependencies.push_back(dependency);
    dependency.type_ = Dependency::Type::RUNNING;
    node.dependencies.push_back(dependency);
    nodes.push_back(node);

    node.component = "app2";
    node.index = 1;
    nodes.push_back(node);
    node_adjuster_.remove_duplicate_dependency(nodes);
}

int my_stat_stub(const char * file_name, struct stat *buf)
{
    printf(":%s:%d\n", __func__, __LINE__);
    buf->st_mode = 0;
    return 0;
}

TEST_F(NodeCheckerTest, FlatBuffersParser_create)
{
    auto t = NodeParserFactory::Create();
    t->init("/tmp/gtest_FlatBuffersParser_create.txt");

    Stub stub2;
    stub2.set(stat, my_stat_stub);
    t->init("/tmp/gtest_FlatBuffersParser_create.txt");
    stub2.reset(stat);
}

TEST_F(NodeCheckerTest, dependency_traversal)
{
    PrdNodes nodes;
    PrdNode node;
    node.component = "app1";
    node.index = 0;

    {
        Dependency dependency{"app2", Dependency::Type::TERMINATED};
        dependency.index_ = 1;
        node.dependencies.push_back(dependency);
        Dependency dependency1{"app2", Dependency::Type::TERMINATED};
        dependency1.index_ = 1;
        node.dependencies.push_back(dependency1);
        Dependency dependency2{"app2", Dependency::Type::TERMINATED};
        dependency2.index_ = 1;
        node.dependencies.push_back(dependency2);
        nodes.push_back(node);
    }

    {
        PrdNode node;
        node.component = "app2";
        node.index = 1;
        Dependency dependency{"app2", Dependency::Type::TERMINATED};
        dependency.index_ = 1;
        node.dependencies.push_back(dependency);
        Dependency dependency1{"app2", Dependency::Type::TERMINATED};
        dependency1.index_ = 1;
        node.dependencies.push_back(dependency1);
        Dependency dependency2{"app2", Dependency::Type::TERMINATED};
        dependency2.index_ = 1;
        node.dependencies.push_back(dependency2);
        nodes.push_back(node);
    }

    {
        PrdNode node;
        node.component = "app3";
        node.index = 2;
        Dependency dependency{"app2", Dependency::Type::TERMINATED};
        dependency.index_ = 1;
        node.dependencies.push_back(dependency);
        Dependency dependency1{"app2", Dependency::Type::TERMINATED};
        dependency1.index_ = 1;
        node.dependencies.push_back(dependency1);
        Dependency dependency2{"app2", Dependency::Type::TERMINATED};
        dependency2.index_ = 1;
        node.dependencies.push_back(dependency2);
        nodes.push_back(node);
    }

    std::vector<const PrdNode*> visits{&node};
    std::unique_ptr<bool[]> visited{new bool[nodes.size()]};
    for (size_t i = 0; i < nodes.size(); ++i)
    {
        visited[i] =  true;
    }

    node_check_.dependency_traversal(nodes, visits, visited, 1);
}

TEST_F(NodeCheckerTest, dependency_traversal_1)
{
    PrdNodes nodes;
    PrdNode node;
    node.component = "app1";
    node.index = 0;
    Dependency dependency{"app2", Dependency::Type::TERMINATED};
    dependency.index_ = 1;
    node.dependencies.push_back(dependency);
    Dependency dependency1{"app2", Dependency::Type::TERMINATED};
    dependency1.index_ = 1;
    node.dependencies.push_back(dependency1);
    Dependency dependency2{"app2", Dependency::Type::TERMINATED};
    dependency2.index_ = 1;
    node.dependencies.push_back(dependency2);
    nodes.push_back(node);

    PrdNode node1;
    node1.component = "app2";
    node1.index = 0;
    Dependency dependenc3{"app2", Dependency::Type::TERMINATED};
    dependenc3.index_ = 1;
    node.dependencies.push_back(dependenc3);
    Dependency dependency4{"app2", Dependency::Type::TERMINATED};
    dependency4.index_ = 1;
    node.dependencies.push_back(dependency4);
    Dependency dependency5{"app2", Dependency::Type::TERMINATED};
    dependency5.index_ = 1;
    node.dependencies.push_back(dependency5);
    nodes.push_back(node1);

    std::vector<const PrdNode*> visits{&node};
    std::unique_ptr<bool[]> visited{new bool[nodes.size()]};
    for (size_t i = 0; i < nodes.size(); ++i)
    {
        visited[i] =  true;
    }

    node_check_.dependency_traversal(nodes, visits, visited, 2);
}

TEST_F(NodeCheckerTest, prd_node)
{
    Dependency dependency{"app2", Dependency::Type::TERMINATED};
    dependency.reset();

    Environment e;
    e.reset();

    PrdNode node;
    node.reset();
}

}
}
