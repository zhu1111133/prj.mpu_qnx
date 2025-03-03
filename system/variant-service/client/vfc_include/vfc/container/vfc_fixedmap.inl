/// @copyright Copyright (C) 2018-2021 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file
/// @brief Contains the TFixedMapBase, TFixedMapImpl and Iterator structures.

#ifndef RB_VFC_FIXEDMAP_INL_INCLUDED
#define RB_VFC_FIXEDMAP_INL_INCLUDED

#include <new>                                 // operator new()
#include "vfc/core/vfc_assert.hpp"             // For VFC_REQUIRE()
#include "vfc/core/vfc_algorithm.hpp"          // For vfc::min and vfc::max
#include "vfc/container/vfc_carray.hpp"        // For TCarray
#include "vfc/memory/vfc_objectstorage.hpp"    // For TObjectStorage
#include "vfc/core/vfc_functionattributes.hpp" // For SoftwareQualificationLevel
#include "vfc/core/vfc_tuple.hpp"              // For TPair
#include "vfc/container/vfc_fixedvector.hpp"   // For Fixed Vector

namespace vfc
{
namespace intern
{
    enum class balance : vfc::int32_t
    {
        veryLeftHeavy  = -2,
        leftHeavy      = -1,
        balanced       =  0,
        rightHeavy     = +1,
        veryRightHeavy = +2
    };

    // Storage size mustn't matter since only used as function argument.
    // enum represents left or right subtree.
    enum class LeftRight : vfc::uint8_t
    {
        left,
        right
    };

    /// TFixedMapBase class provides base level functions after the key lookup in TFixedMapImpl class.
    /// It represents a (abstract) tree structure that includes operations like linking nodes, balancing map,
    /// rotation of nodes.
    /// The overall logic and implementation is rather complex due to non-trivial tree manipulations
    /// that are needed to ensure the balance.
    /// @tparam CapacityValue    Capacity of the map
    template< vfc::int32_t CapacityValue >
    struct TFixedMapBase
    {
        using index_type = vfc::int32_t;
        using balance_type = vfc::int8_t;
        using size_type = vfc::uint32_t;
        using MaxSize = TIntegralConstant<vfc::int32_t, CapacityValue>;
        using InvalidIndex = TIntegralConstant<vfc::int32_t, -1>;
        using assertLevel = typename attributes::SoftwareQualifiedType<MaxSize>::Asil_B::type_t;

        /// For performance reason these arrays are not initialized.
        // qacpp-4206-R1: Member `m_parent,m_balance,m_left,m_right` not initialized by intention.
        TFixedMapBase() // PRQA S 4206 # R1
            : m_root{InvalidIndex::value}
            , m_nextFreeNode{0}
        {
            // Intentionally left blank.
        }

        /// Clear the map.
        void clear()
        {
            m_root = InvalidIndex::value;
            m_nextFreeNode = 0;
        }

        /// Return size of the container.
        auto size() const -> size_type
        {
            return static_cast<size_type>(m_nextFreeNode);
        }

        /// Return capacity of the container.
        static constexpr auto maxSize() -> size_type
        {
            return MaxSize::value;
        }

        /// Check the map is empty or not.
        bool empty() const
        {
            VFC_ASSERT2( ((InvalidIndex::value == m_root) == (0 == m_nextFreeNode)),
                         "For map to be empty, root should be -1 and next free node should be 0." );
            assertIndexInLegalRange(m_root);
            return (InvalidIndex::value == m_root);
        }

        /// Find out the validity of the index.
        static void assertIndexInLegalRange(index_type idx)
        {
            VFC_ASSERT2( (idx >= InvalidIndex::value) && (idx < MaxSize::value), "Index out of bound." );
            vfc::nop(idx);
        }

        /// To check the valid index of the container.
        /// @param f_idx to check the valid index.
        /// @return true if f_idx is invalid, false otherwise.
        static bool isInvalidIdx(const index_type f_idx)
        {
            assertIndexInLegalRange(f_idx);
            return (f_idx == InvalidIndex::value);
        }

        /// To check the valid index of the container.
        /// @param f_idx to check the valid index.
        /// @return true if f_idx is valid, false otherwise.
        bool isValidIdx(const index_type f_idx) const
        {
            return ((f_idx > InvalidIndex::value) && (f_idx < static_cast<index_type>(size())));
        }

        /// To check if the current node is a root node.
        /// @param f_idx to check the index is root node.
        /// @return true if f_idx is root node, false otherwise.
        bool isRoot(const index_type f_idx) const
        {
            VFC_ASSERT( isValidIdx(f_idx) );
            VFC_ASSERT2( (f_idx == m_root) || isValidIdx(m_parent[f_idx]),
                        "For root node, parent node must be invalid index" );
            return (f_idx == m_root);
        }

        /// To check if the current node is a leaf node.
        /// @param f_idx to check the index is leaf node.
        /// @return true if f_idx is leaf node, false otherwise.
        bool isLeaf(const index_type f_idx) const
        {
            VFC_ASSERT( isValidIdx(f_idx) );
            return ((isInvalidIdx(m_left[f_idx])) && (isInvalidIdx(m_right[f_idx])));
        }

        /// To check if the current node is a left child.
        /// @param f_idx to check the index is left child.
        /// @return true if f_idx is left child node, false otherwise.
        bool isLeftChild(const index_type f_idx) const
        {
            VFC_ASSERT( isValidIdx(f_idx) );
            if( isRoot(f_idx) )
            {
                return false;
            }
            VFC_ASSERT2( f_idx != m_left[m_parent[f_idx]] || isValidIdx(m_parent[f_idx] ),
                        "For left child node, parent node must be valid node" );
            return ((!isInvalidIdx(m_parent[f_idx])) && (f_idx == m_left[m_parent[f_idx]]));
        }

        /// To check if the current node is a right child.
        /// @param f_idx to check the index is right child.
        /// @return true if f_idx is right child node, false otherwise.
        bool isRightChild(const index_type f_idx) const
        {
            VFC_ASSERT( isValidIdx(f_idx) );
            if( isRoot(f_idx) )
            {
                return false;
            }
            VFC_ASSERT2( f_idx != m_right[m_parent[f_idx]] || isValidIdx(m_parent[f_idx]),
                        "For right child node, parent node must be valid node" );
            return ((!isInvalidIdx(m_parent[f_idx])) && (f_idx == m_right[m_parent[f_idx]]));
        }

        /// To calculate balance after all operations.
        void changeBalance( index_type f_idx, vfc::int32_t f_offset )
        {
            VFC_ASSERT2( isValidIdx(f_idx), "Node must be valid to calculate new balance" );
            // The calculation needs to be done in vfc::int32_t
            vfc::int32_t balanceInt = static_cast<vfc::int32_t>(m_balance[f_idx]);
            m_balance[f_idx] = static_cast<balance_type>(balanceInt + f_offset);
            VFC_ASSERT2( balance::veryLeftHeavy <= getBalance(f_idx), "Resulting balance is too left-heavy" );
            VFC_ASSERT2( balance::veryRightHeavy >= getBalance(f_idx), "Resulting balance is too right-heavy" );
        }

        /// Create and link new node with index f_idx.
        /// @param f_idx is created node index.
        /// @param f_parentIdx is parent node index.
        void create(index_type f_idx, index_type f_parentIdx)
        {
            VFC_ASSERT( isValidIdx(f_idx) );
            assertIndexInLegalRange(f_idx);
            m_parent[f_idx] = f_parentIdx;
            m_left[f_idx] = InvalidIndex::value;
            m_right[f_idx] = InvalidIndex::value;
            m_balance[f_idx] = static_cast<balance_type>(balance::balanced);
        }

        /// Get the balance of index f_idx
        /// @param f_idx is index to get its balance.
        /// @return enum balance value with respect to the balance of f_idx.
        auto getBalance(index_type f_idx) const -> balance
        {
            return static_cast<balance>(m_balance[f_idx]);
        }

        /// Initialize node to insert an element.
        auto insert(index_type f_parent) -> index_type
        {
            return insert(f_parent, LeftRight::left);
        }

        /// Initialize node to insert an element.
        /// @param f_parent to insert new index to the left or right of the parent wrt second parameter.
        /// @param f_position position(Left sub tree or right sub tree) to insert new index.
        auto insert(index_type f_parent, LeftRight f_position) -> index_type
        {
            VFC_REQUIRE2( MaxSize::value > size(), "Container must not be full when insert called" );
            const index_type l_new = m_nextFreeNode;
            m_nextFreeNode += 1;

            if( isInvalidIdx(f_parent) )
            {
                // empty map => initialize root
                m_root = l_new;
                create(l_new, f_parent);
            }
            else
            {
                create(l_new, f_parent);
                if( f_position == LeftRight::left )
                {
                    changeBalance( f_parent, -1 );
                }
                else
                {
                    changeBalance( f_parent, 1 );
                }
                bool needUpin = false;
                auto l_updatedBalance = getBalance(f_parent);
                if( f_position == LeftRight::left )
                {
                    // Initialize left node to insert an element.
                    VFC_ASSERT2( isInvalidIdx(m_left[f_parent]),
                                 "left node of the current index must be an Invalid node" );

                    m_left[f_parent] = l_new;
                    needUpin = (l_updatedBalance < balance::balanced);
                }
                else
                {
                    // Initialize right node to insert an element.
                    VFC_ASSERT2( isInvalidIdx(m_right[f_parent]),
                                 "right node of the current index must be an Invalid node" );

                    m_right[f_parent] = l_new;
                    needUpin = (l_updatedBalance > balance::balanced);
                }
                if( needUpin )
                {
                    upin(f_parent);
                }
            }
            return l_new;
        }

        /// Reestablish balance of tree structure after an insertion.
        /// For details see Ottmann page 266+ for details.
        /// @param f_idx Index of current node.
        void upin(index_type f_idx)
        {
            while( !isRoot(f_idx) )
            {
                const index_type l_parent = m_parent[f_idx];

                // figure out if f_idx is left or right child of its parent
                if( isLeftChild(f_idx) )
                {
                    changeBalance( l_parent, -1 );
                    auto l_parentBalance = getBalance(l_parent);
                    if( l_parentBalance == balance::balanced )
                    {
                        return;
                    }
                    else if( l_parentBalance == balance::leftHeavy )
                    {
                        f_idx = l_parent;
                    }
                    else
                    {
                        if( getBalance(f_idx) == balance::leftHeavy )
                        {
                            rotateRight(l_parent);
                            return;
                        }
                        else
                        {
                            rotateLeftRight(l_parent);
                            return;
                        }
                    }
                }

                else
                {
                    VFC_ASSERT2( isRightChild(f_idx), "Node must be the right node" );
                    changeBalance( l_parent, 1 );
                    auto l_parentBalance = getBalance(l_parent);
                    if( l_parentBalance == balance::balanced )
                    {
                        return;
                    }
                    else if( l_parentBalance == balance::rightHeavy )
                    {
                        f_idx = l_parent;
                    }
                    else
                    {
                        if( getBalance(f_idx) == balance::rightHeavy )
                        {
                            rotateLeft(l_parent);
                            return;
                        }
                        else
                        {
                            rotateRightLeft(l_parent);
                            return;
                        }
                    }
                }
            }
        }

        /// Set nodes after rotation of tree.
        /// Set parent nodes of the given inputs and Link f_node with link of f_parent's node.
        /// ~~~
        /// |        f_parent                                                     f_node                |
        /// |         /      \                  Left Rotation                      /    \               |
        /// |      N1        f_node          ----------------->            f_parent      N2             |
        /// |               /      \                                        /      \                    |
        /// |          f_child      N2                                     N1       f_child             |
        /// |                                                                                           |
        /// |        f_parent                                                    f_node                 |
        /// |        /      \                   Right Rotation                    /     \               |
        /// |  f_node       N2               ----------------->                 N1       f_parent       |
        /// |  /      \                                                                  /      \       |
        /// | N1       f_child                                                    f_child        N2     |
        /// ~~~
        /// @param f_parent     Parent node
        /// @param f_node       left / right node
        /// @param f_child      left of right child node or right of left child node
        void setNodes(const index_type f_parent, const index_type f_node, const index_type f_child)
        {
            // re-link parent links
            const index_type l_parent = m_parent[f_parent];
            m_parent[f_parent] = f_node;
            m_parent[f_node] = l_parent;
            if( !isInvalidIdx(f_child) )
            {
                m_parent[f_child] = f_parent;
            }
            // parent of f_paernt is root node. Set current node as root node.
            if( isInvalidIdx(l_parent) )
            {
                m_root = f_node;
            }
            // f_parent is the left node. Link f_parent's parent left node to f_node.
            else if( f_parent == m_left[l_parent] )
            {
                m_left[l_parent] = f_node;
            }
            // f_parent is the right node. Link f_parent's parent right node to f_node.
            else
            {
                VFC_ASSERT2( f_parent == m_right[l_parent], "Parent node must be right node");
                m_right[l_parent] = f_node;
            }
        }

        /// Perform left rotation on current node(f_node_p).
        ///
        /// With @f$ \phi = @f$ `f_parent`, the following rotation is performed:
        ///
        /// ~~~
        /// |    f_parent                             f_node_p       |
        /// |   /      \                                 / \         |
        /// | N1       f_node_p           =>      f_parent  N3       |
        /// |          / \                         /   \             |
        /// |        N2   N3                     N1     N2           |
        /// ~~~
        ///
        /// Since the balance calculation is not given in the book the
        /// following assumptions are taken:
        ///
        /// For a given node @f$ p  @f$, its parent @f$ parent(p) = \phi @f$, the height
        /// function @f$ h @f$ and the balance function @f$ b @f$ the following
        /// node balances are defined:
        ///
        /// @f{align*}{
        ///     b(p)    &= h(right(p)) - h(left(p)) \equiv h_3 - h_2 \newline
        ///     b(\phi) &= h(right(\phi)) - h(left(\phi)) \equiv (1 + \max(h_2, h_3)) - h_1
        /// @f}
        ///
        /// With these balance definitions the following heights can be calculated:
        ///
        /// @f{align*}{
        ///     h_3     &\equiv h \newline
        ///     h_2     &= h - b(p) \newline
        ///     h_1     &= 1 + h - \min(0, b(p)) - b(\phi)
        /// @f}
        ///
        /// With these definitions the total height of the map before the rotation is:
        ///
        /// @f{align*}{
        ///     h(\phi) &= 1 + \max(h_1, 1 + \max(h_2, h_3)) \newline
        ///             &= 2 + h - \min(0, b(p)) - \min(0, b(\phi))
        /// @f}
        ///
        /// After left rotation the balances are defined as:
        ///
        /// @f{align*}{
        ///     b(\phi') &= h_2 - h_1 \newline
        ///              &= b(\phi) - b(p) - 1 + \min(0, b(p)) \newline
        ///     b(p')    &= h_3 - (1 + \max(h_1, h_2)) \newline
        ///              &= \min(b(p), b(\phi) - 1 + \min(0, b(p))) - 1
        /// @f}
        ///
        /// For the total height of the new map @f$ h(p') @f$ it is:
        ///
        /// @f{align*}{
        ///     h(p') &= 1 + \max(1 + \max(h_1, h_2), h_3) \newline
        ///           &= 1 + h + \max(0, 1 + \max(1 - \min(0, b(p)) - b(\phi), -b(p))
        /// @f}
        ///
        /// @param    f_parent Parent node index
        /// @pre      The following nodes must be defined: `f_parent` and `right(f_parent)`
        void rotateLeft(const index_type f_parent)
        {
            VFC_ASSERT2( isValidIdx(f_parent), "parent node must be a valid node" );
            VFC_ASSERT2( isValidIdx(m_right[f_parent]), "right node of the f_parent index must be a valid node." );

            // current relationships of f_parent
            const index_type l_right = m_right[f_parent];   // f_node_p in the diagram
            const index_type l_rightleft = m_left[l_right];

            // current balance
            const vfc::int32_t l_balanceParent = m_balance[f_parent];
            const vfc::int32_t l_balanceRight = m_balance[l_right];

            // re-link subtrees
            m_right[f_parent] = l_rightleft;
            m_left[l_right] = f_parent;

            // re-link parent and set root/left/right node
            setNodes(f_parent, l_right, l_rightleft);

            // fix balance
            const vfc::int32_t l_min0bp = vfc::min(0, l_balanceRight);

            changeBalance( f_parent, -l_balanceRight - 1 + l_min0bp );

            m_balance[l_right] = static_cast<balance_type>
                                (vfc::min(l_balanceRight, l_balanceParent - 1 + l_min0bp) - 1);
        }

