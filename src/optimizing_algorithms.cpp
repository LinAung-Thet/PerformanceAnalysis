#include <iostream>
#include <vector>
#include <unordered_set>
#include <chrono>

bool Contains(const std::vector<int>& vec, int value) {
    for (const int& elem : vec) {
        if (elem == value) {
            return true;
        }
    }
    return false;
}
bool Contains(const std::unordered_set<int>& set, int value) {
    return set.find(value) != set.end();
}

void TestContainsPerformance() {
    std::unordered_set<int> set;
    std::vector<int> vec;
    long length = 10'000'000;
    int value_to_check = 5'000'000;

    for (long i = 0; i < length; ++i) {
        set.insert(i);
        vec.push_back(i);
    }

    auto start = std::chrono::high_resolution_clock::now();
    bool found_in_set = Contains(set, value_to_check);
    auto end = std::chrono::high_resolution_clock::now();
    auto duration_set = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

    std::cout << "Time taken to check in unordered_set: " << duration_set << " ms" << std::endl;
    std::cout << "The complexity of search: " << "O(1)" << std::endl;

    start = std::chrono::high_resolution_clock::now();
    bool found_in_vec = Contains(vec, value_to_check);
    end = std::chrono::high_resolution_clock::now();
    auto duration_vec = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

    std::cout << "Time taken to check in vector: " << duration_vec << " ms" << std::endl;
    std::cout << "The complexity of search: " << "O(n)" << std::endl;
}


int main()
{
    TestContainsPerformance();

    return 0;
}