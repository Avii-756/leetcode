class Solution {
public:
    long long perfectPairs(vector<int>& nums) {
        vector<long long> arr;
        for (int x : nums) {
            arr.push_back(abs((long long)x));
        }
        sort(arr.begin(), arr.end());
        long long count = 0;
        int j = 0;
        int n = arr.size();
        for (int i = 0; i < n; i++) {
            while (j < n && arr[j] <= 2 * arr[i]) {
                j++;
            }
            count += j - i - 1;
        }
        return count;
    }
};