        /// Perform left-right double rotation on current node.
        ///
        /// The double rotation consist of two steps:
        ///
        /// * First the left child of `f_parent` is rotated to the left
        /// * Second the node `f_parent` is rotated to the right
        ///
        /// ~~~
        /// |        f_parent                  f_parent                f_node_p                 |
        /// |       /        \                /        \                /     \                 |
        /// |  leftNode       N4     =>    f_node_p     N4    =>   leftNode    f_parent         |
        /// |   /   \                      /     \                  /   \       /     \         |
        /// | N1   f_node_p            leftNode   N3              N1     N2   N3       N4       |
        /// |       / \                  /   \                                                  |
        /// |     N2   N3              N1     N2                                                |
        /// ~~~
        ///
        /// Balance calculation is taken care in left rotation and right rotation.
        ///
        /// @param    f_parent Parent node index
        /// @pre      The following nodes must be defined: `f_parent`, `left(f_parent)` and `right(left(f_parent))`
        void rotateLeftRight(const index_type f_parent)
        {
            // perform left rotation on left subtree
            rotateLeft(m_left[f_parent]);
            // perform right rotation on parent
            rotateRight(f_parent);
        }

        /// Perform right rotation on current node(f_node_p).
        ///
        /// With @f$ \phi = @f$ `f_parent`, the following rotation is performed:
        ///
        /// ~~~
        /// |         f_parent                  f_node_p         |
        /// |         /       \                   / \            |
        /// |       f_node_p   N3       =>      N1   f_parent    |
        /// |       / \                         /     \          |
        /// |     N1   N2                     N2       N3        |
        /// ~~~
        ///
        /// Since the balance calculation is not given in the book the
        /// following assumptions are taken:
        ///
        /// For a given node @f$ p  @f$, its parent @f$ parent(p) = \phi @f$, the height
        /// function @f$ h @f$ and the balance function @f$ b @f$ the following
        /// node balances are defined:
        ///
        /// @f{align*}{
        ///     b(p)    &= h(right(p)) - h(left(p)) \equiv h_2 - h_1 \newline
        ///     b(\phi) &= h(right(\phi)) - h(left(\phi)) \equiv h_3 - (1 + \max(h_1, h_2))
        /// @f}
        ///
        /// With these balance definitions the following heights can be calculated:
        ///
        /// @f{align*}{
        ///     h_1     &\equiv h \newline
        ///     h_2     &= h + b(p) \newline
        ///     h_3     &= 1 + h + \max(0, b(p)) + b(\phi)
        /// @f}
        ///
        /// The total height of the map before rotation is:
        ///
        /// @f{align*}{
        ///     h(\phi) &= 1 + \max(1 + \max(h_1, h_2), h_3) \newline
        ///             &= 2 + h + \max(0, b(p)) + \max(0, b(\phi))
        /// @f}
        ///
        /// After right rotation the balances are defined as:
        ///
        /// @f{align*}{
        ///     b(\phi') &= h_3 - h_2 \newline
        ///              &= b(\phi) - b(p) + 1 + \max(0, b(p)) \newline
        ///     b(p')    &= (1 + \max(h_2, h_3)) - h_1 \newline
        ///              &= \max(b(p), b(\phi) + 1 + \max(0, b(p))) + 1
        /// @f}
        ///
        /// For the total height of the new map @f$ h(p') @f$ it is:
        ///
        /// @f{align*}{
        ///     h(p') &= 1 + \max(h_1, 1 + \max(h_2, h_3)) \newline
        ///           &= 1 + h + \max(0, 1 + \max(b(p), 1 + \max(0, b(p)) + b(\phi)))
        /// @f}
        ///
        /// @param    f_parent Parent node index
        /// @pre      The following nodes must be defined: `f_parent` and `left(f_parent)`
        void rotateRight(const index_type f_parent)
        {
            VFC_ASSERT2( isValidIdx(f_parent), "parent node must be a valid node" );
            VFC_ASSERT2( isValidIdx(m_left[f_parent]), "left node of the f_parent index must be a valid node" );

            // current relationships of f_parent
            const index_type l_left = m_left[f_parent]; // f_node_p in diagram
            const index_type l_leftright = m_right[l_left];

            // current balance
            const vfc::int32_t l_balanceParent = m_balance[f_parent];
            const vfc::int32_t l_balanceLeft = m_balance[l_left];

            // re-link subtrees
            m_left[f_parent] = l_leftright;
            m_right[l_left] = f_parent;

            // re-link parent and set root/left/right node
            setNodes(f_parent, l_left, l_leftright);

            // fix balance:
            const vfc::int32_t l_max0bp = vfc::max(0, l_balanceLeft);
            changeBalance( f_parent, - l_balanceLeft + 1 + l_max0bp);

            m_balance[l_left] = static_cast<balance_type>
                                (vfc::max(l_balanceLeft, l_balanceParent + 1 + l_max0bp) + 1);
        }

        /// Perform right-left double rotation on current node.
        ///
        /// The double rotation consist of two steps:
        ///
        /// * First the right child of `f_parent` is rotated to the right
        /// * Second the node `f_parent` is rotated to the left
        ///
        /// ~~~
        /// |        f_parent                     f_parent                           f_node_p           |
        /// |       /        \                   /        \                           /     \           |
        /// |     N1       rightNode    =>     N1       f_node_p      =>      f_parent     rightNode    |
        /// |                /   \                        / \                  /    \       /   \       |
        /// |           f_node_p  N4                    N2  rightNode        N1      N2    N3    N4     |
        /// |              / \                              /   \                                       |
        /// |            N2   N3                          N3     N4                                     |
        /// ~~~
        ///
        /// Balance calculation is taken care in right rotation and left rotation.
        ///
        /// @param    f_parent Parent node index
        /// @pre      The following nodes must be defined: `f_parent`, `right(f_parent)` and `left(right(f_parent))`
        void rotateRightLeft(const index_type f_parent)
        {
            // perform right rotation on left subtree
            rotateRight(m_right[f_parent]);
            // perform right rotation on parent
            rotateLeft(f_parent);
        }

        /// upout function is complex.
        /// Reestablish map balance of map structure after a removal of node if the tree is not balanced.
        /// Upout works on the previous parent( parent before replacing node) of the successor/predecessor node,
        /// in case successor/predecessor is available.
        /// For details see Ottmann page 270+ for details.
        /// @param f_idx Node index of modified subtree.
        /// @param f_isSuccAvailable needs to perform upout() on previous parent of successor-f_idx.
        /// @param f_isPredAvailable needs to perform upout() on previous parent of predecessor-f_idx.
        void upout(index_type f_idx, bool f_isSuccAvailable, bool f_isPredAvailable)
        {
            while( !isRoot(f_idx) )
            {
                // After removing left node or right node which are either leaf node or node with only one child,
                // and not having symmetric predecessor or successor to replace.
                if( (f_isSuccAvailable == false) && (f_isPredAvailable == false) )
                {
                    if( (getBalance(f_idx) != balance::balanced) )
                    {
                        return; // do nothing
                    }
                }

                index_type l_parent = m_parent[f_idx];

                // case 1: f_idx is left child of l_parent after deleted the node removedNode.
                // Parent of successor is not the removedNode.
                if( ( isLeftChild(f_idx) && (f_isPredAvailable == false) ) || (f_isSuccAvailable == true) )
                {
                    if( f_isSuccAvailable == true )
                    {
                        l_parent = f_idx;
                        f_isSuccAvailable = false;
                    }

                    const balance l_oldBalanceParent = getBalance(l_parent);
                    changeBalance(l_parent, 1);

                    if( l_oldBalanceParent == balance::rightHeavy )
                    {
                        // Get right child of l_parent.
                        const index_type l_parentRight = m_right[l_parent];

                        const balance l_balanceParentRight = getBalance(l_parentRight);

                        if( l_balanceParentRight == balance::balanced )
                        {
                            // After removing successor node, l_parent becomes very right heavy.
                            // Left rotation on l_parent makes l_parent right heavy and does not affect the
                            // parent of l_parent and other nodes. Map becomes balanced and properly linked.
                            rotateLeft(l_parent);
                            return;
                        }
                        else if( l_balanceParentRight == balance::rightHeavy )
                        {
                            // After removing successor node, l_parent becomes very right heavy.
                            // Perform left rotation and still map needs rebalancing and relinking.
                            rotateLeft(l_parent);

                            // perform upout() on new node
                            f_idx = l_parentRight;
                        }
                        else
                        {
                            VFC_ASSERT2( l_balanceParentRight == balance::leftHeavy, "Balance of parent's right node must be left heavy");
                            VFC_ASSERT2( !isInvalidIdx(m_left[l_parentRight]),
                                "left child node of l_parentRight child node must be valid index" );
                            const index_type l_parentRightLeft = m_left[l_parentRight];

                            // After removing successor node, l_parent becomes very right heavy.
                            // Perform right left rotation and still map needs rebalancing and relinking.
                            rotateRightLeft(l_parent);
                            // perform upout() on new node
                            f_idx = l_parentRightLeft;
                        }
                    }
                    else
                    {
                        f_idx = l_parent;
                    }
                }

                // case 2: f_idx is right child of l_parent
                // Parent of predecessor is not the removedNode.
                else
                {
                    VFC_ASSERT2( (isRightChild(f_idx) && (f_isSuccAvailable == false) ) || (f_isPredAvailable == true),
                                "Node must be the right node and successor node must be unavailable" );
                    if( f_isPredAvailable == true )
                    {
                        l_parent = f_idx;
                        f_isPredAvailable = false;
                    }

                    const balance l_oldBalanceParent = getBalance(l_parent);

                    changeBalance( l_parent, -1 );
                    if( l_oldBalanceParent == balance::leftHeavy )
                    {
                        // Get left child of l_parent
                        const index_type l_parentLeft = m_left[l_parent];

                        const balance l_balanceParentLeft = getBalance(l_parentLeft);

                        if( l_balanceParentLeft == balance::balanced )
                        {
                            // After removing predecessor node, l_parent becomes very left heavy.
                            // Right rotation on l_parent makes l_parent left heavy and does not affect the
                            // parent of l_parent and other nodes. Map becomes balanced and properly linked.
                            rotateRight(l_parent);
                            return;
                        }
                        else if( l_balanceParentLeft == balance::leftHeavy )
                        {
                            // After removing predecessor node, l_parent becomes very left heavy.
                            // Perform right rotation and still map needs rebalancing and relinking.
                            rotateRight(l_parent);

                            // perform upout() on new node
                            f_idx = l_parentLeft;
                        }
                        else
                        {
                            VFC_ASSERT2( l_balanceParentLeft == balance::rightHeavy, "Balance of parent's left node must be right heavy");
                            VFC_ASSERT2( !isInvalidIdx(m_right[l_parentLeft]),
                                "right child node of l_parentLeft child node must be valid index" );
                            const index_type l_parentLeftRight = m_right[l_parentLeft];

                            // After removing predecessor node, l_parent becomes very left heavy.
                            // Perform left right rotation and still map needs rebalancing and relinking.
                            rotateLeftRight(l_parent);

                            // perform upout() on new node
                            f_idx = l_parentLeftRight;
                        }
                    }
                    else
                    {
                        f_idx = l_parent;
                    }
                }
            }
        }

        /// Relink the node after swapping the last node with removed element node.
        /// @param f_idx removed element node.
        /// @param f_lastIdx index of last node.
        void moveLastNode(index_type f_idx, index_type f_lastIdx)
        {
            VFC_ASSERT2( f_idx!=f_lastIdx, "current index must not be the last index" );
            // Update the references of the moved node.
            m_balance[f_idx] = m_balance[f_lastIdx];
            m_left[f_idx] = m_left[f_lastIdx];
            m_right[f_idx] = m_right[f_lastIdx];
            m_parent[f_idx] = m_parent[f_lastIdx];

            // Fix left child node reference.
            const index_type l_left = m_left[f_lastIdx];
            if( !isInvalidIdx(l_left) )
            {
                m_parent[l_left] = f_idx;
            }

            // Fix right child node reference.
            const index_type l_right = m_right[f_lastIdx];
            if( !isInvalidIdx(l_right) )
            {
                m_parent[l_right] = f_idx;
            }

            // Fix parent node reference.
            const index_type l_parent = m_parent[f_lastIdx];
            if( !isInvalidIdx(l_parent) )
            {
                if( m_right[l_parent] == f_lastIdx )
                {
                    m_right[l_parent] = f_idx;
                }
                else
                {
                    VFC_ASSERT2( m_left[l_parent] == f_lastIdx, "Last node must be parent's left node" );
                    m_left[l_parent] = f_idx;
                }
            }

            // Fix root node reference.
            if( isRoot(f_lastIdx) )
            {
                m_root = f_idx;
            }
        }

        /// Find symmetric successor of current node.
        /// The symmetric successor is the left most node on the right subtree of the current node.
        ///
        /// ~~~
        /// |                       root                     |
        /// |                ______/    \______              |
        /// |               /                  \             |
        /// |            left                   N4           |
        /// |           /    \                /    \         |
        /// |         N1      N2       root_succ    N5       |
        /// |                / \                             |
        /// |       left_succ   N3                           |
        /// ~~~
        ///
        /// @param f_idx Current node index to find successor for.
        /// @return Index of successor or `-1` in case of no successor found.
        auto symSuccessor(const index_type f_idx) -> index_type
        {
            index_type l_idx = m_right[f_idx];
            index_type l_res = l_idx;

            while( !isInvalidIdx(l_idx) )
            {
                l_res = l_idx;
                l_idx = m_left[l_idx];
            }

            return l_res;
        }

        /// Find symmetric predecessor of current node.
        /// The symmetric predecessor is the right most node on the left subtree of the current node.
        ///
        /// ~~~
        /// |                       root                     |
        /// |                ______/    \______              |
        /// |               /                  \             |
        /// |             N1                   Right         |
        /// |            /  \                 /    \         |
        /// |          N2    root_pred      N3      N4       |
        /// |                                \               |
        /// |                                 right_pred     |
        /// ~~~
        ///
        /// @param f_idx Current node index to find predecessor for.
        /// @return Index of predecessor or `-1` in case of no predecessor found.
        auto symPredecessor(const index_type f_idx) -> index_type
        {
            index_type l_idx = m_left[f_idx];
            index_type l_res = l_idx;

            while( !isInvalidIdx(l_idx) )
            {
                l_res = l_idx;
                l_idx = m_right[l_idx];
            }

            return l_res;
        }

