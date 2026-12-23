#include <string>
#include <vector>
using namespace std;

class Solution {
    bool isVowel(char c) {
        return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
    }

    int atMost(const string& s, int k) {
        int n = s.size();
        int left = 0, distinct = 0, count = 0;
        vector<int> freq(26, 0);

        for (int right = 0; right < n; right++) {
            if (!isVowel(s[right])) {
                fill(freq.begin(), freq.end(), 0);
                distinct = 0;
                left = right + 1;
                continue;
            }

            int idx = s[right] - 'a';
            if (freq[idx] == 0) distinct++;
            freq[idx]++;

            while (distinct > k) {
                int lIdx = s[left] - 'a';
                freq[lIdx]--;
                if (freq[lIdx] == 0) distinct--;
                left++;
            }

            count += right - left + 1;
        }

        return count;
    }

public:
    int countVowelSubstrings(string word) {
        return atMost(word, 5) - atMost(word, 4);
    }
};