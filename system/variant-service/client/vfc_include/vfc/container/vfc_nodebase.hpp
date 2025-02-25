//=============================================================================
/// @copyright (C) 2017-2020 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
/// @file
/// @brief Node classes for linked lists.
/// @author hrp2lr (CC-DA/ESI5)
//=============================================================================

#ifndef RB_VFC_NODEBASE_HPP_INCLUDED
#define RB_VFC_NODEBASE_HPP_INCLUDED

// vfc/core includes
#include "vfc/core/vfc_types.hpp"
#include "vfc/core/vfc_static_assert.hpp"
#include "vfc/core/vfc_metaprog.hpp"
#include "vfc/core/vfc_util.hpp"

namespace vfc
{   // namespace vfc opened

    /// forward declare base indexing helper class
    struct CBaseInfo;

    /// forward declare node base used for node links
    template<bool UsePointer>
    class TNodeBase;

    namespace intern
    {
        /// TNodeLinks is used as a helper class for the vfc::TNodeBase supporting the full specialization between pointer
        /// and non-pointer based link_types which have to be initialized in a different way.
        ///
        /// @tparam UsePointer    Flag if pointer based link_type are to be used or non-pointer based link_type uint32_t
        ///                       are to be used for`indices
        /// @ingroup vfc_group_memory_containers

        template<bool UsePointer>
        class TNodeLinks;

        /// Specialization for pointer based link_types.
        template<>
        class TNodeLinks<true>
        {
        protected:
            using link_type = TNodeBase<true>*;

            TNodeLinks(): m_prev_idx(nullptr), m_next_idx(nullptr) {}

            TNodeLinks(TNodeLinks const & f_rhs) = default;

            ~TNodeLinks() = default;

            /// Stores the previous node ptr.
            link_type m_prev_idx;
            /// Stores the next node ptr.
            link_type m_next_idx;
        };

        /// Specialization for non-pointer based link_types.
        template<>
        class TNodeLinks<false>
        {
        protected:
            using link_type = uint32_t;

            TNodeLinks() : m_prev_idx(0U), m_next_idx(0U) {}

            TNodeLinks(TNodeLinks const & f_rhs) = default;

            ~TNodeLinks() = default;

            /// Stores the previous node.
            link_type m_prev_idx;
            /// Stores the next node.
            link_type m_next_idx;
        };
    } // close namespace intern

    //=============================================================================
    /// @class TNodeBase
    /// @brief TNodeBase is the base class and used by TList as a data structure
    /// for linked list implementation.
    /// Each node has a link to both left and right, to facilitate the mechanism of
    /// bi-directional list.
    /// `next()` , `prev()` interfaces enable access the previous and next nodes
    /// respectively.
    /// The `link_type` can be a pointer or an index relative to an (external)
    /// base pointer.
    /// @tparam  UsePointer    flag if pointer are to be used, else use `uint32_t` indices
    /// @author         dkn2kor
    /// @ingroup        vfc_group_containers
    //=============================================================================

    template<bool UsePointer>
    class TNodeBase : public intern::TNodeLinks<UsePointer>
    {
    public:
        using Base_t = intern::TNodeLinks<UsePointer>;
        using link_type = typename Base_t::link_type;
        using CBaseInfo = vfc::CBaseInfo;

        //---------------------------------------------------------------------
        /// Default constructor.
        /// @dspec{1899}     The SW component "vfc" shall create a new node base instance
        ///                  which is initialized with zero values.
        /// @dsphinx{TNodeBase - default constructor, FUNC_SW_VFC_NODE_BASE_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_NODE_BASE}
        /// @author     dkn2kor
        //---------------------------------------------------------------------
        TNodeBase();

        TNodeBase(TNodeBase const & f_rhs) = delete;

        //---------------------------------------------------------------------
        /// Destructor.
        /// @author     jat2hi
        //---------------------------------------------------------------------
        ~TNodeBase() = default;

