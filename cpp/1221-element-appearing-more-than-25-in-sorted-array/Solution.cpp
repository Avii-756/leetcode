class Solution {
public:
    int findSpecialInteger(vector<int>& arr) {
        int n = arr.size();
        int candidates[] = {
            arr[n/4],
            arr[n/2],
            arr[3*n/4]
        };
        for(int x : candidates) {
            int first = lower_bound(arr.begin(), arr.end(), x) - arr.begin();
            int last = upper_bound(arr.begin(), arr.end(), x) - arr.begin();
            if(last - first > n/4) {
                return x;
            }
        }
        return -1;
    }
};