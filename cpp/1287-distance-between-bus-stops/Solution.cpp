class Solution {
public:
    int distanceBetweenBusStops(vector<int>& distance, int start, int destination) {
        int clockwise=0,total=0;
        for(int i=0;i<distance.size();i++){
            total+=distance[i];
        }
        int i=start;
        while(i!=destination){
            clockwise+=distance[i];
            i=(i+1)%distance.size();
        }
        int anticlock=total-clockwise;
        return min(clockwise,anticlock);
    }
};