        //---------------------------------------------------------------------
        /// Initialize node from CBaseInfo
        /// @dspec{1901}     The SW component "vfc" shall initialize a node base instance
        ///                  with a given base info instance such that the node base instance's
        ///                  previous link and its next link will link to itself.
        /// @dsphinx{TNodeBase - init(), FUNC_SW_VFC_NODE_BASE_INIT, closed, REQ_SW_VFC_NODE_BASE}
        /// @param f_baseInfo_r CBaseInfo instance with base information
        /// @author hrp2lr
        //---------------------------------------------------------------------
        void init(const CBaseInfo& f_baseInfo_r);

        //---------------------------------------------------------------------
        /// Returns the next node.
        /// @dspec{1902}     The SW component "vfc" shall compute the next node base
        ///                  instance for a given start node base instance using a  given
        ///                  base info instance and return a pointer to the next node base
        ///                  instance.
        /// @dsphinx{TNodeBase - next(), FUNC_SW_VFC_NODE_BASE_NEXT, closed, REQ_SW_VFC_NODE_BASE}
        /// @param f_baseInfo_r CBaseInfo instance used to compute the next node
        /// @return TNodeBase pointer to the next node
        /// @return returns pointer to TNodeBase
        /// @author dkn2kor
        //---------------------------------------------------------------------
        TNodeBase*  next(const CBaseInfo& f_baseInfo_r)  const;

        //---------------------------------------------------------------------
        /// Returns a reference to the next node.
        /// @dspec{1903}     The SW component "vfc" shall set a given start node base
        ///                  instance's next link to a given destination node base instance
        ///                  using the given node base info.
        /// @dsphinx{TNodeBase - setNext(), FUNC_SW_VFC_NODE_BASE_SET_NEXT, closed, REQ_SW_VFC_NODE_BASE}
        /// @param f_baseInfo_r CBaseInfo instance used to compute the next node
        /// @param f_next       TNodeBase pointer that shall become the next node
        /// @return returns reference to TNodeBase.
        /// @author dkn2kor
        //---------------------------------------------------------------------
        void setNext(const CBaseInfo& f_baseInfo_r, TNodeBase* f_next);

        //---------------------------------------------------------------------
        /// Returns the previous node.
        /// @dspec{1904}     The SW component "vfc" shall compute the previous node base
        ///                  instance for a given start node base instance using a  given base
        ///                  info instance and return a pointer to the previous node base instance.
        /// @dsphinx{TNodeBase - prev(), FUNC_SW_VFC_NODE_BASE_PREV, closed, REQ_SW_VFC_NODE_BASE}
        /// @param f_baseInfo_r CBaseInfo instance used to compute the previous node
        /// @return TNodeBase pointer to the previous node
        /// @return return pointer to previous node.
        /// @author dkn2kor
        //---------------------------------------------------------------------
        TNodeBase*  prev(const CBaseInfo& f_baseInfo_r)  const;

        //---------------------------------------------------------------------
        /// Returns a reference to the previous node.
        /// @dspec{1905}     The SW component "vfc" shall set a given start node base
        ///                  instance's previous link to a given destination node base
        ///                  instance using the given node base info.
        /// @dsphinx{TNodeBase - set_prev(), FUNC_SW_VFC_NODE_BASE_SET_PREV, closed, REQ_SW_VFC_NODE_BASE}
        /// @param f_baseInfo_r CBaseInfo instance used to compute the previous node
        /// @param f_prev       TNodeBase pointer that shall become the previous node
        /// @author dkn2kor
        //---------------------------------------------------------------------
        void setPrev(const CBaseInfo& f_baseInfo_r, TNodeBase* f_prev);

        //---------------------------------------------------------------------
        /// Links f_node_p inbetween f_prev_p & f_next_p.
        /// @dspec{1906}     The SW component "vfc" shall insert the first given node base
        ///                  instance between the second and third given node base instances
        ///                  using the given base info instance by changing the respective next
        ///                  and previous links and return the inserted node base instance.
        /// @dsphinx{TNodeBase - linkNode(), FUNC_SW_VFC_NODE_BASE_LINK_NODE, closed, REQ_SW_VFC_NODE_BASE}
        /// @param f_baseInfo_r CBaseInfo instance used to compute the next/previous nodes
        /// @param  f_node_p    node to be linked between f_prev_p and f_next_p.
        /// @param  f_prev_p    pointer to previous node.
        /// @param  f_next_p    pointer to next node.
        /// @return returns pointer to the TNodeBase class.
        /// @author dkn2kor
        //---------------------------------------------------------------------
        static TNodeBase* linkNode(const CBaseInfo& f_baseInfo_r,
                                   TNodeBase* f_node_p,
                                   TNodeBase* f_prev_p,
                                   TNodeBase* f_next_p);

