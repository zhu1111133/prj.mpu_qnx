//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2024 ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include <array>

#include "ara/core/span.h"
#include "ara/core/array.h"
#include "ban_heap.h"
#include "ara/core/initialization.h"

using ara::core::as_bytes;
using ara::core::Span;
using ara::core::Array;
using ara::core::StringView;
using ara::core::String; 
using ara::core::dynamic_extent;
using ara::core::MakeSpan;

template <typename T, std::size_t N>
struct Container
{
    using value_type = T;
    T * data() noexcept {
        return i_;
    }

    const T * data() const noexcept {
        return i_;
    }


    constexpr std::size_t size() const noexcept {
        return N;
    }

    T i_[10] = {1};
};

void TestSpanClass() {
    { 
        // constexpr Span() noexcept
        Span<int>{};
    }
    {
        // Span(pointer ptr, size_type count)
        int arr[10] = {1};
        Span<int>(arr,2);
    }
    {
        // Span(pointer firstElem, pointer lastElem)
        int arr[10] = {1};
        Span<int>(&arr[0],&arr[9]);
    }

    {
        // constexpr Span(element_type (&arr)[N]) noexcept
        int arr[10] = {1};
        Span<int>{arr};
    }
    {
        // constexpr Span(Array<U, N>& arr) noexcept
        Array<int,10> arr{1};
        Span<int>{arr};
    }
    {
        // constexpr Span(Array<U, N> const& arr) noexcept
        const Array<int,10> arr{1};
        Span<const int>{arr};
    }

    {
        // constexpr Span(Array<U, N> const& arr) noexcept
        const Array<int,10> arr{1};
        Span<const int>{arr};
    }
    {
        // constexpr Span(std::array<U, N>& arr) noexcept
        std::array<int, 10> arr{1};
        Span<int>{arr};
    }
    {
        // constexpr Span(const std::array<U, N>& arr) noexcept
        const std::array<int,10> arr{1};
        Span<const int>{arr};
    }
    {
        // constexpr Span(Container& cont) 
        Container<int,5> c;
        Span<int>{c};
    }
    {
        // constexpr Span(Container const& cont) 
        const Container<int,5> c{};
        Span<const int>{c};
    }
    {
        //  constexpr Span(Span const& /*other*/) noexcept
        const Span<int> o;
        Span<int>{o};
    }
    {
        // constexpr Span(Span<U, N> const& s) noexcept};
        int arr[4] = {1};
        Span<int,4> s{arr};
        Span<int>{s};
    }
    {
        // Span& operator=(Span const& /*other*/) noexcept = default
        int arr[4] = {1};
        const Span<int> a{arr};
        Span<int> b;
        b=a;
    }
    {
        // constexpr Span<element_type, Count> first() const
        int arr[4] = {1};
        Span<int> a{arr};
        a.first<0>();
    }
    {
        // constexpr Span<element_type, dynamic_extent> first(size_type count) const
        int arr[4] = {1};
        Span<int> a{arr};
        a.first(1);
    }
    {
        // constexpr Span<element_type, Count> last() const
        int arr[4] = {1};
        Span<int> a{arr};
        a.last<0>();
    }
    {
        // constexpr Span<element_type, dynamic_extent> last(size_type count) const
        int arr[4] = {1};
        Span<int> a{arr};
        a.last(0);
    }
    {
        // constexpr auto subspan() const
        int arr[4] = {1};
        Span<int> a{arr};
        a.subspan<0,1>();
    }
    {
        // constexpr Span<element_type, dynamic_extent> subspan(size_type offset, size_type count = dynamic_extent) const
        int arr[4] = {1};
        Span<int> a{arr};
        a.subspan(0,1);
    }
    {
        // constexpr size_type size_bytes() const noexcept
        int arr[4] = {1};
        Span<int> a{arr};
        a.size_bytes();
    }
    {
        // constexpr bool empty() const noexcept
        int arr[4] = {1};
        Span<int> a{arr};
        a.empty();
    }
    {
        //constexpr reference operator[](size_type idx) const 
        int arr[4] = {1};
        Span<int> a{arr};
        a[0];
    }
    {
        // constexpr reference front() const
        int arr[4] = {1};
        Span<int> a{arr};
        a.front(); 
    }
    {
        // constexpr reference back() const
        int arr[4] = {1};
        Span<int> a{arr};
        a.back(); 
    }
    {
        // constexpr iterator begin() const noexcept
        int arr[4] = {1};
        Span<int> a{arr};
        a.begin();
    }
    {
        // constexpr iterator end() const noexcept
        int arr[4] = {1};
        Span<int> a{arr};
        a.end();
    }
    {
        // constexpr const_iterator cbegin() const noexcept
        int arr[4] = {1};
        Span<int> a{arr};
        a.cbegin();
    }
    {
        // constexpr const_iterator cend() const noexcept
        int arr[4] = {1};
        Span<int> a{arr};
        a.cend();
    }
    {
        // constexpr const_iterator rbegin() const noexcept
        int arr[4] = {1};
        Span<int> a{arr};
        a.rbegin();
    }
    {
        // constexpr const_iterator rend() const noexcept
        int arr[4] = {1};
        Span<int> a{arr};
        a.rend();
    }
    {
        // constexpr const_reverse_iterator crbegin() const noexcept
        int arr[4] = {1};
        Span<int> a{arr};
        a.crbegin();
    }
    {
        // constexpr const_reverse_iterator crend() const noexcept
        int arr[4] = {1};
        Span<int> a{arr};
        a.crend();
    }
}

void TestMakeSpanClass() {
    {
        // constexpr Span<T> MakeSpan(T* ptr, typename Span<T>::size_type count)
        int arr[4] = {1};
        MakeSpan(arr,4);
    }
    {
        // constexpr Span<T> MakeSpan(T* firstElem, T* lastElem) 
        int arr[4] = {1};
        MakeSpan(&arr[0],&arr[3]);
    }
    {
        // constexpr Span<T, N> MakeSpan(T (&arr)[N]) noexcept  
        int arr[4] = {1};
        MakeSpan(arr);
    }
    {
        // constexpr Span<typename Container::value_type> MakeSpan(Container& cont) 
        Container<int,5> con;
        MakeSpan(con);
    }
    {
        // constexpr Span<typename Container::value_type const> MakeSpan(Container const& cont
        const Container<int,5> con;
        MakeSpan(con);
    }
}

int main() {
    auto ret = ara::core::Initialize(); // After this call, the program is aborted if heap allocations occur see ban_heap library
    if(!ret.HasValue()) {
        ara::core::Abort("Failed to Initialize");
    }

    TestSpanClass();
    TestMakeSpanClass();


    float data[1]{3.141592f};
    // Span<const Byte, Extent == dynamic_extent ? dynamic_extent : sizeof(T) * Extent> as_bytes(Span<T, Extent> s) noexcept 
    as_bytes(Span(data));
    //  Span<Byte, Extent == dynamic_extent ? dynamic_extent : sizeof(T) * Extent> as_writable_bytes(Span<T, Extent> s) noexcept
    as_writable_bytes(Span(data));
        
    ret = ara::core::Deinitialize();
    if(!ret.HasValue()) {
        ara::core::Abort("Failed to Deinitialize");
    }
    return 0;
}
