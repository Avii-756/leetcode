class Solution {
public:
    int smallestAbsent(vector<int>& nums) {
        long long sum=0;
        for(int i=0;i<nums.size();i++){
            sum+=nums[i];
        }
        double avg=(double)sum/nums.size();
        int x=max(1,(int)floor(avg)+1);
        while(true){
            bool found=false;
            for(int y : nums){
                if(y==x){
                    found=true;
                    break;
                }
            }
            if(!found){
                return x;
            }
            x++;
        }
    }
};