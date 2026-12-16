
class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();

        vector<int> left(n, 1), right(n, 1);

        // Longest non-decreasing subarray ending at i
        for (int i = 1; i < n; i++) {
            if (nums[i] >= nums[i - 1]) {
                left[i] = left[i - 1] + 1;
            }
        }

        // Longest non-decreasing subarray starting at i
        for (int i = n - 2; i >= 0; i--) {
            if (nums[i] <= nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        int ans = 1;

        // Consider replacing each element
        for (int i = 0; i < n; i++) {
            int len = 1;

            if (i > 0) {
                len += left[i - 1];
            }

            if (i < n - 1) {
                len += right[i + 1];
            }

            // Both sides must be compatible
            if (i > 0 && i < n - 1 &&
                nums[i - 1] > nums[i + 1]) {
                len = 1 + max(left[i - 1], right[i + 1]);
            }

            ans = max(ans, len);
        }

        return ans;
    }
};
