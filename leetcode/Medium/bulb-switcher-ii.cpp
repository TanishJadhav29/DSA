// Problem: Bulb Switcher II
// Platform: leetcode
// Rating/Difficulty: Medium
// Language: cpp
// Verdict: Accepted
// URL: https://leetcode.com/problems/bulb-switcher-ii/
// Solved on: 2027-01-01T11:58:08.604Z

class Solution {
public:
    int flipLights(int n, int presses) {

        if(presses == 0) return 1;

        string s1(n, '1'), s2(n, '0');
        string s3(n, '0'), s4(n, '0');

        for(int i = 0; i < n; i++) {
            if((i + 1) % 2 == 0) s2[i] = '1';
            if((i + 1) % 2 == 1) s3[i] = '1';
            if((i + 1) % 3 == 1) s4[i] = '1';
        }

        string initial(n, '1');

        auto add = [&](string a, string b) {
            for(int i = 0; i < n; i++) {
                if(b[i] == '1')
                    a[i] = (a[i] == '1' ? '0' : '1');
            }
            return a;
        };

        vector<string> v = {s1, s2, s3, s4};

        set<string> one, two, three, four;

        // One press
        for(int i = 0; i < 4; i++) {
            one.insert(add(initial, v[i]));
        }

        if(presses == 1) return one.size();

        // Two presses
        for(int i = 0; i < 4; i++) {
            for(int j = i; j < 4; j++) {
                two.insert(add(add(initial, v[i]), v[j]));
            }
        }

        if(presses == 2) return two.size();

        // Three presses
        for(int i = 0; i < 4; i++) {
            for(int j = i; j < 4; j++) {
                for(int k = j; k < 4; k++) {
                    three.insert(add(add(add(initial, v[i]), v[j]), v[k]));
                }
            }
        }

        // Four presses
        for(int i = 0; i < 4; i++) {
            for(int j = i; j < 4; j++) {
                for(int k = j; k < 4; k++) {
                    for(int l = k; l < 4; l++) {
                        four.insert(add(add(add(add(initial, v[i]), v[j]), v[k]), v[l]));
                    }
                }
            }
        }

        if(presses % 2 == 0) {
            two.insert(four.begin(), four.end());
            return two.size();
        }

        one.insert(three.begin(), three.end());

        return one.size();
    }
};