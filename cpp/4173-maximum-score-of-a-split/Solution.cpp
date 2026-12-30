class Solution {
public:
    long long maximumScore(vector<int>& nums) {
        int n = nums.size();
        long long total = 0;
        for (int x : nums) {
            total += x;
        }
        long long rightSum = nums[n - 1];
        int suffixMin = nums[n - 1];
        long long ans = LLONG_MIN;
        for (int i = n - 2; i >= 0; i--) {
            long long prefixSum = total - rightSum;
            long long score = prefixSum - suffixMin;
            ans = max(ans, score);
            rightSum += nums[i];
            suffixMin = min(suffixMin, nums[i]);
        }
        return ans;
    }
};