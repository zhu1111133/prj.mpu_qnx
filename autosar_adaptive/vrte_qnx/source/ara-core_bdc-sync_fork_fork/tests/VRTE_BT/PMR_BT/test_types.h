//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include <cstdint>

struct S1A1 {
    std::uint8_t i = 1;
};

constexpr bool operator==(const S1A1& lhs, const S1A1& rhs) {
    return lhs.i == rhs.i;
}

static_assert(sizeof(S1A1) == 1, "");
static_assert(alignof(S1A1) == 1, "");

// --------
struct alignas(2) S2A2 {
    std::uint8_t i = 2;
};

constexpr bool operator==(const S2A2& lhs, const S2A2& rhs) {
    return lhs.i == rhs.i;
}

static_assert(sizeof(S2A2) == 2, "");
static_assert(alignof(S2A2) == 2, "");

// --------
struct alignas(4) S4A4 {
    std::uint8_t i = 4;
};

constexpr bool operator==(const S4A4& lhs, const S4A4& rhs) {
    return lhs.i == rhs.i;
}

static_assert(sizeof(S4A4) == 4, "");
static_assert(alignof(S4A4) == 4, "");

// --------
struct alignas(8) S8A8 {
    std::uint8_t i = 8;
};

constexpr bool operator==(const S8A8& lhs, const S8A8& rhs) {
    return lhs.i == rhs.i;
}

static_assert(sizeof(S8A8) == 8, "");
static_assert(alignof(S8A8) == 8, "");

// --------
struct alignas(16) S16A16 {
    std::uint8_t i = 16;
};

constexpr bool operator==(const S16A16& lhs, const S16A16& rhs) {
    return lhs.i == rhs.i;
}

static_assert(sizeof(S16A16) == 16, "");
static_assert(alignof(S16A16) == 16, "");

// --------
struct alignas(32) S32A32 {
    std::uint8_t i = 32;
};

constexpr bool operator==(const S32A32& lhs, const S32A32& rhs) {
    return lhs.i == rhs.i;
}

static_assert(sizeof(S32A32) == 32, "");
static_assert(alignof(S32A32) == 32, "");

// --------
struct alignas(64) S64A64 {
    std::uint8_t i = 64;
};

constexpr bool operator==(const S64A64& lhs, const S64A64& rhs) {
    return lhs.i == rhs.i;
}

static_assert(sizeof(S64A64) == 64, "");
static_assert(alignof(S64A64) == 64, "");

// --------
struct alignas(128) S128A128 {
    std::uint8_t i = 128;
};

constexpr bool operator==(const S128A128& lhs, const S128A128& rhs) {
    return lhs.i == rhs.i;
}

static_assert(sizeof(S128A128) == 128, "");
static_assert(alignof(S128A128) == 128, "");

// --------
struct alignas(256) S256A256 {
    std::uint16_t i = 256;
};

constexpr bool operator==(const S256A256& lhs, const S256A256& rhs) {
    return lhs.i == rhs.i;
}

static_assert(sizeof(S256A256) == 256, "");
static_assert(alignof(S256A256) == 256, "");

// --------
struct alignas(512) S512A512 {
    std::uint16_t i = 512;
};

constexpr bool operator==(const S512A512& lhs, const S512A512& rhs) {
    return lhs.i == rhs.i;
}

static_assert(sizeof(S512A512) == 512, "");
static_assert(alignof(S512A512) == 512, "");

// --------
struct S2A1 {
    uint8_t a{2};
    uint8_t b{1};
};

constexpr bool operator==(const S2A1& lhs, const S2A1& rhs) {
    return (lhs.a == rhs.a) && (lhs.b == rhs.b);
}

static_assert(sizeof(S2A1) == 2, "");
static_assert(alignof(S2A1) == 1, "");

// --------
struct S4A1 {
    uint8_t a{2};
    uint8_t b{1};
    uint8_t c{3};
    uint8_t d{4};
};

