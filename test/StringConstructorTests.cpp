//
// Created by bi.ahmed on 23/08/2026.
//

#include <gtest/gtest.h>
#include "CuteInt.h"

TEST(StringConstructorTests, DefaultConstructor) {
    constexpr auto cuteInt = CuteInt<>::FromString("");
    EXPECT_EQ(cuteInt.has_value(), true);

    uint64_t result;
    EXPECT_EQ(cuteInt.value().ToUInt(result), true);
    EXPECT_EQ(result, 0);

    EXPECT_STREQ(cuteInt.value().ToString().c_str(), "0");
}

TEST(StringConstructorTests, SimpleConstructor) {
    constexpr auto cuteInt = CuteInt<>::FromString("1234");
    EXPECT_EQ(cuteInt.has_value(), true);

    uint64_t result;
    EXPECT_EQ(cuteInt.value().ToUInt(result), true);
    EXPECT_EQ(result, 1234);

    EXPECT_STREQ(cuteInt.value().ToString().c_str(), "1234");
}

TEST(StringConstructorTests, BigNumberConstructor) {
    constexpr auto cuteInt = CuteInt<>::FromString("12345678910123456789");
    EXPECT_EQ(cuteInt.has_value(), true);

    uint64_t result;
    EXPECT_EQ(cuteInt.value().ToUInt(result), true);
    EXPECT_EQ(result, 12345678910123456789ull);

    EXPECT_STREQ(cuteInt.value().ToString().c_str(), "12345678910123456789");
}

TEST(StringConstructorTests, NumberCannotBeRepresentedByEvenInt128Constructor) {
    constexpr auto cuteInt =
        CuteInt<>::FromString("123456789101234567891234567891012345678912345678910123456789123456789101234567891234567891012345678912345678910123456789");
    EXPECT_EQ(cuteInt.has_value(), true);

    uint64_t result;
    EXPECT_EQ(cuteInt.value().ToUInt(result), false);

    EXPECT_STREQ(
        cuteInt.value().ToString().c_str(),
        "123456789101234567891234567891012345678912345678910123456789123456789101234567891234567891012345678912345678910123456789"
    );
}
