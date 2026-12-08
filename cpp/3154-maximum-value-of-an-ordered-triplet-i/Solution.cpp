class Solution {
public:
    long long maximumTripletValue(vector<int>& nums) {
        long long val;
        long long maxVal=-1;
        for(int i=0;i<nums.size();i++){
            for(int j=i+1;j<nums.size();j++){
                for(int k=j+1;k<nums.size();k++){
                    val=1LL*(nums[i]-nums[j])*nums[k];
                    maxVal=max(val,maxVal);
                }
            }
        }
        if(maxVal<0){
            return 0;
        }
        return maxVal;
    }
};