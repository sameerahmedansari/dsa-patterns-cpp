/**
 * @file two_pointers.cpp
 * @author Sameer Ahmed Ansari (@sameerahmedansari)
 * @brief Converging, partitioning, and monotonic Two Pointers patterns in C++17
 *        with verification tests and std::chrono benchmarks.
 */

#include <algorithm>
#include <cassert>
#include <chrono>
#include <iostream>
#include <vector>

namespace dsa::two_pointers {

// 1. Container With Most Water (Converging pointers)
// Time: O(N) | Space: O(1)
long long maxArea(const std::vector<int>& height) {
    size_t l = 0, r = height.empty() ? 0 : height.size() - 1;
    long long best = 0;
    while (l < r) {
        long long h = std::min(height[l], height[r]);
        best = std::max(best, h * static_cast<long long>(r - l));
        if (height[l] < height[r]) ++l;
        else --r;
    }
    return best;
}

// 2. Trapping Rain Water (Two-pointer prefix/suffix max invariant)
// Time: O(N) | Space: O(1)
long long trapRainWater(const std::vector<int>& h) {
    if (h.size() < 3) return 0;
    size_t l = 0, r = h.size() - 1;
    int leftMax = 0, rightMax = 0;
    long long water = 0;
    while (l < r) {
        if (h[l] <= h[r]) {
            leftMax = std::max(leftMax, h[l]);
            water += leftMax - h[l];
            ++l;
        } else {
            rightMax = std::max(rightMax, h[r]);
            water += rightMax - h[r];
            --r;
        }
    }
    return water;
}

// 3. Unique Triplets Summing to Zero (3Sum)
// Time: O(N^2) | Space: O(1) auxiliary
std::vector<std::vector<int>> threeSum(std::vector<int> nums) {
    std::sort(nums.begin(), nums.end());
    std::vector<std::vector<int>> res;
    const int n = static_cast<int>(nums.size());
    for (int i = 0; i < n - 2; ++i) {
        if (i > 0 && nums[i] == nums[i - 1]) continue;
        if (nums[i] > 0) break;
        int l = i + 1, r = n - 1;
        while (l < r) {
            long long sum = static_cast<long long>(nums[i]) + nums[l] + nums[r];
            if (sum < 0) ++l;
            else if (sum > 0) --r;
            else {
                res.push_back({nums[i], nums[l], nums[r]});
                while (l < r && nums[l] == nums[l + 1]) ++l;
                while (l < r && nums[r] == nums[r - 1]) --r;
                ++l;
                --r;
            }
        }
    }
    return res;
}

// 4. Dutch National Flag (3-way partitioning for values in {0, 1, 2})
// Time: O(N) | Space: O(1)
void sortColors(std::vector<int>& nums) {
    int low = 0, mid = 0, high = static_cast<int>(nums.size()) - 1;
    while (mid <= high) {
        if (nums[mid] == 0) std::swap(nums[low++], nums[mid++]);
        else if (nums[mid] == 1) ++mid;
        else std::swap(nums[mid], nums[high--]);
    }
}

}  // namespace dsa::two_pointers

int main() {
    using namespace dsa::two_pointers;

    assert(maxArea({1, 8, 6, 2, 5, 4, 8, 3, 7}) == 49);
    assert(trapRainWater({0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1}) == 6);
    assert(threeSum({-1, 0, 1, 2, -1, -4}).size() == 2);

    std::vector<int> colors{2, 0, 2, 1, 1, 0};
    sortColors(colors);
    assert((colors == std::vector<int>{0, 0, 1, 1, 2, 2}));

    constexpr int N = 1'000'000;
    std::vector<int> heights(N);
    for (int i = 0; i < N; ++i) heights[i] = (i * 53) % 1000;

    auto t0 = std::chrono::steady_clock::now();
    volatile long long trapped = trapRainWater(heights);
    auto t1 = std::chrono::steady_clock::now();

    auto us = std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count();
    std::cout << "[Two Pointers] N=" << N << " trapped=" << trapped << " time=" << us << " us\n";
    return 0;
}
