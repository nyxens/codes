#include <iostream>
#include <vector>
using namespace std;
vector<int> buildLps(const string &pattern){
    int n = pattern.size();
    vector<int> lps(n,0);
    int len = 0;
    int i = 1;
    while (i < n){
        if(pattern[i] == pattern[len]){
            len++;
            lps[i] = len;
            i++;
        }else{
            if(len != 0)
                len = lps[len-1];
            else{
                lps[i] = 0;
                i++;
            }
        }
    }
    return lps;
}
void KMP(const string &text, const string &pattern){
    vector<int> lps = buildLps(pattern);
    int i = 0;
    int j = 0;
    while(i < text.size()){
        if(text[i] == pattern[j]){
            i++;
            j++;
        }
        if(j == pattern.size()){
            cout << "pattern found at index : " << (i-j) << endl;
            j = lps[j-1];
        }else if(i < text.size() && text[i] != pattern[j]){
            if(j != 0)
                j = lps[j-1];
            else
                i++;
        }
    }
}
int main(){
    string text = "ABABABCABABABCABABABC";
    string pattern = "ABABABC";
    KMP(text,pattern);
    return 0;
}