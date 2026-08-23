//
// Created by bi.ahmed on 23/08/2026.
//

#include <gtest/gtest.h>
#include "CuteInt.h"

TEST(StringConstructorTests, DefaultConstructor) {
    auto cuteInt = CuteInt<>::FromString("");
    EXPECT_EQ(cuteInt.has_value(), true);

    uint64_t result;
    EXPECT_EQ(cuteInt.value().ToUInt(result), true);
    EXPECT_EQ(result, 0);

    EXPECT_STREQ(cuteInt.value().ToString().c_str(), "0");
}