        //---------------------------------------------------------------------
        /// Unlinks a node inbetween f_prev_p & f_next_p
        /// and sets the linked list in the proper order.
        /// @dspec{1907}     The SW component "vfc" shall link the first given node base
        ///                  instance to appear directly before the second given node base
        ///                  instance by changing the respective next and previous links using
        ///                  the given base info instance and return a pointer to the second node
        ///                  base instance.
        /// @dsphinx{TNodeBase - unlinkNode(), FUNC_SW_VFC_NODE_BASE_UNLINK_NODE, closed, REQ_SW_VFC_NODE_BASE}
        /// @param f_baseInfo_r CBaseInfo instance used to compute the next/previous nodes
        /// @param  f_prev_p    pointer to previous node.
        /// @param  f_next_p    pointer to next node.
        /// @return returns pointer to the next node.
        /// @author dkn2kor
        //---------------------------------------------------------------------
        static TNodeBase* unlinkNode(const CBaseInfo& f_baseInfo_r,
                                     TNodeBase* f_prev_p,
                                     TNodeBase* f_next_p);

        //---------------------------------------------------------------------
        /// Swaps a nodes f_node1_r & f_node2_r.
        /// @dspec{1908}     The SW component "vfc" shall swap the logical positions of two
        ///                  given node base instances such that the next and previous links
        ///                  of both given instances are swapped by using the given base info instance.
        /// @dsphinx{TNodeBase - swapNodeBase(), FUNC_SW_VFC_NODE_BASE_SWAP_NODE_BASE, closed, REQ_SW_VFC_NODE_BASE}
        /// @param f_baseInfo_r  CBaseInfo instance used to compute the next/previous nodes
        /// @param  f_node1_r    reference to TNodeBase.
        /// @param  f_node2_r    reference to TNodeBase.
        /// @author dkn2kor
        //---------------------------------------------------------------------
        static void swapNodeBase(const CBaseInfo& f_baseInfo_r,
                                 TNodeBase& f_node1_r,
                                 TNodeBase& f_node2_r);

        //---------------------------------------------------------------------
        /// sequence from f_first_p to one before f_last_p is inserted before f_pos_p.
        /// @dspec{1909}     The SW component "vfc" shall remove the sequence of linked node
        ///                  base instances defined by the second and third given node base
        ///                  instance from their original sequence and insert the removed sequence
        ///                  at the position given by the first given node base instance by changing
        ///                  the respective next and previous links using the given base info instance.
        /// @dsphinx{TNodeBase - relinkNodeBase(), FUNC_SW_VFC_NODE_BASE_RELINK_NODE_BASE, closed, REQ_SW_VFC_NODE_BASE}
        /// @param f_baseInfo_r CBaseInfo instance used to compute the next/previous nodes
        /// @param  f_pos_p     position to be inserted.
        /// @param  f_first_p   position of the first element to be relinked.
        /// @param  f_last_p    position just beyond the last element to be relinked.
        /// @note   Undefined behaviour if `f_pos_p` is part of the same chain as `f_first_p` and `f_last_p` and lies
        ///         between the two positions `f_first_p` and `f_last_p` within the chain of nodes
        /// @author dkn2kor
        //---------------------------------------------------------------------
        static void relinkNodeBase(const CBaseInfo& f_baseInfo_r,
                                   TNodeBase* f_pos_p,
                                   TNodeBase* f_first_p,
                                   TNodeBase* f_last_p);
    private:
        //---------------------------------------------------------------------
        /// Declare assignment operator as private.
        /// @author     jat2hi
        //---------------------------------------------------------------------
        TNodeBase& operator=(TNodeBase const & f_rhs);
    };