        /// Relink nodes(parent, left, right, root) after removing a node from the tree.
        /// Balance will be adjusted by upout function.
        /// @param f_idx Node that has been replaced by predecessor/successor.
        /// @param f_IndexPredSucc Symmetric predecessor/successor.
        void linkNodesAfterDelete(const index_type f_idx, const index_type f_IndexPredSucc)
        {
            const index_type l_parent = m_parent[f_idx];
            const index_type l_left = m_left[f_idx];
            const index_type l_right = m_right[f_idx];
            VFC_ASSERT2( !isInvalidIdx(l_left), "Replacing node must have left child node" );
            VFC_ASSERT2( !isInvalidIdx(l_right), "Replacing node must have right child node" );

            // set new children links
            m_left[f_IndexPredSucc] = l_left;
            m_right[f_IndexPredSucc] = l_right;

            // set new parent of predecessor/successor
            m_parent[f_IndexPredSucc] = l_parent;

            // set new parent ID on children
            m_parent[l_right] = f_IndexPredSucc;
            m_parent[l_left] = f_IndexPredSucc;

            // set balance => will be adjusted by upout()
            m_balance[f_IndexPredSucc] = m_balance[f_idx];

            // replace `f_idx` with predecessor/successor
            if( isRoot(f_idx) )
            {
                // reassign root node
                m_root = f_IndexPredSucc;
            }
            else
            {
                updateChildNode(f_idx, l_parent, f_IndexPredSucc);
            }
        }

        /// Replace current node with predecessor/successor and fix balance
        /// when parent of predecessor/successor is current node.
        /// @param f_idx            Current node that has been replaced with predecessor/successor.
        /// @param f_IndexPredSucc  Predecessor/successor node.
        void replaceCurrentNodeWithPredSucc(const index_type f_idx, const index_type f_IndexPredSucc)
        {
            const index_type l_parent = m_parent[f_idx];
            // replace `f_idx` with predecessor/successor
            if( isRoot(f_idx) )
            {
                // reassign root node
                m_root = f_IndexPredSucc;
            }
            else
            {
                updateChildNode(f_idx, l_parent, f_IndexPredSucc);
                // fix balance
                upout(f_IndexPredSucc, false, false);
            }
        }

        /// Update left/right child node of parent node after replacing removing node with predecessor/successor.
        /// @param f_idx         Node that has been replaced by predecessor/successor.
        /// @param f_parent      Parent of node f_idx.
        /// @param f_predSucc    Predecessor/successor node.
        void updateChildNode(const index_type& f_idx, const index_type& f_parent, const index_type& f_predSucc)
        {
            if( isLeftChild(f_idx) )
            {
                m_left[f_parent] = f_predSucc;
            }
            else
            {
                VFC_ASSERT2( isRightChild(f_idx), "Removing node must be the right child");
                m_right[f_parent] = f_predSucc;
            }
        }

        /// Move/replace the node to be removed with its symmetric successor.
        /// Node to be removed must be replaced by its symmetric successor when it is right heavy.
        /// Does not preserve balancing of tree.
        /// @param f_idx Current node to replace with successor.
        void moveSuccessor(const index_type f_idx)
        {
            VFC_ASSERT2( isValidIdx(f_idx), "index node must be a valid node" );

            // get symmetric successor of current node
            const index_type l_succ = symSuccessor(f_idx);

            // make sure successor is available
            VFC_ASSERT2( isValidIdx(l_succ), "successor node must be a valid node" );

            // get relatives of current node
            const index_type l_parent = m_parent[f_idx];
            const index_type l_left = m_left[f_idx];

            // get relatives of successor
            const index_type l_succParent = m_parent[l_succ];
            const index_type l_succRight = m_right[l_succ];

            // parent of successor must always be available
            VFC_ASSERT2( isValidIdx(l_succParent), "Parent of successor must be a valid index" );

            // make sure balance of parent node is "right-heavy"
            VFC_ASSERT2( getBalance(f_idx) >= balance::balanced, "parent node must be balanced or right heavy" );

            // check if parent of successor `l_succParent` is current node `f_idx`
            //
            // ~~~
            // |         f_idx/l_succParent            |
            // |           /           \               |
            // |      l_left           l_succ          |
            // ~~~
            //
            if( f_idx == l_succParent )
            {
                // in this case `l_succ` must always be the right child
                VFC_ASSERT2( isRightChild(l_succ), "l_succ must be a right child" );

                m_left[l_succ] = l_left;

                // update parent link on successor
                m_parent[l_succ] = l_parent;

                // set new parent ID on left child
                if( !isInvalidIdx(l_left) )
                {
                    m_parent[l_left] = l_succ;
                }

                // decrement balance by one
                m_balance[l_succ] = static_cast<balance_type>(static_cast<vfc::int32_t>(m_balance[f_idx]) - 1);

                replaceCurrentNodeWithPredSucc(f_idx, l_succ);
            }
            else
            {
                // in this case successor must always be a left child
                VFC_ASSERT2( isLeftChild(l_succ), "l_succ must be a left child" );

                // Successor has a right child which needs relinking
                //
                // ~~~
                // |            ___f_idx___                |
                // |           /           \               |
                // |      l_left         l_succParent      |
                // |        /             /     \          |
                // |      XX         l_succ       YY       |
                // |                     \                 |
                // |                    succRightChild     |
                // ~~~
                //
                if( !isInvalidIdx(l_succRight) )
                {
                    // set proper parent link of child
                    m_parent[l_succRight] = m_parent[l_succ];

                    // set proper left/right link of parent
                    m_left[l_succParent] = l_succRight;
                }
                // Successor without a right child
                //
                // ~~~
                // |            ___f_idx___                |
                // |           /           \               |
                // |      l_left         l_succParent      |
                // |        /             /     \          |
                // |      XX         l_succ       YY       |
                // ~~~
                //
                else
                {
                    // unlink successor from its parent
                    m_left[l_succParent] = InvalidIndex::value;
                }

                linkNodesAfterDelete(f_idx, l_succ);

                // perform upout() on previous parent of predecessor
                upout(l_succParent,true, false);
            }
        }

        /// Move/replace the node to be removed with its symmetric predecessor.
        /// Node to be removed must be replaced by its symmetric predecessor when it is balanced or left heavy.
        /// Does not preserve balancing of tree.
        /// @param f_idx Current node to replace with predecessor.
        void movePredecessor(const index_type f_idx)
        {
            VFC_ASSERT2( isValidIdx(f_idx), "index node must be a valid node" );

            // get symmetric predecessor of current node
            const index_type l_pred = symPredecessor(f_idx);

            // make sure predecessor is available
            VFC_ASSERT2( isValidIdx(l_pred), "predecessor node must be a valid node" );

            // get relatives of current node
            const index_type l_parent = m_parent[f_idx];
            const index_type l_right = m_right[f_idx];

            // get relatives of predecessor
            const index_type l_predParent = m_parent[l_pred];
            const index_type l_predLeft = m_left[l_pred];

            // parent of predecessor must always be available
            VFC_ASSERT2( isValidIdx(l_predParent), "parent of predecessor must be a valid index" );

            // make sure balance of parent node is "left-heavy"
            VFC_ASSERT2( getBalance(f_idx) <= balance::balanced, "parent node must be balanced or left heavy" );

            // check if parent of predecessor `l_predParent` is current node `f_idx`
            //
            // ~~~
            // |         f_idx/l_predParent            |
            // |           /           \               |
            // |      l_pred           l_right         |
            // ~~~
            //
            if( f_idx == l_predParent )
            {
                // in this case `l_pred` must always be the left child
                VFC_ASSERT2( isLeftChild(l_pred), "l_pred must be a left child" );

                m_right[l_pred] = l_right;

                // update parent link on predecessor
                m_parent[l_pred] = l_parent;

                // set new parent ID on right child
                if( !isInvalidIdx(l_right) )
                {
                    m_parent[l_right] = l_pred;
                }

                // increment balance by one
                m_balance[l_pred] = static_cast<balance_type>(static_cast<vfc::int32_t>(m_balance[f_idx]) + 1);

                replaceCurrentNodeWithPredSucc(f_idx, l_pred);
            }
            else
            {
                // in this case predecessor must always be a right child
                VFC_REQUIRE2( isRightChild(l_pred), "l_pred must be a right child" );

                // Predecessor has a left child which needs relinking
                //
                // ~~~
                // |            ___f_idx___                |
                // |           /           \               |
                // |      l_predParent     l_right         |
                // |        /      \            \          |
                // |      XX       l_pred       YY         |
                // |               /                       |
                // |     predLeftChild                     |
                // ~~~
                //
                if( !isInvalidIdx(l_predLeft) )
                {
                    // set proper parent link of child
                    m_parent[l_predLeft] = m_parent[l_pred];

                    // set proper left/right link of parent
                    m_right[l_predParent] = l_predLeft;
                }
                // Predecessor without a left child
                //
                // ~~~
                // |            ___f_idx___                |
                // |           /           \               |
                // |      l_predParent     l_right         |
                // |        /      \            \          |
                // |      XX       l_pred       YY         |
                // ~~~
                //
                else
                {
                    m_right[l_predParent] = InvalidIndex::value;
                }
                linkNodesAfterDelete(f_idx, l_pred);

                // perform upout() on previous parent of predecessor
                upout(l_predParent,false,true);
            }
        }

        /// Swap predecessor/successor based on the tree balance.
        void movePredSucc(const index_type f_idx)
        {
            if( getBalance(f_idx) <= balance::balanced )
            {
                movePredecessor(f_idx);
            }
            else
            {
                moveSuccessor(f_idx);
            }
        }

        // Decrement the size by one after deleting an element
        // Fix node after swapping with last node.
        void decrementSize(const index_type f_idx)
        {
            if( m_nextFreeNode == 0 )
            {
                return;
            }
            VFC_ASSERT( isValidIdx(f_idx) );

            const index_type l_last = m_nextFreeNode-1;
            if( f_idx != l_last )
            {
                moveLastNode(f_idx, l_last);
            }
            // decrement `next` index and get its index
            m_nextFreeNode -= 1;
        }

        /// Remove root node from the map.
        /// Replacement for the root node will be found if root node is not the only node present in the map.
        void removeRoot()
        {
            VFC_ASSERT2( isValidIdx( m_root ), "Root can only be removed if it is valid" );
            const index_type l_idx = m_root;

            // check if index is last node
            if( isLeaf(l_idx) )
            {
                clear();
            }
            else
            {
                movePredSucc(l_idx);
            }
            decrementSize(l_idx);
        }

        /// Remove left child of `f_parent` node
        /// @param f_parent is the Parent node index
        void removeLeftNode(const index_type f_parent)
        {
            VFC_ASSERT2( !isInvalidIdx(f_parent), "f_parent index must be a non empty node" );
            VFC_ASSERT2( !isInvalidIdx(m_left[f_parent]), "left node of f_parent must be a valid index" );

            const index_type l_leftNodeToBeRemoved = m_left[f_parent];

            // with RN = l_leftNodeToBeRemoved the map looks like this:
            //
            // ~~~
            // |     f_parent               f_parent               f_parent     |
            // |      /   \                   /   \                 /    \      |
            // |    RN     x       or        RN    x       or      RN     x     |
            // |          / \                     /                        \    |
            // |         y   z                   y                          z   |
            // ~~~
            //
            // In the second case a right-left rotation is required to
            // get back to balance, in both other cases a single left rotation
            // on f_parent is sufficient

            // case 1: current node RN is a leaf (has no children)
            // with RN = l_leftNodeToBeRemoved the map looks like this:
            //
            // ~~~
            // |        f_parent        |
            // |        /               |
            // |      RN                |
            // ~~~
            //
            if( isLeaf(l_leftNodeToBeRemoved) )
            {
                // unlink node from parent and increment balance
                m_left[f_parent] = InvalidIndex::value;
                changeBalance( f_parent, 1 );

                // the node to perform upout() on:
                index_type l_upout = f_parent;

                if( getBalance(f_parent) > balance::rightHeavy )
                {
                    const index_type l_parentRight = m_right[f_parent];
                    const balance l_balanceParentRight = getBalance(l_parentRight);

                    if( l_balanceParentRight == balance::leftHeavy )
                    {
                        // new root will be parent->right->left
                        l_upout = m_left[l_parentRight];

                        rotateRightLeft(f_parent);
                    }
                    else
                    {
                        // new root will be parent->right
                        l_upout = l_parentRight;
                        rotateLeft(f_parent);
                    }
                }

                // fix balance of parent maps
                upout(l_upout, false, false);
            }

            // case 2: RN only has one child l_q
            // with RN = l_leftNodeToBeRemoved the map looks like this:
            //
            // ~~~
            // |      f_parent                f_parent       |
            // |      /     \                  /    \        |
            // |    RN       x       or      RN      x       |
            // |     \      / \              /      / \      |
            // |     l_q   y   z          l_q      y   z     |
            // ~~~
            //
            else if( isInvalidIdx(m_left[l_leftNodeToBeRemoved]) != isInvalidIdx(m_right[l_leftNodeToBeRemoved]) )
            {
                index_type l_q = InvalidIndex::value;
                if( isInvalidIdx(m_left[l_leftNodeToBeRemoved]) )
                {
                    VFC_ASSERT( isLeaf(m_right[l_leftNodeToBeRemoved]) );
                    l_q = m_right[l_leftNodeToBeRemoved];
                }
                else
                {
                    VFC_ASSERT2( isInvalidIdx(m_right[l_leftNodeToBeRemoved]), "Node must not have a right child");
                    VFC_ASSERT( isLeaf(m_left[l_leftNodeToBeRemoved]) );
                    l_q = m_left[l_leftNodeToBeRemoved];
                }

                VFC_ASSERT2( isValidIdx(l_q), "l_q must be either left node or right node" );
                VFC_ASSERT2( isLeaf(l_q), "l_q must be a leaf node" );
                VFC_ASSERT2( getBalance(l_q) == balance::balanced, "l_q should have same no of left and right nodes" );

                // replace RN with q
                m_left[f_parent] = l_q;
                m_parent[l_q] = f_parent;

                // call upout()
                upout(l_q, false, false);
            }

            // case 3: RN is inner node with both children.
            // with RN = l_leftNodeToBeRemoved the map looks like this:
            //
            // ~~~
            // |      f_parent                f_parent       |
            // |      /     \                  /    \        |
            // |    RN       x       or      RN      x       |
            // |   /  \     / \             /  \    / \      |
            // | C1   C2   y   z          C1   C2  y   z     |
            // |                         /  \    \           |
            // |                        a    b    c
            // ~~~
            //
            else
            {
                movePredSucc(l_leftNodeToBeRemoved);
            }
            decrementSize(l_leftNodeToBeRemoved);
        }

