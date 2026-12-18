class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();

        vector<long long> sumN(n + 1, 0), sumC(n + 1, 0);
        vector<long long> dp(n + 1, LLONG_MAX);

        for (int i = 0; i < n; i++) {
            sumN[i + 1] = sumN[i] + nums[i];
            sumC[i + 1] = sumC[i] + cost[i];
        }

        dp[n] = 0;

        for (int i = n - 1; i >= 0; i--) {
            for (int j = i; j < n; j++) {
                long long curr = sumN[j + 1] * (sumC[j + 1] - sumC[i])
                               + 1LL * k * (sumC[n] - sumC[i])
                               + dp[j + 1];

                dp[i] = min(dp[i], curr);
            }
        }

        return dp[0];
    }
};