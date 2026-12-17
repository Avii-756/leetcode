class Solution {
public:
    vector<int> maxScoreIndices(vector<int>& nums) {
        vector<int> ans;
        int count_1=0;
        for(int x : nums){
            if(x==1){
                count_1++;
            }
        }
        int score=count_1;
        int maxScore=score;
        ans.push_back(0);
        for(int i=0;i<nums.size();i++){
            if(nums[i]==0){
                score++;
            }else{
                score--;
            }
            if(score>maxScore){
                maxScore=score;
                ans.clear();
                ans.push_back(i+1);
            }else if(score==maxScore){
                ans.push_back(i+1);
            }
        }
        return ans;
    }
};