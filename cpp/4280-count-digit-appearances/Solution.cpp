class Solution {
public:
    int countDigitOccurrences(vector<int>& nums, int digit) {
        int count=0;
        for(int x : nums){
            while(x>0){
                int b=x%10;
                if(b==digit){
                    count++;
                }
                x/=10;
            }
        }
        return count;
    }
};