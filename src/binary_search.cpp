/**
 * @file binary_search.cpp
 * @author Sameer Ahmed Ansari (@sameerahmedansari)
 * @brief Lower/Upper bound, Rotated Sorted Array search, and Binary Search on Answer
 *        in C++17 with verification tests and std::chrono benchmarks.
 */

#include <algorithm>
#include <cassert>
#include <chrono>
#include <iostream>
#include <numeric>
#include <vector>

namespace dsa::binary_search {

// 1. Classic Lower Bound (first index with nums[i] >= target)
// Time: O(log N) | Space: O(1)
int lowerBound(const std::vector<int>& nums, int target) {
    int lo = 0, hi = static_cast<int>(nums.size());
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] < target) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

// 2. Search in Rotated Sorted Array (distinct elements)
// Time: O(log N) | Space: O(1)
int searchRotated(const std::vector<int>& nums, int target) {
    int lo = 0, hi = static_cast<int>(nums.size()) - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] == target) return mid;
        if (nums[lo] <= nums[mid]) {
            if (nums[lo] <= target && target < nums[mid]) hi = mid - 1;
            else lo = mid + 1;
        } else {
            if (nums[mid] < target && target <= nums[hi]) lo = mid + 1;
            else hi = mid - 1;
        }
    }
    return -1;
}

// 3. Binary Search on Answer: Minimum capacity to ship packages within D days.
// Time: O(N log(sum(weights))) | Space: O(1)
long long shipWithinDays(const std::vector<int>& weights, int days) {
    long long lo = *std::max_element(weights.begin(), weights.end());
    long long hi = std::accumulate(weights.begin(), weights.end(), 0LL);

    auto canShip = [&](long long cap) {
        int usedDays = 1;
        long long load = 0;
        for (int w : weights) {
            if (load + w > cap) {
                ++usedDays;
                load = 0;
            }
            load += w;
        }
        return usedDays <= days;
    };

    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (canShip(mid)) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}

}  // namespace dsa::binary_search

int main() {
    using namespace dsa::binary_search;

    assert(lowerBound({1, 2, 4, 4, 7, 9}, 4) == 2);
    assert(searchRotated({4, 5, 6, 7, 0, 1, 2}, 0) == 4);
    assert(shipWithinDays({1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, 5) == 15);

    constexpr int N = 2'000'000;
    std::vector<int> sorted(N);
    std::iota(sorted.begin(), sorted.end(), 0);

    auto t0 = std::chrono::steady_clock::now();
    long long acc = 0;
    for (int q = 0; q < 100'000; ++q) {
        acc += lowerBound(sorted, (q * 19) % N);
    }
    auto t1 = std::chrono::steady_clock::now();

    auto us = std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count();
    std::cout << "[Binary Search] 100k queries on N=" << N << " checksum=" << acc << " time=" << us << " us\n";
    return 0;
}