        /// Remove right child of `f_parent` node.
        /// @param f_parent is the Parent node index.
        void removeRightNode(const index_type f_parent)
        {
            VFC_ASSERT2( !isInvalidIdx(f_parent), "f_parent index must be a non empty node" );
            VFC_ASSERT2( !isInvalidIdx(m_right[f_parent]), "right node of f_parent must be a valid index" );

            const index_type l_rightNodeToBeRemoved = m_right[f_parent];

            // with RN = l_leftNodeToBeRemoved the map looks like this:
            //
            // ~~~
            // |      f_parent              f_parent              f_parent     |
            // |      /    \                  /   \                /   \       |
            // |     x     RN      or        x     RN      or      x     RN    |
            // |    / \                     /                       \          |
            // |   y   z                   y                         z         |
            // ~~~
            //
            // In the third case a left-right rotation is required to
            // get back to balance, in both other cases a single right rotation
            // on f_parent is sufficient

            // case 1: current node RN is a leaf (has no children)
            // with RN = l_leftNodeToBeRemoved the map looks like this:
            //
            // ~~~
            // |      f_parent          |
            // |           \            |
            // |           RN           |
            // ~~~
            //
            if( isLeaf(l_rightNodeToBeRemoved) )
            {
                // unlink node from parent and increment balance
                m_right[f_parent] = InvalidIndex::value;
                changeBalance( f_parent, -1 );

                // the node to perform upout() on:
                index_type l_upout = f_parent;

                if( getBalance(f_parent) < balance::leftHeavy )
                {
                    const index_type l_parentLeft = m_left[f_parent];
                    const balance l_balanceParentLeft = getBalance(l_parentLeft);

                    if( l_balanceParentLeft == balance::rightHeavy )
                    {
                        // new root will be parent->right->left
                        l_upout = m_right[l_parentLeft];

                        rotateLeftRight(f_parent);
                    }
                    else
                    {
                        // new root will be parent->right
                        l_upout = l_parentLeft;
                        rotateRight(f_parent);
                    }
                }

                // fix balance of parent maps
                upout(l_upout, false, false);
            }

            // case 2: RN only has one child l_q
            // with RN = l_rightNodeToBeRemoved the map looks like this:
            //
            // ~~~
            // |      f_parent                f_parent       |
            // |      /     \                  /    \        |
            // |     x      RN       or       x      RN      |
            // |    / \       \              / \     /       |
            // |   y   z      l_q           y   z  l_q       |
            // ~~~
            ///
            else if( isInvalidIdx(m_left[l_rightNodeToBeRemoved]) != isInvalidIdx(m_right[l_rightNodeToBeRemoved]) )
            {
                index_type l_q = InvalidIndex::value;
                if( isInvalidIdx(m_left[l_rightNodeToBeRemoved]) )
                {
                    VFC_ASSERT( isLeaf(m_right[l_rightNodeToBeRemoved]) );
                    l_q = m_right[l_rightNodeToBeRemoved];
                }
                else
                {
                    VFC_ASSERT2( isInvalidIdx(m_right[l_rightNodeToBeRemoved]), "Node must not have a right child");
                    VFC_ASSERT( isLeaf(m_left[l_rightNodeToBeRemoved]) );
                    l_q = m_left[l_rightNodeToBeRemoved];
                }

                VFC_ASSERT2( isValidIdx(l_q), "l_q should be either left node or right node" );
                VFC_ASSERT2( isLeaf(l_q), "l_q must be a leaf node" );
                VFC_ASSERT2( getBalance(l_q) == balance::balanced, "l_q should have same no of left and right nodes" );

                // replace RN with q
                m_right[f_parent] = l_q;
                m_parent[l_q] = f_parent;

                // call upout()
                upout(l_q, false, false);
            }

            // case 3: RN is inner node with both children.
            // with RN = l_rightNodeToBeRemoved the map looks like this:
            //
            // ~~~
            // |      f_parent                  f_parent          |
            // |      /     \                    /     \          |
            // |     x      RN       or         x       RN        |
            // |    / \    /  \                / \     /  \       |
            // |   y   z  C1   C2             y   z   C1  C2      |
            // |                                     /   /  \     |
            // |                                    a   b    c    |
            // ~~~
            //
            else
            {
                movePredSucc(l_rightNodeToBeRemoved);
            }
            decrementSize(l_rightNodeToBeRemoved);
        }

        /// Index pointing to current root node
        index_type              m_root;
        /// Index pointing to the next empty node
        index_type              m_nextFreeNode;

        TCArray<index_type, CapacityValue>      m_parent;      //< Parent node storage
        TCArray<index_type, CapacityValue>      m_left;        //< Left node storage
        TCArray<index_type, CapacityValue>      m_right;       //< Right node storage
        TCArray<balance_type, CapacityValue>    m_balance;     //< Balance value of the respective node
    }; // struct TFixedMapBase closed

    // ==================================================================================
    template< class KeyType, class MappedType, vfc::int32_t CapacityValue >
    class TConstMapIterator;

    template< class KeyType, class MappedType, vfc::int32_t CapacityValue >
    class TConstMapReverseIterator;

    template< class KeyType, class MappedType, vfc::int32_t CapacityValue >
    class TMapIteratorBase;

    template< class KeyType, class MappedType, vfc::int32_t CapacityValue >
    class TMapIterator;

    template< class KeyType, class MappedType, vfc::int32_t CapacityValue >
    class TMapReverseIterator;

    /// TFixedMapImpl class contains the concrete implementation of API functions at TFixedMap class.
    /// Stores all key and mapped-value values, handles construction and destruction of keys and mapped values,
    /// performs key comparisons, maintains the tree structure using TFixedMapBase.
    /// Iterator functions are implemented at impl level.
    /// The overall logic and implementation is rather complex due to non-trivial tree manipulations that
    /// are needed to ensure the balance.
    /// @tparam KeyType          Data type of keys to be stored
    /// @tparam MappedType       Data type of values to be stored
    /// @tparam CapacityValue    Capacity of the map
    template< class KeyType, class MappedType, vfc::int32_t CapacityValue >
    struct TFixedMapImpl
    {
        static_assert( CapacityValue >= 0, "Capacity value of TFixedMap must be non-negative" );
        using assertLevel = typename vfc::attributes::SoftwareQualifiedType<KeyType>::Asil_B::type_t;
        using Base = TFixedMapBase< CapacityValue >;
        using const_iterator = TConstMapIterator< KeyType, MappedType, CapacityValue >;
        using iterator = TMapIterator< KeyType, MappedType, CapacityValue >;
        using const_reverse_iterator = TConstMapReverseIterator< KeyType, MappedType, CapacityValue >;
        using reverse_iterator = TMapReverseIterator< KeyType, MappedType, CapacityValue >;
        using MaxSize = typename Base::MaxSize;
        using size_type = typename Base::size_type;
        /// Type used for indices in the map structure.
        using index_type = typename Base::index_type;
        /// Type used for balance storage in the map structure.
        using balance_type = typename Base::balance_type;
        /// Type used for key definitions in the map structure.
        using key_type = KeyType;
        /// Type used for mapped values in the map structure.
        using mapped_type = MappedType;
        /// A type that provides a key value pair of KeyType and MappedType type.
        using keyValPair = vfc::TPair<key_type, mapped_type>;
        /// A return type when iterator and a bool indicating insertion is returned.
        using iterBoolPair = vfc::TPair<iterator, bool>;
        /// A return type provides index and bool pair which indicating insertion is required or not.
        using indexBoolPair = vfc::TPair<index_type, bool>;
        /// A type that provides pair of iterator types.
        using iterPair = vfc::TPair<iterator, iterator>;
        /// A type that provides pair of iterator types.
        using const_iterPair = vfc::TPair<const_iterator, const_iterator>;
        using InvalidIndex = typename Base::InvalidIndex;
        using hasTrivialKeyValDTor_t = typename TInt2Boolean<THasTrivialDTor<keyValPair>::value>::type;

        /// Default constructor.
        TFixedMapImpl() = default;

        /// Range base constructor.
        // qacpp-2009-R2: Size of argument unknown in template context.
        template< typename IterType >
        TFixedMapImpl(IterType first, IterType end) // PRQA S 2009 # R2
            : TFixedMapImpl{}
        {
            insert(first, end);
        }

        /// Initializer list constructor.
        // qacpp-2009-R2: Size of argument unknown in template context.
        explicit TFixedMapImpl(std::initializer_list<keyValPair> list) // PRQA S 2009 # R2
            : TFixedMapImpl{}
        {
            insert(list);
        }

        /// Copy constructor.
        TFixedMapImpl(const TFixedMapImpl &f_otherMap) : TFixedMapImpl{}
        {
            for( index_type id = 0 ; id < static_cast<index_type>(f_otherMap.size()) ; ++id )
            {
                ::new( &key(id) ) key_type{ f_otherMap.key(id) };
                ::new( &val(id) ) mapped_type{ f_otherMap.val(id) };
                setNodes(id, f_otherMap);
            }
            setRootAndNext(f_otherMap);
            VFC_ENSURE2( size() == f_otherMap.size(), "Both the map size should be same after copy constructor." );
        }

        /// Move constructor.
        /// @param f_otherMap values to be moved to map.
        TFixedMapImpl(TFixedMapImpl &&f_otherMap) : TFixedMapImpl{}
        {
            for( index_type id = 0 ; id < static_cast<index_type>(f_otherMap.size()) ; ++id )
            {
                ::new( &key(id) ) key_type{ vfc::move(f_otherMap.key(id)) };
                ::new( &val(id) ) mapped_type{ vfc::move(f_otherMap.val(id)) };
                setNodes(id, f_otherMap);
            }
            setRootAndNext(f_otherMap);
            VFC_ENSURE2( (size() == f_otherMap.size()), "Both the map size should be same after move constructor." );
        }

        /// Copy assignment operator.
        /// @param f_otherMap replaces the contents with a copy of the contents of f_otherMap.
        /// @return pointer to the current object.
        TFixedMapImpl& operator=(const TFixedMapImpl &f_otherMap)
        {
            if( this != &f_otherMap ) //no self assignment
            {
                clear();
                for( index_type id = 0 ; id < static_cast<index_type>(f_otherMap.size()) ; ++id )
                {
                    ::new( &key(id) ) key_type{ f_otherMap.key(id) };
                    ::new( &val(id) ) mapped_type{ f_otherMap.val(id) };
                    setNodes(id, f_otherMap);
                }
                setRootAndNext(f_otherMap);
            }
            VFC_ENSURE2( size() == f_otherMap.size(), "Both the map size should be same after copy assignment." );
            return *this;
        }

        /// Move assignment operator.
        /// @param f_otherMap replaces the contents with those of f_otherMap using move semantics.
        /// @return pointer to the current object.
        TFixedMapImpl& operator=(TFixedMapImpl &&f_otherMap)
        {
            if( this != &f_otherMap ) //no self assignment
            {
                clear();
                for( index_type id = 0 ; id < static_cast<index_type>(f_otherMap.size()) ; ++id )
                {
                    ::new( &key(id) ) key_type{ vfc::move(f_otherMap.key(id)) };
                    ::new( &val(id) ) mapped_type{ vfc::move(f_otherMap.val(id)) };
                    setNodes(id, f_otherMap);
                }
                setRootAndNext(f_otherMap);
            }
            VFC_ENSURE2( (size() == f_otherMap.size()), "Both the map size should be same after move assignment." );
            return *this;
        }

        /// Set its left, right and parent node links after insertion of new element using copy or move.
        /// @param f_idx       Index of current node.
        /// @param f_otherMap  Set the nodes with those of f_otherMap after insertion.
        void setNodes(const index_type f_idx, const TFixedMapImpl &f_otherMap)
        {
            m_base.m_left[f_idx] = f_otherMap.left(f_idx);
            m_base.m_right[f_idx] = f_otherMap.right(f_idx);
            m_base.m_parent[f_idx] = f_otherMap.parent(f_idx);
            m_base.m_balance[f_idx] = static_cast<balance_type>(f_otherMap.balance(f_idx));
        }

        /// Set balance and root node after insertion of new element using copy or move.
        /// @param f_otherMap  Set the nodes with those of f_otherMap after insertion.
        void setRootAndNext(const TFixedMapImpl &f_otherMap)
        {
            m_base.m_nextFreeNode = f_otherMap.m_base.m_nextFreeNode;
            m_base.m_root = f_otherMap.m_base.m_root;
        }

        /// Destroy keys and values in the map.
        static void destruct(true_t)
        {
            // Intentionally left blank.
        }

        /// Destroy keys and values in the map.
        void destruct(false_t)
        {
            for( index_type idx=0 ; idx<static_cast<index_type>(size()) ; ++idx )
            {
                key_type& l_key = key( idx );
                mapped_type& l_val = val( idx );
                l_key.~KeyType();
                l_val.~MappedType();
            }
        }

        /// Destructor.
        ~TFixedMapImpl()
        {
            clear();
        }

        /// Clear the map.
        void clear()
        {
            destruct(hasTrivialKeyValDTor_t());
            m_base.clear();
        }

        /// Check the map is empty or not.
        bool empty() const
        {
            return m_base.empty();
        }

        /// Check if map is full.
        bool isFull() const
        {
            return maxSize() == size();
        }

        /// Check if map is not yet full.
        bool notFull() const
        {
            return maxSize() != size();
        }

        /// Return size of the map.
        auto size() const -> size_type
        {
            return m_base.size();
        }

        /// Return Capacity of the map.
        static constexpr auto maxSize() -> size_type
        {
            return MaxSize::value;
        }

        /// Return root node of the map.
        auto root() const -> index_type
        {
            return m_base.m_root;
        }

        /// Return left node of the current index.
        auto left(const index_type f_idx) const -> index_type
        {
            return m_base.m_left[f_idx];
        }

        /// Return right node of the current index.
        auto right(const index_type f_idx) const -> index_type
        {
            return m_base.m_right[f_idx];
        }

        /// Return reference of the key element.
        auto key(const index_type f_idx) -> key_type&
        {
            return m_key[f_idx].getObj();
        }

        /// Return constant reference of the key element.
        auto key(const index_type f_idx) const -> const key_type&
        {
            return m_key[f_idx].getObj();
        }

        /// Return reference of the mapped element.
        auto val(const index_type f_idx) -> mapped_type&
        {
            return m_val[f_idx].getObj();
        }

        /// Return constant reference of the mapped element.
        auto val(const index_type f_idx) const -> const mapped_type&
        {
            return m_val[f_idx].getObj();
        }

        /// Return balance of the current index.
        auto balance(const index_type f_idx) const -> balance
        {
            return m_base.getBalance(f_idx);
        }

        /// Return parent node of the current index.
        auto parent(const index_type f_idx) const-> index_type
        {
            return m_base.m_parent[f_idx];
        }

        /// Return the mapped value of the current key.
        auto unsafeAt(const key_type& f_key) -> mapped_type&
        {
            index_type l_index = lookupIndex(f_key);
            // What happens if index is invalid? ---> We need TOptional or TExpected!
            VFC_REQUIRE2( isValidIdx(l_index), "key must be contained in map, but is not found");
            return val(l_index);
        }

        /// Return the constant mapped value of the current key.
        auto unsafeAt(const key_type& f_key) const -> const mapped_type&
        {
            index_type l_index = lookupIndex(f_key);
            // What happens if index is invalid? ---> We need TOptional or TExpected!
            VFC_REQUIRE2( isValidIdx(l_index), "key must be contained in map, but is not found");
            return val(l_index);
        }

