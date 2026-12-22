
class Solution {
public:
    int minDeletion(std::string s, int k) {
        std::vector<int> freq(26, 0);
        for (char c : s) {
            freq[c - 'a']++;
        }

        std::sort(freq.begin(), freq.end());

        int deletions = 0;
        for (int i = 0; i < 26 - k; i++) {
            deletions += freq[i];
        }

        return deletions;
    }
};