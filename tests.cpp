#include "geo_set.h"

#include <gtest/gtest.h>
#include <limits>
#include <sstream>
#include <utility>

TEST(GeoSet, EmptySet) {
    const GeoCoordinateSet set;
    EXPECT_TRUE(set.empty());
    EXPECT_EQ(set.size(), 0u);
    EXPECT_FALSE(set.contains({1, 2}));
}

TEST(GeoSet, AddRejectsDuplicate) {
    GeoCoordinateSet set;
    EXPECT_TRUE(set.add({0, 0}));
    EXPECT_FALSE(set.add({-0.0, 0.0}));
    EXPECT_EQ(set.size(), 1u);
}

TEST(GeoSet, RemoveShiftsAndRejectsAbsent) {
    GeoCoordinateSet set;
    (set += {0, 0}) += {1, 1};
    EXPECT_TRUE(set.remove({0, 0}));
    EXPECT_FALSE(set.remove({0, 0}));
    EXPECT_TRUE(set.contains({1, 1}));
}

TEST(GeoSet, MembershipOperatorAgreesWithContains) {
    GeoCoordinateSet set;
    set += {20, 10};
    EXPECT_TRUE(set({20, 10}));
    EXPECT_EQ(set({20, 11}), set.contains({20, 11}));
}

TEST(GeoSet, CopyAndCopyAssignmentAreIndependent) {
    GeoCoordinateSet set;
    set += {1, 2};
    GeoCoordinateSet copy(set);
    GeoCoordinateSet assigned;
    assigned = set;
    const auto& alias = assigned;
    assigned = alias;
    copy -= {1, 2};
    assigned += {3, 4};
    EXPECT_TRUE(copy.empty());
    EXPECT_EQ(assigned.size(), 2u);
    EXPECT_EQ(set.size(), 1u);
}

TEST(GeoSet, MovesLeaveReusableEmptySource) {
    GeoCoordinateSet set;
    set += {0, 0};
    GeoCoordinateSet moved(std::move(set));
    GeoCoordinateSet assigned;
    assigned += {11, 12};
    assigned = std::move(moved);
    EXPECT_TRUE(set.empty());
    EXPECT_TRUE(moved.empty());
    EXPECT_TRUE(set.add({5, 6}));
    EXPECT_TRUE(assigned({0, 0}));
    EXPECT_FALSE(assigned({11, 12}));
}

TEST(GeoSet, UnionIntersectionAndDifference) {
    GeoCoordinateSet a;
    GeoCoordinateSet b;
    (a += {4, 5}) += {1, 2};
    (b += {4, 5}) += {8, 9};
    EXPECT_EQ((a | b).size(), 3u);
    EXPECT_EQ((a & b).size(), 1u);
    EXPECT_TRUE((a & b)({4, 5}));
    EXPECT_TRUE((a - b)({1, 2}));
    EXPECT_FALSE((a - b)({4, 5}));
    EXPECT_EQ(a.size(), 2u);
}

TEST(GeoSet, EqualityIgnoresInsertionOrder) {
    GeoCoordinateSet a;
    GeoCoordinateSet b;
    (a += {1, 3}) += {1, 2};
    (b += {1, 2}) += {1, 3};
    EXPECT_EQ(a, b);
    b -= {1, 2};
    EXPECT_NE(a, b);
}

TEST(GeoSet, PrintsLatitudeThenLongitudeOrder) {
    GeoCoordinateSet set;
    ((set += {2, -2}) += {1, 3}) += {1, -3};
    std::ostringstream stream;
    stream << set;
    EXPECT_EQ(stream.str(), "{ (1, -3), (1, 3), (2, -2) }");
}

TEST(GeoSet, InsertsAndRejectsDuplicatesOfThousandPoints) {
    GeoCoordinateSet set;
    for (int i = 999; i >= 0; --i) {
        const GeoCoordinate point{static_cast<double>(i / 100), static_cast<double>(i % 100)};
        EXPECT_TRUE(set.add(point));
        EXPECT_FALSE(set.add(point));
    }
    EXPECT_EQ(set.size(), 1000u);
    EXPECT_TRUE(set({0, 0}));
    EXPECT_TRUE(set({9, 99}));
}

TEST(Variant14, SubsetAllowsGapsAndEquality) {
    GeoCoordinateSet a;
    GeoCoordinateSet b;
    (a += {1, 2}) += {3, 4};
    b = a;
    b += {2, 0};
    EXPECT_TRUE(a <= b);
    EXPECT_TRUE(a <= a);
    EXPECT_TRUE(GeoCoordinateSet{} <= a);
    EXPECT_FALSE(b <= a);
    a += {5, 6};
    EXPECT_FALSE(a <= b);
}

TEST(GeoSet, InvalidAndNonfiniteCoordinatesAreRejected) {
    GeoCoordinateSet set;
    EXPECT_FALSE(set.add({91, 0}));
    EXPECT_FALSE(set.add({0, -181}));
    EXPECT_FALSE(set.add({std::numeric_limits<double>::quiet_NaN(), 0}));
    EXPECT_TRUE(set.add({-90, 180}));
}