    /// CBaseInfo performs pointer/index abstraction for TNodeBase.
    /// The overloaded methods getAddressOf() and getLinkTo() handle the pointer/index cases
    struct CBaseInfo
    {
        /// @dspec{1910}     The SW component "vfc" shall create a new base info instance
        ///                  with a given base pointer and a given number of bytes per item.
        /// @dsphinx{CBaseInfo - parametrized constructor, FUNC_SW_VFC_NODE_BASE_TWO_ARGS_PARAMETRIZED_CONSTRUCTOR, closed, REQ_SW_VFC_NODE_BASE}
        /// @param f_base_p         void pointer to base address
        /// @param f_numItemBytes   number of bytes per item
        inline CBaseInfo(void* f_base_p, uint32_t f_numItemBytes) :
            m_base_p(static_cast<char*>(f_base_p)), m_numItemBytes(f_numItemBytes)
        {
            //intentionally left blank
        }

        /// overload for index case
        /// @dspecref{1911}
        /// @dsphinx{CBaseInfo - getAddressOf(), FUNC_SW_VFC_NODE_BASE_GET_ADDRESS_OF_INDEX, closed, REQ_SW_VFC_NODE_BASE}
        /// @param f_index  index of item to return address of
        /// @return void pointer to memory of item in position f_index
        inline void*           getAddressOf(uint32_t f_index) const
        {
            // qacpp-3705-R1: Providing memory management.
            return (m_base_p + f_index*m_numItemBytes); // PRQA S 3705 # R1
        }

        /// overload for pointer case
        /// @dspec{1911}     The SW component "vfc" shall compute the effective address
        ///                  from a given base info instance and a given node base instance
        ///                  or a given index and return the computed address.
        /// @dsphinx{CBaseInfo - getAddressOf(), FUNC_SW_VFC_NODE_BASE_GET_ADDRESS_OF_POINTER, closed, REQ_SW_VFC_NODE_BASE}
        /// @param f_node  pointer to TNodeBase<true>
        /// @return void pointer to the memory of the specified item
        static void*            getAddressOf(TNodeBase<true>* f_node)
        {
            return f_node;
        }

        /// overload for index case
        /// @dspec{1912}        The SW component "vfc" shall compute a link for a given base
        ///                     info instance and a given node base instance and return the link index.
        /// @dsphinx{CBaseInfo - getLinkTo(), FUNC_SW_VFC_NODE_BASE_GET_LINK_TO_INDEX, closed, REQ_SW_VFC_NODE_BASE}
        /// @param f_node   TNodeBase pointer to generate link to
        /// @return link index to TNodeBase
        inline uint32_t         getLinkTo(TNodeBase<false>* f_node) const
        {
            char* const l_char_pointer = static_cast<char*>(static_cast<void*>(f_node)); // PRQA S 3103 # Technical debt L2 id=00c136cae58a343c483d-1e357d024ba3e9a2
            // qacpp-3705-R1: Providing memory management.
            const auto index = (l_char_pointer - m_base_p) / m_numItemBytes; // PRQA S 3705 # R1
            return static_cast<uint32_t>(index);
        }

        /// overload for pointer case
        /// @dspec{1956}     The SW component "vfc" shall compute a link for a given base
        ///                  info instance and a given node base instance and return the link index.
        /// @dsphinx{CBaseInfo - getLinkTo(), FUNC_SW_VFC_NODE_BASE_GET_LINK_TO_POINTER, closed, REQ_SW_VFC_NODE_BASE}
        /// @param f_node   TNodeBase pointer to generate link to
        /// @return link pointer to TNodeBase
        static TNodeBase<true>* getLinkTo(TNodeBase<true>* f_node)
        {
            return f_node;
        }

        char*     m_base_p;
        uint32_t  m_numItemBytes;
    };

    /// export convenient name for indexed TNodeBase
    using CIndexNodeBase = TNodeBase<false>;

    /// export convenient name for pointerfull TNodeBase
    using CPointerNodeBase = TNodeBase<true>;

} // close namespace vfc

#include "vfc/container/vfc_nodebase.inl"

#endif //VFC_NODEBASE_HPP_INCLUDED
