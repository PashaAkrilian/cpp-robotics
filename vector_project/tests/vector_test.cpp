#include <gtest/gtest.h>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include "myvector.hpp"
#include "mysmartptr.hpp"

// ---------- MyVector ----------

TEST(MyVectorTest, PushBackGrowsCapacity)
{
    MyVector<int> v;
    for (int i = 1; i <= 5; ++i)
        v.push_back(i * 10);
    EXPECT_EQ(v.size(), 5u);
    EXPECT_EQ(v.capacity(), 8u);
    EXPECT_EQ(v[4], 50);
}

TEST(MyVectorTest, AtThrowsOutOfRange)
{
    MyVector<int> v;
    v.push_back(1);
    EXPECT_THROW(v.at(1), std::out_of_range);
}

TEST(MyVectorTest, CopyIsIndependent)
{
    MyVector<int> a;
    a.push_back(1);
    MyVector<int> b = a;
    b[0] = 99;
    EXPECT_EQ(a[0], 1);
    EXPECT_EQ(b[0], 99);
}

TEST(MyVectorTest, SelfCopyAssignmentIsSafe)
{
    MyVector<int> a;
    a.push_back(7);
    MyVector<int> &ref = a;
    a = ref;
    EXPECT_EQ(a.size(), 1u);
    EXPECT_EQ(a[0], 7);
}

TEST(MyVectorTest, MoveConstructorTransfersOwnership)
{
    MyVector<int> b;
    b.push_back(99);
    MyVector<int> c = std::move(b);
    EXPECT_EQ(c[0], 99);
    EXPECT_EQ(c.size(), 1u);
    EXPECT_EQ(b.size(), 0u);
    EXPECT_EQ(b.capacity(), 0u);
}

TEST(MyVectorTest, MoveAssignmentReleasesOldData)
{
    MyVector<int> a;
    a.push_back(1);
    MyVector<int> b;
    b.push_back(2);
    b = std::move(a);
    EXPECT_EQ(b[0], 1);
    EXPECT_EQ(a.size(), 0u);
}

// ---------- MySmartPtr ----------

TEST(MySmartPtrTest, DereferenceAndArrow)
{
    struct Point
    {
        int x;
    };
    MySmartPtr<Point> p(new Point{3});
    EXPECT_EQ(p->x, 3);
    EXPECT_EQ((*p).x, 3);
}

TEST(MySmartPtrTest, MoveLeavesSourceEmpty)
{
    MySmartPtr<int> p(new int(42));
    MySmartPtr<int> q = std::move(p);
    EXPECT_FALSE(static_cast<bool>(p));
    EXPECT_TRUE(static_cast<bool>(q));
    EXPECT_EQ(*q, 42);
}

TEST(MySmartPtrTest, ReleaseGivesBackOwnership)
{
    MySmartPtr<int> p(new int(5));
    int *raw = p.release();
    EXPECT_FALSE(static_cast<bool>(p));
    delete raw; // sekarang kita yang bertanggung jawab
}

TEST(MySmartPtrTest, ResetReplacesAndClears)
{
    MySmartPtr<int> p(new int(1));
    p.reset(new int(2));
    EXPECT_EQ(*p, 2);
    p.reset();
    EXPECT_FALSE(static_cast<bool>(p));
}

TEST(MySmartPtrTest, CopyIsDisabledAtCompileTime)
{
    static_assert(!std::is_copy_constructible_v<MySmartPtr<int>>,
                  "copy constructor harus dilarang");
    static_assert(!std::is_copy_assignable_v<MySmartPtr<int>>,
                  "copy assignment harus dilarang");
    SUCCEED();
}