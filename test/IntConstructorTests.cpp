//
// Created by bi.ahmed on 22/08/2026.
//

#include <gtest/gtest.h>
#include "CuteInt.h"

TEST(IntConstructorTests, DefaultConstructor) {
    constexpr CuteInt cuteInt;

    uint64_t result;
    EXPECT_EQ(cuteInt.ToUInt(result), true);
    EXPECT_EQ(result, 0);

    EXPECT_STREQ(cuteInt.ToString().c_str(), "0");
}

TEST(IntConstructorTests, UnsignedIntConstructor) {
    constexpr CuteInt cuteInt(3);

    uint64_t result;
    EXPECT_EQ(cuteInt.ToUInt(result), true);
    EXPECT_EQ(result, 3);

    EXPECT_STREQ(cuteInt.ToString().c_str(), "3");
}

TEST(IntConstructorTests, SignedIntConstructor) {
    constexpr CuteInt cuteInt(-3);

    int64_t result;
    EXPECT_EQ(cuteInt.ToInt(result), true);
    EXPECT_EQ(result, -3);

    EXPECT_STREQ(cuteInt.ToString().c_str(), "-3");
}

TEST(IntConstructorTests, LargeUnsignedIntConstructor1) {
    constexpr CuteInt cuteInt(UINT64_MAX);

    uint64_t result;
    EXPECT_EQ(cuteInt.ToUInt(result), true);
    EXPECT_EQ(result, UINT64_MAX);

    EXPECT_STREQ(cuteInt.ToString().c_str(), "18446744073709551615");
}

TEST(IntConstructorTests, LargeUnsignedIntConstructor2) {
    constexpr CuteInt cuteInt(100000000000);

    uint64_t result;
    EXPECT_EQ(cuteInt.ToUInt(result), true);
    EXPECT_EQ(result, 100000000000);

    EXPECT_STREQ(cuteInt.ToString().c_str(), "100000000000");
}

#ifdef __SIZEOF_INT128__
TEST(IntConstructorTests, LargeUnsignedIntConstructor3) {
    constexpr CuteInt cuteInt(std::numeric_limits<unsigned __int128>::max());

    unsigned __int128 result;
    EXPECT_EQ(cuteInt.ToUInt(result), true);
    EXPECT_EQ(result, std::numeric_limits<unsigned __int128>::max());
}
#endif

TEST(IntConstructorTests, LargeSignedIntConstructor1) {
    constexpr CuteInt cuteInt(INT64_MAX);

    int64_t result;
    EXPECT_EQ(cuteInt.ToInt(result), true);
    EXPECT_EQ(result, INT64_MAX);

    EXPECT_STREQ(cuteInt.ToString().c_str(), "9223372036854775807");
}

TEST(IntConstructorTests, LargeSignedIntConstructor2) {
    constexpr CuteInt cuteInt(INT64_MAX - 1);

    int64_t result;
    EXPECT_EQ(cuteInt.ToInt(result), true);
    EXPECT_EQ(result, INT64_MAX - 1);

    EXPECT_STREQ(cuteInt.ToString().c_str(), "9223372036854775806");
}

TEST(IntConstructorTests, SmallSignedIntConstructor1) {
    constexpr CuteInt cuteInt(INT64_MIN);

    int64_t result;
    EXPECT_EQ(cuteInt.ToInt(result), true);
    EXPECT_EQ(result, INT64_MIN);

    EXPECT_STREQ(cuteInt.ToString().c_str(), "-9223372036854775808");
}

TEST(IntConstructorTests, SmallSignedIntConstructor2) {
    constexpr CuteInt cuteInt(INT64_MIN + 1);

    int64_t result;
    EXPECT_EQ(cuteInt.ToInt(result), true);
    EXPECT_EQ(result, INT64_MIN + 1);

    EXPECT_STREQ(cuteInt.ToString().c_str(), "-9223372036854775807");
}

#ifdef __SIZEOF_INT128__
TEST(IntConstructorTests, SmallSignedIntConstructor3) {
    constexpr CuteInt cuteInt(std::numeric_limits<__int128>::min());

    __int128 result;
    EXPECT_EQ(cuteInt.ToInt(result), true);
    EXPECT_EQ(result, std::numeric_limits<__int128>::min());
}
#endif

TEST(IntConstructorTests, LargeUnsignedIntAsSignedConstructor1) {
    constexpr CuteInt cuteInt(UINT64_MAX);

    int64_t result;
    EXPECT_EQ(cuteInt.ToInt(result), false);
}

#ifdef __SIZEOF_INT128__
TEST(IntConstructorTests, LargeUnsignedIntAsSignedConstructor2) {
    constexpr CuteInt cuteInt(std::numeric_limits<unsigned __int128>::max());

    __int128 result;
    EXPECT_EQ(cuteInt.ToInt(result), false);
}
#endif

TEST(IntConstructorTests, SignedIntAsUnsignedConstructor) {
    constexpr CuteInt cuteInt(static_cast<int64_t>(-5));

    uint64_t result;
    EXPECT_EQ(cuteInt.ToUInt(result), false);
}