        /// To check the valid index of the container.
        /// @param f_idx to check the valid index.
        /// @return true if f_idx is invalid, false otherwise.
        static bool isInvalidIdx(const index_type f_idx)
        {
            return Base::isInvalidIdx(f_idx);
        }

        /// To check the valid index of the container.
        /// @param f_idx to check the valid index.
        /// @return true if f_idx is valid, false otherwise.
        bool isValidIdx(const index_type f_idx) const
        {
            return m_base.isValidIdx(f_idx);
        }

        /// Lookup the index of a key.
        /// @param f_key Key to be looked up.
        /// @return Index of key in map or `-1` if not found.
        auto lookupIndex(const key_type& f_key) const -> index_type
        {
            index_type l_idx = m_base.m_root;

            // traverse map
            while( !isInvalidIdx(l_idx) )
            {
                // lookup current key.
                const key_type& l_key = key(l_idx);

                // left child
                if( f_key < l_key )
                {
                    l_idx = m_base.m_left[l_idx];
                }
                // right child
                else if( l_key < f_key )
                {
                    l_idx = m_base.m_right[l_idx];
                }
                else
                {
                    // key matches!
                    break;
                }
            }
            return l_idx;
        }

        /// Find and return the iterator to a key-value pair with key equivalent to f_key if present in the map.
        /// @param f_key Key to be looked up.
        /// @return Iterator to a key-value pair with key equivalent to f_key, or end() iterator.
        auto find(const key_type& f_key) -> iterator
        {
            index_type index = lookupIndex(f_key);
            if( !isInvalidIdx(index) )
            {
                iterator iter{index, this};
                return iter;
            }
            else
            {
                return end();
            }
        }

        /// Find and return the mapped value of the given key if present in the map.
        /// @param f_key Key to be looked up.
        /// @return const_iterator to a key-value pair with key equivalent to f_key, or end() iterator.
        auto find(const key_type& f_key) const -> const_iterator
        {
            index_type index = lookupIndex(f_key);
            if( !isInvalidIdx(index) )
            {
                const_iterator cIter{index, this};
                return cIter;
            }
            else
            {
                return end();
            }
        }

        /// Insert new key-value pairs from the list.
        /// @param f_args The key and value pair to insert using initializer list.
        /// If multiple elements in the list have keys that compare equivalent, first equivalent
        /// key in the list gets inserted.
        // qacpp-2008-R3: Size of argument unknown in template context.
        void insert(std::initializer_list<keyValPair> f_args) // PRQA S 2008 # R3
        {
            for( auto& it : f_args )
            {
                ignoreReturn(insertCopy(it.first(), it.second()));
            }
        }

        /// Find the index to insert the key and val. If key already matches it will not insert the key.
        /// @param f_key The key to insert in to the map.
        /// @return Return pair of index and bool. If the bool is true, returned index was newly inserted.
        ///          If the bool is false, the returned index marks the position where the key was found.
        auto insertOrFind(const key_type& f_key) -> indexBoolPair
        {
            index_type l_new = InvalidIndex::value;
            index_type l_idx = m_base.m_root;
            const key_type& insert_key = f_key;

            if( m_base.isInvalidIdx(l_idx) )
            {
                // Empty map. Initialize root.
                l_new = m_base.insert(l_idx);
                return {l_new, true};
            }
            LeftRight position = LeftRight::right;
            // Traverse map.
            while( true )
            {
                // lookup current key.
                const key_type &l_key = key(l_idx);
                // Left child.
                if( insert_key < l_key )
                {
                    // Insert an element if node empty.
                    if( isInvalidIdx(m_base.m_left[l_idx]) )
                    {
                        position = LeftRight::left;
                        break;
                    }
                    else
                    {
                        // Traverse left subtree.
                        l_idx = m_base.m_left[l_idx];
                    }
                }
                else if( insert_key > l_key )
                {
                    // Insert an element if node is empty.
                    if( isInvalidIdx(m_base.m_right[l_idx]) )
                    {
                        position = LeftRight::right;
                        break;
                    }
                    else
                    {
                        // Traverse right subtree.
                        l_idx = m_base.m_right[l_idx];
                    }
                }
                else
                {
                    // Key matches. We don't insert.
                    return {l_idx, false};
                }
            }
            VFC_REQUIRE2( (MaxSize::value > m_base.size()),
                    "The key is not in the map and there is no space for one more element." );
            // Initialize node. Only allocates a free node and does not insert the key.
            l_new = m_base.insert(l_idx, position);
            return {l_new, true};
        }

        /// Insert a new key using copy.
        /// @param f_key The key to insert in to the map if its not existing already.
        /// @param f_val The val to insert in to the map.
        /// @return A pair consisting of an iterator to the inserted element or to the element that prevented
        ///         insertion and a bool denoting whether the insertion took place,
        ///         if bool is false insertion have not taken place, otherwise key and value are inserted.
        auto insertCopy(const key_type& f_key, const mapped_type& f_val) -> iterBoolPair
        {
            index_type l_new = InvalidIndex::value;
            indexBoolPair indexBool = insertOrFind(f_key);

            if(indexBool.second() == false)
            {
                iterator iter{indexBool.first(), this};
                return {iter, false};
            }
            // Insert a new element.
            l_new = indexBool.first();
            VFC_ASSERT2( !isInvalidIdx(l_new), "Expected to insert a new element." );

            // Copying values.
            // Constructing the key.
            ::new( &key(l_new) ) key_type( f_key );
            // Constructing the value.
            ::new( &val(l_new) ) mapped_type( f_val );
            iterator iter{l_new, this};
            return {iter, true};
        }

        /// Insert a new key using move.
        /// @param f_key The key to insert in to the map if its not existing already.
        /// @param f_val The val to insert in to the map.
        /// @return A pair consisting of an iterator to the inserted element or to the element that prevented
        ///         insertion and a bool denoting whether the insertion took place,
        ///         if bool is false insertion have not taken place, otherwise key and value are inserted.
        auto insertMove(key_type&& f_key, mapped_type&& f_val) -> iterBoolPair
        {
            index_type l_new = InvalidIndex::value;
            indexBoolPair indexBool = insertOrFind(f_key);
            if(indexBool.second() == false)
            {
                iterator iter{indexBool.first(), this};
                return {iter, false};
            }
            // Inserted a new element
            l_new = indexBool.first();
            VFC_ASSERT2( !isInvalidIdx(l_new), "Expected to insert a new element." );

            // Moving values.
            // Constructing the key.
            ::new( &key(l_new) ) key_type( vfc::forward<key_type>(f_key) );
            // Constructing the value.
            ::new( &val(l_new) ) mapped_type( vfc::forward<mapped_type>(f_val) );

            iterator iter{l_new, this};
            return {iter, true};
        }

        /// Inserts the key-value pair from the given iterator range.
        /// @param first Key-mapped value pair to be inserted from first iterator.
        /// @param end Key-mapped value pair to be inserted upto the end iterator.
        // qacpp-2009-R2: Size of argument unknown in template context.
        template< typename IterType >
        void insert(IterType first, IterType end) // PRQA S 2009 # R2
        {
            for( auto it=first ; it!=end ; ++it )
            {
                ignoreReturn( insertCopy(it->first(), it->second()) );
            }
        }

        /// Inserts the key-value pair if container doesn't already contain an element with an
        /// equivalent key, otherwise assigns new mapped value to the corresponding key in the container.
        /// @param f_key The key should be inserted if its not present.
        /// @param f_val The mapped value should be constructed if corresponding key is not present else it will be
        ///              assigned to existing key.
        /// @return A pair consisting of an iterator to the inserted element or to the element that prevented
        ///         the insertion and a bool denoting whether the insertion took place,
        ///         if bool is false insertion have not taken place, otherwise key and value are inserted.
        auto insertOrAssign(const key_type& f_key, const mapped_type& f_val) -> iterBoolPair
        {
            auto pairIterBool = insertCopy(f_key, f_val);
            if( pairIterBool.second() )
            {
                return pairIterBool;
            }
            pairIterBool.first()->second() = f_val;
            return pairIterBool;
        }

        /// Swap last element with index. And destruct last node.
        /// @param f_idx Index of removed node.
        void moveElementAndDestructLast(const index_type f_idx)
        {
            const index_type l_last = m_base.m_nextFreeNode;
            key_type& l_key = key(l_last);
            mapped_type& l_val = val(l_last);
            // Move key and value of the last node.
            if( l_last != f_idx )
            {
                key(f_idx) = vfc::move(l_key);
                val(f_idx) = vfc::move(l_val);
            }
            // MappedType might have some kind of reference to KeyType, so destructing the MappedType first.
            l_val.~MappedType();
            l_key.~KeyType();
        }

        /// Remove node, destruct key and mapped values by index and reestablish tree balance.
        /// @warning This invalidates all key/value/index references.
        /// @param f_idx index to be removed.
        void remove(const index_type &f_idx)
        {
            VFC_REQUIRE2( isValidIdx(f_idx), "Index must be valid and within range" );
            if( m_base.isRoot(f_idx) )
            {
                m_base.removeRoot();
            }
            else
            {
                auto parent = m_base.m_parent[f_idx];
                if( m_base.isLeftChild(f_idx) )
                {
                    m_base.removeLeftNode(parent);
                }
                else
                {
                    VFC_ASSERT2( m_base.isRightChild(f_idx), "Node must be right node");
                    m_base.removeRightNode(parent);
                }
            }

            // clean up memory
            moveElementAndDestructLast(f_idx);
        }

        /// Erase key-value pair.
        /// @warning Iterators are invalidated after element is erased from the map.
        /// @param f_itr Position to be removed.
        /// @return Iterator following the last removed element.
        auto erase(iterator &f_itr) -> iterator
        {
            VFC_REQUIRE2( f_itr!=end(), "iterator to be erased must not be the invalid iterator" );
            key_type key = f_itr->first();
            iterator successorIt = f_itr;
            // Increment iterator to next element and erase the current element.
            ++successorIt;

            // Can not return incremented iterator as it will be invalid after removing the asked key.
            // Store the key if incremented iterator is not end iterator.
            if( !isInvalidIdx(successorIt.m_index) )
            {
                key = successorIt->first();
            }
            // Remove the asked key.
            remove(lookupIndex(f_itr->first()));

            // Incremented iterator is not the end iterator.
            if( !isInvalidIdx(successorIt.m_index) )
            {
                // Return the respective iterator of the incremented iterator's key.
                return find(key);
            }
            return end();
        }

        /// Erase the key-value pairs from the given iterator range.
        /// @param f_firstItr Key-mapped value pair to be erased from first iterator.
        /// @param f_endIter Key-mapped value pair to be erased upto the end iterator.
        /// @return Iterator following the last removed element.
        // qacpp-2008-R3: Size of argument unknown in template context.
        // qacpp-2009-R2: Size of argument unknown in template context.
        auto erase(iterator f_firstItr, iterator f_endIter) -> iterator // PRQA S 2008 # R3 // PRQA S 2009 # R2
        {
            if( f_firstItr != f_endIter )
            {
                // partial erase
                auto lastIter = f_endIter;
                --lastIter;
                key_type last_key = lastIter->first();
                key_type key = f_firstItr->first();
                auto keyToDeletePos = f_firstItr;
                while( key <= last_key )
                {
                    key_type keyToDelete = key;
                    auto it = keyToDeletePos;
                    ++it;
                    if( !isInvalidIdx(it.m_index) )
                    {
                        key = it->first();
                    }
                    remove(lookupIndex(keyToDelete));
                    keyToDeletePos = find(key);
                    if( isInvalidIdx(keyToDeletePos.m_index) )
                    {
                        break;
                    }
                }
                return keyToDeletePos;
            }
            return f_endIter;
        }

        /// Ungroup key and value from the pair and construct new element avoiding unnecessary copy or move operations,
        /// If container doesn't already contain an element with an equivalent key.
        /// @param f_pair key and value pair.
        /// @return A pair consisting of an iterator to the constructed element or to the element that prevented
        ///         the insertion and a bool denoting whether the insertion took place,
        ///         if bool is false insertion have not taken place, otherwise key and value are inserted.
        // qacpp-2023-R4: Overload of forwarding-reference taking function is intended.
        template< typename KeyValPairType >
        auto emplace(KeyValPairType&& f_pair) -> iterBoolPair // PRQA S 2023 # R4
        {
            auto idxBoolPair = insertOrFind(f_pair.first());
            auto index = idxBoolPair.first();
            iterator iter{index, this};
            iterBoolPair ret{iter, false};
            if( idxBoolPair.second() )
            {
                // Insert a new element.
                VFC_ASSERT2( !isInvalidIdx(index), "Expected to insert a new element." );
                ignoreReturn( new(&key(index)) KeyType(vfc::forward<KeyType>(f_pair.first())) );
                ignoreReturn( new(&val(index)) MappedType(vfc::forward<MappedType>(f_pair.second())) );
                iterator iterPair{index, this};
                iterBoolPair retPair{iterPair, true};
                return retPair;
            }
            return ret;
        }

        /// Construct new elements avoiding unnecessary copy or move operations,
        /// If container doesn't already contain an element with an equivalent key.
        /// @param f_key key to be constructed.
        /// @param f_val value to be constructed.
        /// @return A pair consisting of an iterator to the constructed element or to the element that prevented
        ///         the insertion and a bool denoting whether the insertion took place,
        ///         if bool is false insertion have not taken place, otherwise key and value are inserted.
        // qacpp-2023-R4: Overload of forwarding-reference taking function is intended.
        template< typename TKeyType, typename TMappedType >
        auto emplace(TKeyType&& f_key, TMappedType&& f_val) -> iterBoolPair // PRQA S 2023 # R4
        {
            auto idxBoolPair = insertOrFind(f_key);
            auto index = idxBoolPair.first();
            iterator iter{index, this};
            iterBoolPair ret{iter, false};
            if( idxBoolPair.second() )
            {
                // Insert a new element.
                VFC_ASSERT2( !isInvalidIdx(index), "Expected to insert a new element." );
                ignoreReturn( new(&key(index)) KeyType(vfc::forward<TKeyType>(f_key)) );
                ignoreReturn( new(&val(index)) MappedType(vfc::forward<TMappedType>(f_val)) );
                iterator iterPair{index, this};
                iterBoolPair retPair{iterPair, true};
                return retPair;
            }
            return ret;
        }

        /// Return equal range of the given key in the container.
        /// @param f_key The key used to find equal range of the key in the map.
        /// @return A pair of iterators where first element is not less than the key and
        ///         second element is first element greater than the key.
        ///         Lookup index cannot be used directly here as it returns end() when key is not contained.
        ///         equalRange will only return a range which contains at most one element as the keys are unique.
        auto equalRange(const key_type &f_key) -> iterPair
        {
            index_type index = m_base.m_root;
            iterator iter = end();
            while( !isInvalidIdx(index) )
            {
                // lookup current key.
                key_type& currentKey = key(index);

                // left child
                if( f_key < currentKey )
                {
                    key_type& upperKey = currentKey;
                    index = m_base.m_left[index];
                    if( isInvalidIdx(index) )
                    {
                        iter = find(upperKey);
                        continue;
                    }
                }
                // right child
                else if( currentKey < f_key )
                {
                    key_type& lowerKey = currentKey;
                    index = m_base.m_right[index];
                    if( isInvalidIdx(index) )
                    {
                        iter = find(lowerKey);
                        ++iter;
                        break;
                    }
                }
                else
                {
                    // key matches!
                    iterator iter1{index, this};
                    auto iter2 = iter1;
                    ++iter1;
                    return iterPair(iter2,iter1);
                }
            }
            return iterPair(iter,iter);
        }

