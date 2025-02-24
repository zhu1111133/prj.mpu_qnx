#pragma once
#include <array>
#include <cstdint>
#include <iostream>
#include <type_traits>

constexpr char *copyN(char const *src, size_t sz, char *dest) {
  for (size_t i = 0; i != sz; ++i) {
    dest[i] = src[i];
  }
  return dest + sz;
}

template <size_t N> constexpr auto const &data(char const (&a)[N]) noexcept { return a; }
//
template <size_t N> constexpr size_t size(char const (&)[N]) noexcept { return N; }

template <size_t N> struct array {
  char data[N];
  using data_t = char[N];
  constexpr char &operator[](size_t i) noexcept { return data[i]; }
  constexpr operator data_t const &() const noexcept { return data; }
};

// template <size_t N> array(char const (&)[N]) -> array<N>;

template <size_t N> constexpr auto const *begin(array<N> const &a) noexcept { return a.data; }

template <size_t N> constexpr auto const *end(array<N> const &a) noexcept { return a.data + N; }

template <size_t N> constexpr auto const &data(array<N> const &a) noexcept { return a.data; }

template <size_t N> constexpr size_t size(array<N> const & /*unused*/) noexcept { return N; }

constexpr char const *data(char const &c) noexcept { return &c; }

constexpr size_t size(char const & /*unused*/) noexcept { return 2; }

template <typename... Cs> struct CStringSize;

template <typename C1, typename... Cs> struct CStringSize<C1, Cs...> {
  constexpr size_t operator()() { return sizeof(C1{}) - 1 + CStringSize<Cs...>{}(); }
};

template <> struct CStringSize<> {
  constexpr size_t operator()() { return 1; }
};

template <size_t Begin, typename... Cs> struct CStringCopy;

template <size_t Begin, typename C1, typename... Cs> struct CStringCopy<Begin, C1, Cs...> {
  constexpr void operator()(char *dest, const C1 &c1, const Cs &...cs) {
    copyN(data(c1), sizeof(C1{}) - 1, dest + Begin);
    CStringCopy<Begin + sizeof(C1{}) - 1, Cs...>{}(dest, cs...);
  }
};

template <size_t Begin> struct CStringCopy<Begin> {
  constexpr void operator()(char *dest) {}
};

template <typename... Cs> constexpr auto catStringConstexpr(Cs const &...cs) noexcept {
  array<CStringSize<Cs...>{}()> acc{};
  CStringCopy<0, Cs...>{}(acc.data, cs...);
  return acc;
}
