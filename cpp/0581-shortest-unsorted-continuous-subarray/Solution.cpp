class Solution {
public:
    int findUnsortedSubarray(vector<int>& nums) {
        int n = nums.size();
        int left = -1, right = -1;
        for(int i = 0; i < n - 1; i++) {
            if(nums[i] > nums[i + 1]) {
                left = i;
                break;
            }
        }
        if(left == -1){
            return 0;
        }
        for(int i = n - 1; i > 0; i--) {
            if(nums[i] < nums[i - 1]) {
                right = i;
                break;
            }
        }
        int mini = nums[left];
        int maxi = nums[left];
        for(int i = left; i <= right; i++) {
            mini = min(mini, nums[i]);
            maxi = max(maxi, nums[i]);
        }
        while(left > 0 && nums[left - 1] > mini) {
            left--;
        }
        while(right < n - 1 && nums[right + 1] < maxi) {
            right++;
        }
        return right - left + 1;
    }
};