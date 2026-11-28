/**
 * @file sliding_window.cpp
 * @author Sameer Ahmed Ansari (@sameerahmedansari)
 * @brief Fixed and variable-size Sliding Window algorithmic patterns in C++17
 *        with built-in verification tests and std::chrono benchmarks.
 */

#include <algorithm>
#include <array>
#include <cassert>
#include <chrono>
#include <climits>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>

namespace dsa::sliding_window {

// 1. Fixed Window: Maximum sum of a contiguous subarray of size k.
// Time: O(N) | Space: O(1)
long long maxSumSubarrayK(const std::vector<int>& nums, int k) {
    if (k <= 0 || static_cast<size_t>(k) > nums.size()) return 0;
    long long windowSum = std::accumulate(nums.begin(), nums.begin() + k, 0LL);
    long long best = windowSum;
    for (size_t i = static_cast<size_t>(k); i < nums.size(); ++i) {
        windowSum += nums[i] - nums[i - k];
        best = std::max(best, windowSum);
    }
    return best;
}

// 2. Variable Window: Length of longest substring without repeating characters.
// Time: O(N) | Space: O(1) (fixed 256-ASCII lookup table)
int lengthOfLongestUniqueSubstring(const std::string& s) {
    std::array<int, 256> lastSeen;
    lastSeen.fill(-1);
    int left = 0, best = 0;
    for (int right = 0; right < static_cast<int>(s.size()); ++right) {
        unsigned char ch = static_cast<unsigned char>(s[right]);
        if (lastSeen[ch] >= left) {
            left = lastSeen[ch] + 1;
        }
        lastSeen[ch] = right;
        best = std::max(best, right - left + 1);
    }
    return best;
}

// 3. Shrinkable Window: Minimum window substring containing all chars of t.
// Time: O(|S| + |T|) | Space: O(1) (fixed 128-ASCII frequency table)
std::string minWindowSubstring(const std::string& s, const std::string& t) {
    if (t.empty() || s.size() < t.size()) return "";
    std::array<int, 128> need{};
    int required = 0;
    for (unsigned char c : t) {
        if (need[c] == 0) ++required;
        ++need[c];
    }

    int left = 0, formed = 0, bestLen = INT_MAX, bestStart = 0;
    std::array<int, 128> have{};
    for (int right = 0; right < static_cast<int>(s.size()); ++right) {
        unsigned char c = static_cast<unsigned char>(s[right]);
        ++have[c];
        if (need[c] > 0 && have[c] == need[c]) ++formed;

        while (formed == required) {
            if (right - left + 1 < bestLen) {
                bestLen = right - left + 1;
                bestStart = left;
            }
            unsigned char lc = static_cast<unsigned char>(s[left++]);
            --have[lc];
            if (need[lc] > 0 && have[lc] < need[lc]) --formed;
        }
    }
    return bestLen == INT_MAX ? "" : s.substr(bestStart, bestLen);
}

}  // namespace dsa::sliding_window

int main() {
    using namespace dsa::sliding_window;

    assert(maxSumSubarrayK({2, 1, 5, 1, 3, 2}, 3) == 9);
    assert(lengthOfLongestUniqueSubstring("abcabcbb") == 3);
    assert(minWindowSubstring("ADOBECODEBANC", "ABC") == "BANC");

    constexpr int N = 1'000'000;
    std::vector<int> data(N, 1);
    for (int i = 0; i < N; ++i) data[i] = (i * 37) % 100;

    auto t0 = std::chrono::steady_clock::now();
    volatile long long ans = maxSumSubarrayK(data, 5000);
    auto t1 = std::chrono::steady_clock::now();

    auto us = std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count();
    std::cout << "[Sliding Window] N=" << N << " result=" << ans << " time=" << us << " us\n";
    return 0;
}