        /// Return equal range of the given key in the container.
        /// @param f_key The key used to find equal range of the key in the map.
        /// @return A pair of const_iterators where first element is not less than the key and
        ///         second element is first element greater than the key.
        ///         Lookup index cannot be used directly here as it returns end() when key is not contained.
        ///         equalRange will only return a range which contains at most one element as the keys are unique.
        auto equalRange(const key_type &f_key) const -> const_iterPair
        {
            index_type index = m_base.m_root;
            const_iterator constIter = end();
            while( !isInvalidIdx(index) )
            {
                // lookup current key.
                const key_type& currentKey = key(index);

                // left child
                if( f_key < currentKey )
                {
                    const key_type& upperKey = currentKey;
                    index = m_base.m_left[index];
                    if( isInvalidIdx(index) )
                    {
                        constIter = find(upperKey);
                        continue;
                    }
                }
                // right child
                else if( currentKey < f_key )
                {
                    const key_type& lowerKey = currentKey;
                    index = m_base.m_right[index];
                    if( isInvalidIdx(index) )
                    {
                        constIter = find(lowerKey);
                        ++constIter;
                        break;
                    }
                }
                else
                {
                    // key matches!
                    const_iterator constIter1{index, this};
                    auto constIter2 = constIter1;
                    ++constIter1;
                    return const_iterPair(constIter2,constIter1);
                }
            }
            return const_iterPair(constIter, constIter);
        }

        /// Return upper bound of the given key in the container.
        /// @param f_key The key used to find upper bound of the key in the map.
        /// @return iterator that is first element greater than the key.
        /// Lookup index cannot be used directly here as it returns end() when key is not contained.
        auto upperBound(const key_type &f_key) -> iterator
        {
            index_type index = m_base.m_root;
            iterator iter = end();
            while( !isInvalidIdx(index) )
            {
                // lookup current key.
                key_type& currentKey = key(index);

                // left child
                if( f_key < currentKey )
                {
                    key_type& upperKey = currentKey;
                    index = m_base.m_left[index];
                    if( isInvalidIdx(index) )
                    {
                        iter = find(upperKey);
                        continue;
                    }
                }
                // right child
                else if( currentKey < f_key )
                {
                    key_type& lowerKey = currentKey;
                    index = m_base.m_right[index];
                    if( isInvalidIdx(index) )
                    {
                        iter = find(lowerKey);
                        ++iter;
                        break;
                    }
                }
                else
                {
                    // key matches!
                    iterator iter1{index, this};
                    ++iter1;
                    return iter1;
                }
            }
            return iter;
        }

        /// Return upper bound of the given key in the container.
        /// @param f_key The key used to find upper bound of the key in the map.
        /// @return const_iterator that is first element greater than the key.
        /// Lookup index cannot be used directly here as it returns end() when key is not contained.
        auto upperBound(const key_type &f_key) const -> const_iterator
        {
            index_type index = m_base.m_root;
            const_iterator cIter = end();
            while( !isInvalidIdx(index) )
            {
                // lookup current key.
                const key_type& currentKey = key(index);

                // left child
                if( f_key < currentKey )
                {
                    const key_type& upperKey = currentKey;
                    index = m_base.m_left[index];
                    if( isInvalidIdx(index) )
                    {
                        cIter = find(upperKey);
                        continue;
                    }
                }
                // right child
                else if( currentKey < f_key )
                {
                    const key_type& lowerKey = currentKey;
                    index = m_base.m_right[index];
                    if( isInvalidIdx(index) )
                    {
                        cIter = find(lowerKey);
                        ++cIter;
                        break;
                    }
                }
                else
                {
                    // key matches!
                    const_iterator cIter1{index, this};
                    ++cIter1;
                    return cIter1;
                }
            }
            return cIter;
        }

        /// Return lower bound of the given key in the container.
        /// @param f_key The key used to find lower bound of the key in the map.
        /// @return iterator that is not less than the key.
        /// Lookup index cannot be used directly here as it returns end() when key is not contained.
        auto lowerBound(const key_type &f_key) -> iterator
        {
            index_type index = m_base.m_root;
            iterator iter = end();
            while( !isInvalidIdx(index) )
            {
                // lookup current key.
                key_type& currentKey = key(index);

                // left child
                if( f_key < currentKey )
                {
                    key_type& upperKey = currentKey;
                    index = m_base.m_left[index];
                    if( isInvalidIdx(index) )
                    {
                        iter = find(upperKey);
                        continue;
                    }
                }
                // right child
                else if( currentKey < f_key )
                {
                    key_type& lowerKey = currentKey;
                    index = m_base.m_right[index];
                    if( isInvalidIdx(index) )
                    {
                        iter = find(lowerKey);
                        ++iter;
                        break;
                    }
                }
                else
                {
                    // key matches!
                    iterator iter1{index, this};
                    return iter1;
                }
            }
            return iter;
        }

        /// Return lower bound of the given key in the container.
        /// @param f_key The key used to find lower bound of the key in the map.
        /// @return const_iterator that is not less than the key.
        /// Lookup index cannot be used directly here as it returns end() when key is not contained.
        auto lowerBound(const key_type &f_key) const -> const_iterator
        {
            index_type index = m_base.m_root;
            const_iterator cIter = end();
            while( !isInvalidIdx(index) )
            {
                // lookup current key and node balance
                const key_type& currentKey = key(index);

                // left child
                if( f_key < currentKey )
                {
                    const key_type& upperKey = currentKey;
                    index = m_base.m_left[index];
                    if( isInvalidIdx(index) )
                    {
                        cIter = find(upperKey);
                        continue;
                    }
                }
                // right child
                else if( currentKey < f_key )
                {
                    const key_type& lowerKey = currentKey;
                    index = m_base.m_right[index];
                    if( isInvalidIdx(index) )
                    {
                        cIter = find(lowerKey);
                        ++cIter;
                        break;
                    }
                }
                else
                {
                    // key matches!
                    const_iterator cIter1{index, this};
                    return cIter1;
                }
            }
            return cIter;
        }

        /// Returns the index of the left most/smallest value node of the container.
        auto getLeftMostNode() const -> index_type
        {
            if( size() == 0 )
            {
                return InvalidIndex::value;
            }
            index_type l_idx = m_base.m_root;
            while( !isInvalidIdx(m_base.m_left[l_idx]) )
            {
                l_idx = m_base.m_left[l_idx];
            }
            VFC_ASSERT2( isValidIdx(l_idx), "left most index must be the valid and smallest key node" );
            return l_idx;
        }

        /// Fixedmap Iterators functions.
        /// Return constant_iterator pointing to first element of the fixed map.
        /// Iterators are not constant time.
        auto begin() const -> const_iterator
        {
            index_type l_idx = getLeftMostNode();
            return const_iterator(l_idx, this);
        }

        /// Return iterator pointing to first element of the fixed map.
        /// Iterators are not constant time.
        auto begin() -> iterator
        {
            index_type l_idx = getLeftMostNode();
            return iterator(l_idx, this);
        }

        /// Return const_iterator pointing to the element following last element in the fixed map.
        auto end() const -> const_iterator
        {
            return const_iterator(InvalidIndex::value,this);
        }

        /// Return iterator pointing to the element following last element in the fixed map.
        auto end() -> iterator
        {
            return iterator(InvalidIndex::value,this);
        }

        /// Returns reverse_iterator to the first element of the reversed map.
        /// Iterators are not constant time.
        auto rbegin() -> reverse_iterator
        {
            if(size() == 0)
            {
                return rend();
            }
            auto iter = end();
            --iter;
            index_type l_idx = lookupIndex(iter->first());
            return reverse_iterator(l_idx,this);
        }

        /// Returns const_reverse_iterator to the first element of the reversed map.
        /// Iterators are not constant time.
        auto rbegin() const -> const_reverse_iterator
        {
            if(size() == 0)
            {
                return rend();
            }
            auto iter = end();
            --iter;
            index_type l_idx = lookupIndex(iter->first());
            return const_reverse_iterator(l_idx,this);
        }

        /// Returns a reverse_iterator to the element following the last element of the reversed map.
        auto rend() -> reverse_iterator
        {
            return reverse_iterator(InvalidIndex::value, this);
        }

        /// Returns a const_reverse_iterator to the element following the last element of the reversed map.
        auto rend() const -> const_reverse_iterator
        {
            return const_reverse_iterator(InvalidIndex::value, this);
        }

        /// Increment iterator by one node.
        /// @param f_idx current index to be looked up.
        /// @return index of the next node.
        auto traverseTreeNext(index_type f_idx) const -> index_type
        {
            index_type l_idx = f_idx;
            if( isInvalidIdx(l_idx) )
            {
                return getLeftMostNode();
            }
            // For the node with no right child node.
            if( isInvalidIdx(m_base.m_right[l_idx]) )
            {
                if( m_base.isLeftChild(l_idx) )
                {
                    // If current node is left child node, immediate parent node will be the next big node.
                    return m_base.m_parent[l_idx];
                }
                else if( m_base.isRightChild(l_idx) )
                {
                    // If current node is right child node, traverse the tree until parent is bigger than
                    // the current node.
                    // Traverse the tree till parent is left child node and return parent of the left node.
                    while( !m_base.isLeftChild(l_idx) )
                    {
                        l_idx = m_base.m_parent[l_idx];
                        // Current node is root node.
                        if( isInvalidIdx(l_idx) )
                        {
                            return l_idx;
                        }
                    }
                    return m_base.m_parent[l_idx];
                }
                else
                {
                    // Only node or root with no right child node present in the container.
                    return InvalidIndex::value;
                }
            }
            // For the node with right child node.
            else
            {
                // Get the right node of the current node.
                // Traverse the tree to the left of the right node till node is -1.
                l_idx = m_base.m_right[l_idx];
                while( !isInvalidIdx(m_base.m_left[l_idx]) )
                {
                    l_idx = m_base.m_left[l_idx];
                }
            }
            return l_idx;
        }

        /// Decrement iterator by one node.
        /// @param f_idx current index to be looked up.
        /// @return index of the previous node.
        auto traverseTreePrevious(index_type f_idx) const -> index_type
        {
            index_type l_idx = f_idx;
            // If current node is end node, i.e. node succeeding the last element.(Invalid node)
            // Traverse the tree from the root node to the right most node.
            if( isInvalidIdx(f_idx) )
            {
                l_idx = root();
                while( !isInvalidIdx(m_base.m_right[l_idx]) )
                {
                    l_idx = m_base.m_right[l_idx];
                }
                return l_idx;
            }
            // For the node with no left child node.
            if( isInvalidIdx(m_base.m_left[l_idx]) )
            {
                if( m_base.isRightChild(l_idx) )
                {
                    // If the current node is right node, immediate parent node will be the previous node.
                    return m_base.m_parent[l_idx];
                }
                else if( m_base.isLeftChild(l_idx) )
                {
                    // If the current node is left node, traverse the tree until parent is lower than the current node.
                    // Traverse the tree till parent is right child node and return parent of the left node.
                    while( !m_base.isRightChild(l_idx) )
                    {
                        l_idx = m_base.m_parent[l_idx];
                        // Current node is root node.
                        if( isInvalidIdx(l_idx) )
                        {
                            return l_idx;
                        }
                    }
                    return m_base.m_parent[l_idx];
                }
                else
                {
                    // Only node or root with no left child node present in the container.
                    return InvalidIndex::value;
                }
            }
            // For the node with left child node.
            else
            {
                // Get the left node of the current node.
                // Traverse the tree to the right of the left node till node is -1.
                l_idx = m_base.m_left[l_idx];
                while( !isInvalidIdx(m_base.m_right[l_idx]) )
                {
                    l_idx = m_base.m_right[l_idx];
                }
            }
            return l_idx;
        }

        Base                    m_base;

        template<class Type>
        using Storage = TCArray<Type, CapacityValue>;

        using key_storage_type = TCArray<TObjectStorage<key_type>, CapacityValue>;
        key_storage_type    m_key;       //< For key type storage
        using val_storage_type = TCArray<TObjectStorage<mapped_type>, CapacityValue>;
        val_storage_type    m_val;       //< For val type storage
    }; // struct TFixedMapImpl closed

    //===============================================================================================================
    // TConstMapIteratorBase
    //---------------------------------------------------------------------------------------------------------------
    /// TConstMapIteratorBase provides a bidirectional iterator that can read a const element in a balanced map.
    /// The standard reverse_iterator approach is not compatible with TFixedMapImpl.
    /// Therefore, all functionality has to be explicitly implemented.
    /// So base class is to avoid function redefinition in classes TConstMapIterator and TConstMapReverseIterator.
    ///
    /// @tparam KeyType          Data type of keys to be stored
    /// @tparam MappedType       Data type of values to be stored
    /// @tparam CapacityValue    Capacity of the map
    /// @ingroup:                vfc_containers
    //===============================================================================================================
    template< class KeyType, class MappedType, vfc::int32_t CapacityValue >
    class TConstMapIteratorBase
    {
        using self_type = TConstMapIteratorBase;
        using impl = TFixedMapImpl< KeyType, MappedType, CapacityValue >;
        using index_type = typename impl::index_type;
        using key_type = KeyType;
        using mapped_type = MappedType;

    public:
        // TFixedMap provides constant iterator that points to the pair of key and mapped value in separate storage,
        // unlike standard constant iterator that points to the key-value pair.
        using value_type = vfc::TPair< const key_type&, const mapped_type& >;
        using pointer = const value_type*;
        using reference = const value_type&;
        using difference_type = ptrdiff_t;
        using iterator_category = vfc::bidirectional_iterator_tag;

        /// Default constructor.
        TConstMapIteratorBase() = delete;

        /// Destructor.
        ~TConstMapIteratorBase() = default;

        /// Copy constructor.
        TConstMapIteratorBase(const TConstMapIteratorBase& f_iter) = default;

        /// Arrow operator, returns const pointer to the object.
        /// @return const pointer to the object.
        auto operator->() const -> pointer
        {
            VFC_REQUIRE2( !m_map_p->isInvalidIdx(m_index), "No dereferencing of invalid iterators." );
            VFC_ASSERT2( m_map_p != nullptr, "m_map_p not null by construction" );
            VFC_ASSERT2( m_index < static_cast<vfc::int32_t>(m_map_p->size()), "Index cannot be out of range." );
            return &(m_keyValPair.getObj());
        }

        /// Dereference operator, returns const reference to the current object.
        /// @return const reference to the current object.
        auto operator*() const -> reference
        {
            return *(this->operator->());
        }

    protected:
        /// Assignment operator, return reference to current object.
        /// @param f_iter values to be filled for map - index, map pointer.
        /// @return const reference to current object.
        // qacpp-4073-R1: It is not possible to 'default' ('=default'),
        // remove or delete ('=delete') the assignment operator.
        // No harm with self-assignment.
        TConstMapIteratorBase& operator=(const TConstMapIteratorBase& f_iter) // PRQA S 4073 # R1
        {
            m_index = f_iter.m_index;
            m_map_p = f_iter.m_map_p;
            updateCache();
            return *this;
        }

    private:
        template<typename TKeyType, typename TMappedType, vfc::int32_t TCapacityValue>
        friend bool operator==(const TConstMapIterator<TKeyType, TMappedType, TCapacityValue>&,
                                const TConstMapIterator<TKeyType, TMappedType, TCapacityValue>&);

