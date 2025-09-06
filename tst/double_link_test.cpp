#include <gtest/gtest.h>
//#include "../Double_Link/double_link.cpp"
#include <string>

TEST(DoubleLinked_Test, Actions) {
    EXPECT_TRUE("abc" < "ABC");
    EXPECT_TRUE("ABC" == "ABC");
    EXPECT_TRUE(("Yezhi" < "Zhi"));
    EXPECT_TRUE("Yz" < "YZ");
    EXPECT_FALSE("Yz" == "YZ");
    EXPECT_FALSE("Abbbb" > "z");
//    DoubleLinkedList list;
//    list.add("a");
//    list.remove("a");
//    list.remove("a");
//    list.add("a");
//    list.add("b");
//    list.add("c");
//    list.remove("c");
//    list.remove("b");
//    list.remove("a");
}