constexpr bool operator==(const S4A1& lhs, const S4A1& rhs) {
    return (lhs.a == rhs.a) && (lhs.b == rhs.b) && (lhs.c == rhs.c) && (lhs.d == rhs.d);
}

static_assert(sizeof(S4A1) == 4, "");
static_assert(alignof(S4A1) == 1, "");

// --------
struct S5A1 {
    uint8_t a{2};
    uint8_t b{1};
    uint8_t c{3};
    uint8_t d{4};
    uint8_t e{5};
};

constexpr bool operator==(const S5A1& lhs, const S5A1& rhs) {
    return (lhs.a == rhs.a) && (lhs.b == rhs.b) && (lhs.c == rhs.c) && (lhs.d == rhs.d) && (lhs.e == rhs.e);
}

static_assert(sizeof(S5A1) == 5, "");
static_assert(alignof(S5A1) == 1, "");

// --------
struct S10A1 {
    S5A1 a;
    S5A1 b;
};

constexpr bool operator==(const S10A1& lhs, const S10A1& rhs) {
    return (lhs.a == rhs.a) && (lhs.b == rhs.b);
}

static_assert(sizeof(S10A1) == 10, "");
static_assert(alignof(S10A1) == 1, "");

// --------
struct S6A2 {
    S4A1 a;
    S2A2 b;
};

constexpr bool operator==(const S6A2& lhs, const S6A2& rhs) {
    return (lhs.a == rhs.a) && (lhs.b == rhs.b);
}

static_assert(sizeof(S6A2) == 6, "");
static_assert(alignof(S6A2) == 2, "");

// --------
struct S16A4 {
    S4A4 a;
    S4A4 b;
    S4A4 c;
    S4A4 d;
};

constexpr bool operator==(const S16A4& lhs, const S16A4& rhs) {
    return (lhs.a == rhs.a) && (lhs.b == rhs.b) && (lhs.c == rhs.c) && (lhs.d == rhs.d);
}

static_assert(sizeof(S16A4) == 16, "");
static_assert(alignof(S16A4) == 4, "");

// --------
struct S24A8 {
    S8A8 a{24};
    S8A8 b{8};
    uint8_t c{1};
};

constexpr bool operator==(const S24A8& lhs, const S24A8& rhs) {
    return (lhs.a == rhs.a) && (lhs.b == rhs.b) && (lhs.c == rhs.c);
}

static_assert(sizeof(S24A8) == 24, "");
static_assert(alignof(S24A8) == 8, "");

// --------
struct S48A8 {
    S24A8 a;
    S24A8 b;
};

constexpr bool operator==(const S48A8& lhs, const S48A8& rhs) {
    return (lhs.a == rhs.a) && (lhs.b == rhs.b);
}

static_assert(sizeof(S48A8) == 48, "");
static_assert(alignof(S48A8) == 8, "");

// --------
struct S96A8 {
    S48A8 a;
    S48A8 b;
};

constexpr bool operator==(const S96A8& lhs, const S96A8& rhs) {
    return (lhs.a == rhs.a) && (lhs.b == rhs.b);
}

static_assert(sizeof(S96A8) == 96, "");
static_assert(alignof(S96A8) == 8, "");

// --------
struct S32A16 {
    S16A16 a{32};
    S8A8 b{16};
    S4A4 c{1};
};

constexpr bool operator==(const S32A16& lhs, const S32A16& rhs) {
    return (lhs.a == rhs.a) && (lhs.b == rhs.b) && (lhs.c == rhs.c);
}

static_assert(sizeof(S32A16) == 32, "");
static_assert(alignof(S32A16) == 16, "");

// --------
struct S160A16 {
    S32A16 a;
    S32A16 b;
    S96A8 c;
};

constexpr bool operator==(const S160A16& lhs, const S160A16& rhs) {
    return (lhs.a == rhs.a) && (lhs.b == rhs.b) && (lhs.c == rhs.c);
}

static_assert(sizeof(S160A16) == 160, "");
static_assert(alignof(S160A16) == 16, "");