        template<typename TKeyType, typename TMappedType, vfc::int32_t TCapacityValue>
        friend bool operator==(const TConstMapIterator<TKeyType, TMappedType, TCapacityValue>&,
                                const TMapIterator<TKeyType, TMappedType, TCapacityValue>&);

        template<typename TKeyType, typename TMappedType, vfc::int32_t TCapacityValue>
        friend bool operator==(const TMapIterator<TKeyType, TMappedType, TCapacityValue>&,
                                const TConstMapIterator<TKeyType, TMappedType, TCapacityValue>&);

        template<typename TKeyType, typename TMappedType, vfc::int32_t TCapacityValue>
        friend bool operator==(const TConstMapReverseIterator<TKeyType, TMappedType, TCapacityValue>&,
                                const TConstMapReverseIterator<TKeyType, TMappedType, TCapacityValue>&);

        template<typename TKeyType, typename TMappedType, vfc::int32_t TCapacityValue>
        friend bool operator==(const TConstMapReverseIterator<TKeyType, TMappedType, TCapacityValue>&,
                                const TMapReverseIterator<TKeyType, TMappedType, TCapacityValue>&);

        template<typename TKeyType, typename TMappedType, vfc::int32_t TCapacityValue>
        friend bool operator==(const TMapReverseIterator<TKeyType, TMappedType, TCapacityValue>&,
                                const TConstMapReverseIterator<TKeyType, TMappedType, TCapacityValue>&);

    protected:
        /// Constructing key and mapped value.
        void updateCache()
        {
            if( !m_map_p->isInvalidIdx(m_index) )
            {
                ignoreReturn( ::new( &m_keyValPair.getObj() )
                    value_type( m_map_p->key(m_index), m_map_p->val(m_index) ) );
            }
        }

        /// Parameterised constructor.
        /// @param f_index index and f_mapimpl_p pointer to TFixedMap map.
        TConstMapIteratorBase(index_type f_index, const impl* f_mapimpl_p)
            :m_index{f_index}
            ,m_map_p{f_mapimpl_p}
            ,m_keyValPair{}
        {
            updateCache();
        }
        index_type                  m_index;        //< Container storing index.
        const impl*                 m_map_p;        //< Const pointer of type TFixedMapImpl.
        TObjectStorage<value_type>  m_keyValPair;   //< Container storing key and mapped value pair.
    }; // class TConstMapIteratorBase closed.

    /// TConstMapIterator inherits the properties from TConstMapIteratorBase, and provides a bidirectional
    /// iterator that can read a const element in a balanced map.
    /// @tparam KeyType          Data type of keys to be stored
    /// @tparam MappedType       Data type of values to be stored
    /// @tparam CapacityValue    Capacity of the map
    template< class KeyType, class MappedType, vfc::int32_t CapacityValue >
    class TConstMapIterator : public TConstMapIteratorBase<KeyType, MappedType, CapacityValue>
    {
        using base_type = TConstMapIteratorBase< KeyType, MappedType, CapacityValue >;
        using self_type = TConstMapIterator;
        using impl = TFixedMapImpl< KeyType, MappedType, CapacityValue >;
        using index_type = typename impl::index_type;

    public:
        /// Default constructor.
        TConstMapIterator() = delete;

        /// Destructor.
        ~TConstMapIterator() = default;

        /// Copy constructor.
        /// @param f_iter values to be filled for map - index, map pointer.
        TConstMapIterator(const TConstMapIterator& f_iter) : base_type{f_iter.m_index, f_iter.m_map_p}
        {
            // Intentionally left blank.
        }

        /// Assignment operator, return reference to current object.
        /// @param f_iter values to be filled for map - index, map pointer.
        /// @return reference to current object.
        TConstMapIterator& operator=(const TConstMapIterator& f_iter)
        {
            if( this != &f_iter )
            {
                this->TConstMapIteratorBase< KeyType, MappedType, CapacityValue >::operator=(f_iter);
            }
            return *this;
        }

        /// Prefix increment operator.
        /// @return reference to the object.
        auto operator++() -> self_type&
        {
            VFC_ASSERT2( this->m_index != this->m_map_p->end().m_index,
                "To increment an iterator, iterator must not point to the last node." );
            this->m_index = this->m_map_p->traverseTreeNext(this->m_index);
            this->updateCache();
            return *this;
        }

        /// Postfix increment operator.
        /// @return a copy of the iterator that has not been incremented.
        auto operator++(vfc::int32_t) -> self_type
        {
            const auto temp = *this;
            ++*this;
            return temp;
        }

        /// Prefix decrement operator.
        /// @return reference to the object.
        auto operator--() -> self_type&
        {
            VFC_REQUIRE2( this->m_index != this->m_map_p->begin().m_index,
                "To decrement an iterator, iterator must not point to the first node." );
            this->m_index = this->m_map_p->traverseTreePrevious(this->m_index);
            this->updateCache();
            return *this;
        }

        /// Postfix decrement operator.
        /// @return a copy of the iterator that has not been decremented.
        auto operator--(vfc::int32_t) -> self_type
        {
            const auto temp = *this;
            --*this;
            return temp;
        }

    private:
        /// @brief `TFixedMapImpl` can access private members of TConstMapIterator.
        // qacpp-2107-R2: Friend Declaration needed for limited, specific access to members.
        friend vfc::intern::TFixedMapImpl<KeyType, MappedType, CapacityValue>; // PRQA S 2107 # R2

        /// Parameterised constructor.
        /// @param f_index index and f_mapimpl_p pointer to TFixedMap map.
        TConstMapIterator(index_type f_index,const impl* f_mapimpl_p):base_type{f_index, f_mapimpl_p}
        {
            // Intentionally left blank.
        }
    }; // class TConstMapIterator closed.

    /// TConstMapReverseIterator inherits the properties from TConstMapIteratorBase, and provides a bidirectional
    /// reverse_iterator that can read a const element in a balanced map.
    /// @tparam KeyType          Data type of keys to be stored
    /// @tparam MappedType       Data type of values to be stored
    /// @tparam CapacityValue    Capacity of the map
    template< class KeyType, class MappedType, vfc::int32_t CapacityValue >
    class TConstMapReverseIterator : public TConstMapIteratorBase<KeyType, MappedType, CapacityValue>
    {
        using base_type = TConstMapIteratorBase< KeyType, MappedType, CapacityValue >;
        using self_type = TConstMapReverseIterator;
        using impl = TFixedMapImpl< KeyType, MappedType, CapacityValue >;
        using index_type = typename impl::index_type;
    public:
        /// Default constructor.
        TConstMapReverseIterator() = delete;

        /// Destructor.
        ~TConstMapReverseIterator() = default;

        /// Copy constructor.
        /// @param f_iter values to be filled for map - index, map pointer.
        TConstMapReverseIterator(const TConstMapReverseIterator& f_iter) : base_type{f_iter.m_index, f_iter.m_map_p}
        {
            // Intentionally left blank.
        }

        /// Assignment operator, return reference to current object.
        /// @param f_iter values to be filled for map - index, map pointer.
        /// @return reference to current object.
        TConstMapReverseIterator& operator=(const TConstMapReverseIterator& f_iter)
        {
            if( this != &f_iter )
            {
                this->TConstMapIteratorBase< KeyType, MappedType, CapacityValue >::operator=(f_iter);
            }
            return *this;
        }

        /// Prefix increment operator.
        /// @return reference to the object.
        auto operator++() -> self_type&
        {
            VFC_ASSERT2( this->m_index != this->m_map_p->rend().m_index,
                "To increment an iterator, iterator must not point to the last node." );
            this->m_index = this->m_map_p->traverseTreePrevious(this->m_index);
            this->updateCache();
            return *this;
        }

        /// Postfix increment operator.
        /// @return a copy of the iterator that has not been incremented.
        auto operator++(vfc::int32_t) -> self_type
        {
            const auto temp = *this;
            ++*this;
            return temp;
        }

        /// Prefix decrement operator.
        /// @return reference to the object.
        auto operator--() -> self_type&
        {
            VFC_REQUIRE2( this->m_index != this->m_map_p->rbegin().m_index,
                "To decrement an iterator, iterator must not point to the first node." );
            this->m_index = this->m_map_p->traverseTreeNext(this->m_index);
            this->updateCache();
            return *this;
        }

        /// Postfix decrement operator.
        /// @return a copy of the iterator that has not been decremented.
        auto operator--(vfc::int32_t) -> self_type
        {
            const auto temp = *this;
            --*this;
            return temp;
        }

    private:
        /// @brief `TFixedMapImpl` can access private members of TConstMapReverseIterator.
        // qacpp-2107-R2: Friend Declaration needed for limited, specific access to members.
        friend vfc::intern::TFixedMapImpl<KeyType, MappedType, CapacityValue>; // PRQA S 2107 # R2

        /// Parameterised constructor.
        /// @param f_index index and f_mapimpl_p pointer to TFixedMap map.
        TConstMapReverseIterator(index_type f_index, const impl* f_mapimpl_p):base_type{f_index, f_mapimpl_p}
        {
            // Intentionally left blank.
        }
    }; // class TConstMapReverseIterator closed.

    //===========================================================================================================
    // TMapIteratorBase
    //-----------------------------------------------------------------------------------------------------------
    /// TMapIteratorBase provides a bidirectional iterator that can read or modify any element in a balanced map.
    /// The standard reverse_iterator approach is not compatible with TFixedMapImpl.
    /// Therefore, all functionality has to be explicitly implemented.
    /// So base class is to avoid function redefinition in classes TMapIterator and TMapReverseIterator.
    ///
    /// @tparam KeyType          Data type of keys to be stored
    /// @tparam MappedType       Data type of values to be stored
    /// @tparam CapacityValue    Capacity of the map
    /// @ingroup:                vfc_containers
    //============================================================================================================
    template< class KeyType, class MappedType, vfc::int32_t CapacityValue >
    class TMapIteratorBase
    {
        using self_type = TMapIteratorBase;
        using impl = TFixedMapImpl< KeyType, MappedType, CapacityValue >;
        using index_type = typename impl::index_type;
        using key_type = KeyType;
        using mapped_type = MappedType;

    public:
        // TFixedMap provides iterator that points to the pair of key and mapped value in separate storage,
        // unlike standard iterator that points to the key-value pair.
        using value_type = vfc::TPair<const key_type&, mapped_type&>;
        using pointer = value_type*;
        using reference = value_type&;
        using difference_type = ptrdiff_t;
        using iterator_category = vfc::bidirectional_iterator_tag;

        /// Default constructor.
        TMapIteratorBase() = delete;

        /// Destructor.
        ~TMapIteratorBase() = default;

        /// Copy constructor.
        TMapIteratorBase(const TMapIteratorBase& f_iter) = default;

        /// Arrow operator, returns pointer to the object.
        /// @return pointer to the object.
        auto operator->() -> pointer
        {
            VFC_REQUIRE2( !m_map_p->isInvalidIdx(m_index), "No dereferencing of invalid iterators." );
            VFC_ASSERT2( m_map_p != nullptr, "m_map_p not null by construction." );
            VFC_ASSERT2( m_index < static_cast<vfc::int32_t>(m_map_p->size()), "Index cannot be out of range." );
            return &(m_keyValPair.getObj());
        }

        /// Dereference operator, returns reference to the current object.
        /// @return reference to the current object.
        auto operator*() -> reference
        {
            return *(this->operator->());
        }

    protected:
        /// Assignment operator, return reference to current object.
        /// @param f_iter values to be filled for map - index, map pointer.
        /// @return reference to current object.
        // qacpp-4073-R1: It is not possible to 'default' ('=default'),
        // remove or delete ('=delete') the assignment operator.
        // No harm with self-assignment.
        TMapIteratorBase& operator=(TMapIteratorBase const& f_iter) // PRQA S 4073 # R1
        {
            m_index = f_iter.m_index;
            m_map_p = f_iter.m_map_p;
            updateCache();
            return *this;
        }
    private:
        template<typename TKeyType, typename TMappedType, vfc::int32_t TCapacityValue>
        friend bool operator==(const TMapIterator<TKeyType, TMappedType, TCapacityValue>&,
                                const TMapIterator<TKeyType, TMappedType, TCapacityValue>&);

        template<typename TKeyType, typename TMappedType, vfc::int32_t TCapacityValue>
        friend bool operator==(const TConstMapIterator<TKeyType, TMappedType, TCapacityValue>&,
                                const TMapIterator<TKeyType, TMappedType, TCapacityValue>&);

        template<typename TKeyType, typename TMappedType, vfc::int32_t TCapacityValue>
        friend bool operator==(const TMapIterator<TKeyType, TMappedType, TCapacityValue>&,
                                const TConstMapIterator<TKeyType, TMappedType, TCapacityValue>&);

        template<typename TKeyType, typename TMappedType, vfc::int32_t TCapacityValue>
        friend bool operator==(const TMapReverseIterator<TKeyType, TMappedType, TCapacityValue>&,
                                const TMapReverseIterator<TKeyType, TMappedType, TCapacityValue>&);

        template<typename TKeyType, typename TMappedType, vfc::int32_t TCapacityValue>
        friend bool operator==(const TConstMapReverseIterator<TKeyType, TMappedType, TCapacityValue>&,
                                const TMapReverseIterator<TKeyType, TMappedType, TCapacityValue>&);

        template<typename TKeyType, typename TMappedType, vfc::int32_t TCapacityValue>
        friend bool operator==(const TMapReverseIterator<TKeyType, TMappedType, TCapacityValue>&,
                                const TConstMapReverseIterator<TKeyType, TMappedType, TCapacityValue>&);

    protected:
        /// Constructing key and mapped value.
        void updateCache()
        {
            if( !m_map_p->isInvalidIdx(m_index) )
            {
                ignoreReturn( ::new( &m_keyValPair.getObj() )
                    value_type( m_map_p->key(m_index), m_map_p->val(m_index) ) );
            }
        }

        /// Parameterized constructor.
        /// @param f_index index and f_mapimpl_p pointer to TFixedMap map.
        TMapIteratorBase(index_type f_index, impl* f_mapimpl_p)
            :m_index{f_index}
            ,m_map_p{f_mapimpl_p}
            ,m_keyValPair{}
        {
            updateCache();
        }

        index_type                  m_index;        //< Container storing index.
        impl*                       m_map_p;        //< Pointer of type TFixedMapImpl.
        TObjectStorage<value_type>  m_keyValPair;   //< Container storing key and mapped value pair.
    }; // class TMapIteratorBase closed.

    /// TMapIterator inherits the properties from TMapIteratorBase, and provides a bidirectional
    /// iterator that can read or modify any element in a balanced map.
    /// @tparam KeyType          Data type of keys to be stored
    /// @tparam MappedType       Data type of values to be stored
    /// @tparam CapacityValue    Capacity of the map
    template< class KeyType, class MappedType, vfc::int32_t CapacityValue >
    class TMapIterator : public TMapIteratorBase<KeyType, MappedType, CapacityValue>
    {
        using base_type = TMapIteratorBase< KeyType, MappedType, CapacityValue >;
        using self_type = TMapIterator;
        using impl = TFixedMapImpl< KeyType, MappedType, CapacityValue >;
        using index_type = typename impl::index_type;

