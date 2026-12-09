class Solution {
public:
    string reverseByType(string s) {
        string letters ="";
        string special ="";
        for(int i=0;i<s.length();i++){
            if(s[i]>='a' && s[i] <= 'z'){
                letters += s[i];
            } else{
                special += s[i];
            }
        }
        reverse(letters.begin(),letters.end());
        reverse(special.begin(),special.end());
        int l=0,sp=0;
        for(int i=0;i<s.length();i++){
            if(s[i] >= 'a' && s[i] <= 'z'){
                s[i]=letters[l++];
            }else{
                s[i]=special[sp++];
            }
        }
        return s;
    }
};