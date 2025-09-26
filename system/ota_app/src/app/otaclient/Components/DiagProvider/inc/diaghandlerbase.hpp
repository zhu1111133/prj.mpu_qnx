

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/otaclient/Components/DiagProvider/inc/diaghandlerbase.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef DIAGHANDLERBASE_HPP
#define DIAGHANDLERBASE_HPP

#include "udsmessage.hpp"
#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"

#include "ara/core/future.h"  /*PRQA S 1012 ++*/
#include "ara/core/promise.h" /*PRQA S 1012 ++*/
#if 0
#include <iostream>
#include <utility>
#include <typeinfo>
#include <type_traits>
#include <string>
#endif
namespace bosch
{
namespace bsw
{
namespace otaclient
{
using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::com::SeqId;
using swupdate::log::Logger;
using swupdate::per::Persistence;

enum class DiagHanderRequestSequence : UInt8
{
    kStateInit = 0x00,             // initial state
    kStateReqTrasferFile = 0x01,   // sid38
    kStateTransferData = 0x02,     // sid36
    kStateReqExitDownload = 0x03,  // sid37
    kStateUnkown = 0x04,
};
#if 0
template <size_t arg1, size_t ... others>
struct static_max;

template <size_t arg>
struct static_max<arg>
{
	static const size_t value = arg;
};

template <size_t arg1, size_t arg2, size_t ... others>
struct static_max<arg1, arg2, others...>
{
	static const size_t value = arg1 >= arg2 ? static_max<arg1, others...>::value :
	static_max<arg2, others...>::value;
};

template<typename... Ts>
struct variant_helper;

template<typename F, typename... Ts>
struct variant_helper<F, Ts...> {
	inline static void destroy(size_t id, void * data) 
	{
		if (id == typeid(F).hash_code())
			reinterpret_cast<F*>(data)->~F();
		else
			variant_helper<Ts...>::destroy(id, data);
	}

	inline static void move(size_t old_t, void * old_v, void * new_v)
	{
		if (old_t == typeid(F).hash_code())
			new (new_v) F(std::move(*reinterpret_cast<F*>(old_v)));
		else
			variant_helper<Ts...>::move(old_t, old_v, new_v);       
	}

	inline static void copy(size_t old_t, const void * old_v, void * new_v)
	{
		if (old_t == typeid(F).hash_code())
			new (new_v) F(*reinterpret_cast<const F*>(old_v));
		else
			variant_helper<Ts...>::copy(old_t, old_v, new_v);       
	}   
};

template<> struct variant_helper<>  {
inline static void destroy(size_t id, void * data) { }
inline static void move(size_t old_t, void * old_v, void * new_v) { }
inline static void copy(size_t old_t, const void * old_v, void * new_v) { }
};

template<typename... Ts>
struct myvariant {
private: 
	static const size_t data_size = static_max<sizeof(Ts)...>::value;
	static const size_t data_align = static_max<alignof(Ts)...>::value;

	using data_t = typename std::aligned_storage<data_size, data_align>::type;

	using helper_t = variant_helper<Ts...>;
	
	static inline size_t invalid_type() {
		return typeid(void).hash_code();
	}

	size_t type_id;
	data_t data;
public: 
	myvariant() : type_id(invalid_type()) {   }

	myvariant(const myvariant<Ts...>& old) : type_id(old.type_id)
	{
		helper_t::copy(old.type_id, &old.data, &data);
	}

	myvariant(myvariant<Ts...>&& old) : type_id(old.type_id)
	{
		helper_t::move(old.type_id, &old.data, &data);
	}

	// Serves as both the move and the copy asignment operator.
	myvariant<Ts...>& operator= (myvariant<Ts...> old)
	{
		std::swap(type_id, old.type_id);
		std::swap(data, old.data);

		return *this;
	}

	template<typename T>
	void is() {
		return (type_id == typeid(T).hash_code());
	}

	void valid() {
		return (type_id != invalid_type());
	}

	template<typename T, typename... Args>
	void set(Args&&... args)
	{
		// First we destroy the current contents    
		helper_t::destroy(type_id, &data);      
		new (&data) T(std::forward<Args>(args)...);
		type_id = typeid(T).hash_code();
	}

	template<typename T>
	T& get()
	{
		// It is a dynamic_cast-like behaviour
		if (type_id == typeid(T).hash_code())
			return *reinterpret_cast<T*>(&data);
		else
			throw std::bad_cast();
	}   

	~myvariant() {
		helper_t::destroy(type_id, &data);
	}
};

#endif
class DiagHandlerBase
{
public:
    using DoPromiseType = std::variant<
        Promise<UDS_38_RequestingtoTransferFileAck>,
        Promise<UDS_36_TransmittingDataAck>,
        Promise<UDS_37_RequestingtoExitDownloadingModeAck>,
        Promise<void>>;  /// using ara::core::myvariant

    using Ptr = std::shared_ptr<DiagHandlerBase>;

    /// Explicit parameterized constructor
    explicit DiagHandlerBase(ComponentParameterRef& paraRef);

    /// Copy Semantics
    DiagHandlerBase(const DiagHandlerBase&) = delete;
    /// Move Semantics
    DiagHandlerBase(DiagHandlerBase&& that) noexcept = delete;
    /// Copy Semantics
    DiagHandlerBase& operator=(const DiagHandlerBase& that) = delete;
    /// Move Semantics
    DiagHandlerBase& operator=(DiagHandlerBase&&) = delete;

    /// Virtual destructor
    virtual ~DiagHandlerBase() = default;

    virtual Future<UDS_38_RequestingtoTransferFileAck> transferFile(UDS_38_RequestingtoTransferFile& transferFile) = 0;
    virtual Future<UDS_36_TransmittingDataAck> transferData(UDS_36_TransmittingData& transmittingData) = 0;
    virtual Future<UDS_37_RequestingtoExitDownloadingModeAck> transferExit(UInt64 size) = 0;

protected:
    void safeMapEmplace(SeqId seqId, DoPromiseType&& pr);
    DoPromiseType&& safeMapAt(SeqId seqId);
    void safeMapErase(SeqId seqId);

    Map<SeqId, DoPromiseType> m_promiseMap{};  /// promise map of SeqId and DoPromiseType
    std::mutex m_promiseMapMutex{};            /// protects m_promiseMap
    ComponentParameterRef& m_paraRef;
    DiagHanderRequestSequence m_diagRequestSeq{DiagHanderRequestSequence::kStateInit};
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //DIAGHANDLERBASE_HPP