    public:
        /// Default constructor.
        TMapIterator() = delete;

        /// Destructor.
        ~TMapIterator() = default;

        /// Copy constructor.
        /// @param f_iter values to be filled for map - index, map pointer.
        TMapIterator(const TMapIterator& f_iter) : base_type{f_iter.m_index, f_iter.m_map_p}
        {
            // Intentionally left blank.
        }

        /// Assignment operator, return reference to current object.
        /// @param f_iter values to be filled for map - index, map pointer.
        /// @return reference to current object.
        TMapIterator& operator=(const TMapIterator& f_iter)
        {
            if( this != &f_iter )
            {
                this->TMapIteratorBase< KeyType, MappedType, CapacityValue >::operator=(f_iter);
            }
            return *this;
        }

        /// Prefix increment operator.
        /// @return reference to the object.
        auto operator++() -> self_type&
       {
            VFC_ASSERT2( this->m_index != this->m_map_p->end().m_index,
                "To increment an iterator, iterator must not point to the last node." );
            this->m_index = this->m_map_p->traverseTreeNext(this->m_index);
            this->updateCache();
            return *this;
        }

        /// Postfix increment operator.
        /// @return a copy of the iterator that has not been incremented.
        auto operator++(vfc::int32_t) -> self_type
        {
            const auto temp = *this;
            ++*this;
            return temp;
        }

        /// Prefix decrement operator.
        /// @return reference to the object.
        auto operator--() -> self_type&
        {
            VFC_REQUIRE2( this->m_index != this->m_map_p->begin().m_index,
                "To decrement an iterator, iterator must not point to the first node." );
            this->m_index = this->m_map_p->traverseTreePrevious(this->m_index);
            this->updateCache();
            return *this;
        }

        /// Postfix decrement operator.
        /// @return a copy of the iterator that has not been decremented.
        auto operator--(vfc::int32_t) -> self_type
        {
            const auto temp = *this;
            --*this;
            return temp;
        }

    private:
        /// @brief `TFixedMapImpl` can access private members of TMapIterator.
        // qacpp-2107-R2: Friend Declaration needed for limited, specific access to members.
        friend vfc::intern::TFixedMapImpl<KeyType, MappedType, CapacityValue>; // PRQA S 2107 # R2

        /// Parameterised constructor.
        /// @param f_index index and f_mapimpl_p pointer to TFixedMap map.
        TMapIterator(index_type f_index, impl* f_mapimpl_p) : base_type{f_index, f_mapimpl_p}
        {
            // Intentionally left blank.
        }
    }; // class TMapIterator closed.

    /// TMapReverseIterator inherits the properties from TMapIteratorBase, and provides a bidirectional
    /// reverse_iterator that can read or modify any element in a balanced map.
    /// @tparam KeyType          Data type of keys to be stored
    /// @tparam MappedType       Data type of values to be stored
    /// @tparam CapacityValue    Capacity of the map
    template< class KeyType, class MappedType, vfc::int32_t CapacityValue >
    class TMapReverseIterator : public TMapIteratorBase<KeyType, MappedType, CapacityValue>
    {
        using base_type = TMapIteratorBase< KeyType, MappedType, CapacityValue >;
        using self_type = TMapReverseIterator;
        using impl = TFixedMapImpl< KeyType, MappedType, CapacityValue >;
        using index_type = typename impl::index_type;

    public:
        /// Default constructor.
        TMapReverseIterator() = delete;

        /// Destructor.
        ~TMapReverseIterator() = default;

        /// Copy constructor.
        /// @param f_iter values to be filled for map - index, map pointer.
        TMapReverseIterator(const TMapReverseIterator& f_iter) : base_type{f_iter.m_index, f_iter.m_map_p}
        {
            // Intentionally left blank.
        }

        /// Assignment operator, return reference to current object.
        /// @param f_iter values to be filled for map - index, map pointer.
        /// @return reference to current object.
        TMapReverseIterator& operator=(const TMapReverseIterator& f_iter)
        {
            if( this != &f_iter )
            {
                this->TMapIteratorBase< KeyType, MappedType, CapacityValue >::operator=(f_iter);
            }
            return *this;
        }

        /// Prefix increment operator.
        /// @return reference to the object.
        auto operator++() -> self_type&
        {
            VFC_REQUIRE2( this->m_index != this->m_map_p->rend().m_index,
                "To increment an iterator, iterator must not point to the last node." );
            this->m_index = this->m_map_p->traverseTreePrevious(this->m_index);
            this->updateCache();
            return *this;
        }

        /// Postfix increment operator.
        /// @return a copy of the iterator that has not been incremented.
        auto operator++(vfc::int32_t) -> self_type
        {
            const auto temp = *this;
            ++*this;
            return temp;
        }

        /// Prefix decrement operator.
        /// @return reference to the object.
        auto operator--() -> self_type&
        {
            VFC_ASSERT2( this->m_index != this->m_map_p->rbegin().m_index,
                "To decrement an iterator, iterator must not point to the first node." );
            this->m_index = this->m_map_p->traverseTreePrevious(this->m_index);
            this->updateCache();
            return *this;
        }

        /// Postfix decrement operator.
        /// @return a copy of the iterator that has not been decremented.
        auto operator--(vfc::int32_t) -> self_type
        {
            const auto temp = *this;
            --*this;
            return temp;
        }

    private:
        /// @brief `TFixedMapImpl` can access private members of TMapReverseIterator.
        // qacpp-2107-R2: Friend Declaration needed for limited, specific access to members.
        friend vfc::intern::TFixedMapImpl<KeyType, MappedType, CapacityValue>; // PRQA S 2107 # R2

        /// Parameterised constructor.
        /// @param f_index index and f_mapimpl_p pointer to TFixedMap map.
        TMapReverseIterator(index_type f_index, impl* f_mapimpl_p) : base_type{f_index, f_mapimpl_p}
        {
            // Intentionally left blank.
        }
    }; // class TMapReverseIterator closed.

    /// Equality comparison operator.
    /// @param f_liter values of type TConstMapIterator to be compared with f_riter values of same type.
    /// @return true if containers are equal, false otherwise.
    template< class KeyType, class MappedType, vfc::int32_t CapacityValue >
    inline bool operator==(const TConstMapIterator<KeyType, MappedType, CapacityValue>& f_liter,
                    const TConstMapIterator<KeyType, MappedType, CapacityValue>& f_riter)
    {
        VFC_ASSERT2( (f_liter.m_map_p == f_riter.m_map_p), "Maps of both the const iterators must be equal" );
        return (f_liter.m_index == f_riter.m_index);
    }

    /// Equality comparison operator.
    /// @param f_liter values of type TMapIterator to be compared with f_riter values of same type.
    /// @return true if containers are equal, false otherwise.
    template< class KeyType, class MappedType, vfc::int32_t CapacityValue >
    inline bool operator==(const TMapIterator<KeyType, MappedType, CapacityValue>& f_liter,
                    const TMapIterator<KeyType, MappedType, CapacityValue>& f_riter)
    {
        VFC_ASSERT2( (f_liter.m_map_p == f_riter.m_map_p), "Maps of both the iterators must be equal" );
        return (f_liter.m_index == f_riter.m_index);
    }

    /// Equality comparison operator.
    /// @param f_liter values of type TConstMapIterator to be compared with f_riter values of type TMapIterator.
    /// @return true if containers are equal, false otherwise.
    template< class KeyType, class MappedType, vfc::int32_t CapacityValue >
    inline bool operator==(const TConstMapIterator<KeyType, MappedType, CapacityValue>& f_liter,
                    const TMapIterator<KeyType, MappedType, CapacityValue>& f_riter)
    {
        VFC_ASSERT2( (f_liter.m_map_p == f_riter.m_map_p),
                     "Maps of both the const and non const iterators must be equal" );
        return (f_liter.m_index == f_riter.m_index);
    }

    /// Equality comparison operator.
    /// @param f_liter values of type TMapIterator to be compared with f_riter values of type TConstMapIterator.
    /// @return true if containers are equal, false otherwise.
    template< class KeyType, class MappedType, vfc::int32_t CapacityValue >
    inline bool operator==(const TMapIterator<KeyType, MappedType, CapacityValue>& f_liter,
                    const TConstMapIterator<KeyType, MappedType, CapacityValue>& f_riter)
    {
        VFC_ASSERT2( (f_liter.m_map_p == f_riter.m_map_p),
                     "Maps of both the non const and const iterators must be equal" );
        return (f_liter.m_index == f_riter.m_index);
    }

    /// Equality comparison operator.
    /// @param f_liter values of type TConstMapReverseIterator to be compared with f_riter values of same type.
    /// @return true if containers are equal, false otherwise.
    template< class KeyType, class MappedType, vfc::int32_t CapacityValue >
    inline bool operator==(const TConstMapReverseIterator<KeyType, MappedType, CapacityValue>& f_liter,
                    const TConstMapReverseIterator<KeyType, MappedType, CapacityValue>& f_riter)
    {
        VFC_ASSERT2( (f_liter.m_map_p == f_riter.m_map_p), "Maps of both the const reverse iterators must be equal" );
        return (f_liter.m_index == f_riter.m_index);
    }

    /// Equality comparison operator.
    /// @param f_liter values of type TMapReverseIterator to be compared with f_riter values of same type.
    /// @return true if containers are equal, false otherwise.
    template< class KeyType, class MappedType, vfc::int32_t CapacityValue >
    inline bool operator==(const TMapReverseIterator<KeyType, MappedType, CapacityValue> &f_liter,
                    const TMapReverseIterator<KeyType, MappedType, CapacityValue> &f_riter)
    {
        VFC_ASSERT2( (f_liter.m_map_p == f_riter.m_map_p), "Maps of both the reverse iterators must be equal" );
        return (f_liter.m_index == f_riter.m_index);
    }

    /// Equality comparison operator.
    /// @param f_liter values of type TConstMapReverseIterator to be compared with f_riter
    /// values of type TMapReverseIterator.
    /// @return true if containers are equal, false otherwise.
    template< class KeyType, class MappedType, vfc::int32_t CapacityValue >
    inline bool operator==(const TConstMapReverseIterator<KeyType, MappedType, CapacityValue>& f_liter,
                    const TMapReverseIterator<KeyType, MappedType, CapacityValue>& f_riter)
    {
        VFC_ASSERT2( (f_liter.m_map_p == f_riter.m_map_p),
                     "Maps of both const and non const reverse iterators must be equal" );
        return (f_liter.m_index == f_riter.m_index);
    }

    /// Equality comparison operator.
    /// @param f_liter values of type TMapReverseIterator to be compared with f_riter
    /// values of type TConstMapReverseIterator.
    /// @return true if containers are equal, false otherwise.
    template< class KeyType, class MappedType, vfc::int32_t CapacityValue >
    inline bool operator==(const TMapReverseIterator<KeyType, MappedType, CapacityValue>& f_liter,
                    const TConstMapReverseIterator<KeyType, MappedType, CapacityValue>& f_riter)
    {
        VFC_ASSERT2( (f_liter.m_map_p == f_riter.m_map_p),
                     "Maps of both non const and const reverse iterators must be equal" );
        return (f_liter.m_index == f_riter.m_index);
    }

    /// Inequality comparison operator.
    /// @param f_liter values of type TConstMapIterator to be compared with f_riter values of same type.
    /// @return true if containers are not equal, false otherwise.
    template< class KeyType, class MappedType, vfc::int32_t CapacityValue >
    inline bool operator!=(const TConstMapIterator<KeyType, MappedType, CapacityValue>& f_liter,
                    const TConstMapIterator<KeyType, MappedType, CapacityValue>& f_riter)
    {
        return ! operator==(f_liter, f_riter);
    }

    /// Inequality comparison operator.
    /// @param f_liter values of type TMapIterator to be compared with f_riter values of same type.
    /// @return true if containers are not equal, false otherwise.
    template< class KeyType, class MappedType, vfc::int32_t CapacityValue >
    inline bool operator!=(const TMapIterator<KeyType, MappedType, CapacityValue>& f_liter,
                    const TMapIterator<KeyType, MappedType, CapacityValue>& f_riter)
    {
        return ! operator==(f_liter, f_riter);
    }

    /// Inequality comparison operator.
    /// @param f_liter values of type TConstMapIterator to be compared with f_riter]values of type TMapIterator.
    /// @return true if containers are not equal, false otherwise.
    template< class KeyType, class MappedType, vfc::int32_t CapacityValue >
    inline bool operator!=(const TConstMapIterator<KeyType, MappedType, CapacityValue>& f_liter,
                    const TMapIterator<KeyType, MappedType, CapacityValue>& f_riter)
    {
        return ! operator==(f_liter, f_riter);
    }

    /// Inequality comparison operator.
    /// @param f_liter values of type TMapIterator to be compared with f_riter values of type TConstMapIterator.
    /// @return true if containers are not equal, false otherwise.
    template< class KeyType, class MappedType, vfc::int32_t CapacityValue >
    inline bool operator!=(const TMapIterator<KeyType, MappedType, CapacityValue>& f_liter,
                    const TConstMapIterator<KeyType, MappedType, CapacityValue>& f_riter)
    {
        return ! operator==(f_liter, f_riter);
    }

    /// Inequality comparison operator.
    /// @param f_liter values of type TConstMapReverseIterator to be compared with f_riter values of same type.
    /// @return true if containers are not equal, false otherwise.
    template< class KeyType, class MappedType, vfc::int32_t CapacityValue >
    inline bool operator!=(const TConstMapReverseIterator<KeyType, MappedType, CapacityValue>& f_liter,
                    const TConstMapReverseIterator<KeyType, MappedType, CapacityValue>& f_riter)
    {
        return ! operator==(f_liter, f_riter);
    }

    /// Inequality comparison operator.
    /// @param f_liter values of type TMapReverseIterator to be compared with f_riter values of same type.
    /// @return true if containers are not equal, false otherwise.
    template< class KeyType, class MappedType, vfc::int32_t CapacityValue >
    inline bool operator!=(const TMapReverseIterator<KeyType, MappedType, CapacityValue>& f_liter,
                    const TMapReverseIterator<KeyType, MappedType, CapacityValue>& f_riter)
    {
        return ! operator==(f_liter, f_riter);
    }

    /// Inequality comparison operator.
    /// @param f_liter values of type TConstMapReverseIterator to be compared with f_riter
    /// values of type TMapReverseIterator.
    /// @return true if containers are not equal, false otherwise.
    template< class KeyType, class MappedType, vfc::int32_t CapacityValue >
    inline bool operator!=(const TConstMapReverseIterator<KeyType, MappedType, CapacityValue>& f_liter,
                    const TMapReverseIterator<KeyType, MappedType, CapacityValue>& f_riter)
    {
        return ! operator==(f_liter, f_riter);
    }

    /// Inequality comparison operator.
    /// @param f_liter values of type TMapReverseIterator to be compared with f_riter
    /// values of type TConstMapReverseIterator.
    /// @return true if containers are not equal, false otherwise.
    template< class KeyType, class MappedType, vfc::int32_t CapacityValue >
    inline bool operator!=(const TMapReverseIterator<KeyType, MappedType, CapacityValue>& f_liter,
                    const TConstMapReverseIterator<KeyType, MappedType, CapacityValue>& f_riter)
    {
        return ! operator==(f_liter, f_riter);
    }
} // namespace intern closed
} // namespace vfc closed

#endif
