cmake_minimum_required(VERSION 3.25)
project(CISP430)

set(CMAKE_CXX_STANDARD 17)
# ---------------------
# Google Test
# ---------------------
include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/heads/main.zip
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

set(TEST_FILES
#        Double_Link/double_link.cpp
        tst/double_link_test.cpp
        )

add_executable(tst ${TEST_FILES})

target_link_libraries(tst gtest_main)

include(GoogleTest)
gtest_discover_tests(tst)

# ---------------------

include_directories(Double_Link/)
include_directories(Linker_EX/)
include_directories(tst/)

add_executable(CISP430 main.cpp Linker_EX/linker_tst.cpp)
add_executable(DOUBLELINK Double_Link/double_link.cpp)
add_executable(Test Test/test.cpp)

add_executable(ShellSort sort/shell_sort.cpp)
add_executable(InsertionSort sort/insertion_sort.cpp)
add_executable(RadixSort sort/radix_sort.cpp)
add_executable(MergeSort sort/merge_sort.cpp)
add_executable(QuickSort sort/quick_sort.cpp)
add_executable(LinkedMergeSort sort/merge_sort_linked_list.cpp)
add_executable(AVLTree tree/AVL_tree.cpp)
add_executable(BSTree tree/BSTree.cpp)
add_executable(DoubleHashing hash/double_rehashing.cpp
        hash/perfect_hashing.cpp)
add_executable(BtoH c440t/main.cpp)
add_executable(PerfectHashing hash/perfect_hashing.cpp)