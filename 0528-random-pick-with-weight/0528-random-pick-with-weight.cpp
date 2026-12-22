
class Solution {
public:
    vector<int> prefix;
    int totalSum;
    mt19937 gen{random_device{}()};

    Solution(vector<int>& w) {
        totalSum = 0;

        for (int i = 0; i < w.size(); i++) {
            totalSum += w[i];
            prefix.push_back(totalSum);
        }
    }

    int pickIndex() {
        uniform_int_distribution<int> dist(1, totalSum);

        int target = dist(gen);

        return lower_bound(prefix.begin(), prefix.end(), target)
               - prefix.begin();
    }
};
