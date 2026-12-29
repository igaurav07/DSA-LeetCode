#include <algorithm>
#include <vector>
using namespace std;

int dp[1 << 22];
int vis[1 << 22];
int timer = 0;

class Solution {
    int n;
    int prereq[22];
    int sc[22];

    int dfs(int mask, int pos, int ready) {
        if (pos > n) return 0;
        if (vis[mask] == timer) return dp[mask];
        vis[mask] = timer;

        int best = 0;
        int cur = ready;
        while (cur) {
            int i = __builtin_ctz(cur);
            int bit = 1 << i;
            cur ^= bit;

            int nextMask = mask | bit;
            // sirf i ko lene se jo naye nodes unlock honge unhe check karo
            int nextReady = ready ^ bit;
            // faster way: precompute mask of nodes that have i as prerequisite? 
            // Yahan direct simple check se bhi low-level overhead kam rehta hai
            int val = pos * sc[i] + dfs(nextMask, pos + 1, nextReady);
            if (val > best) best = val;
        }
        return dp[mask] = best;
    }

public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        this->n = n;
        if (edges.empty()) {
            sort(score.begin(), score.end());
            int ans = 0;
            for (int i = 0; i < n; i++) ans += score[i] * (i + 1);
            return ans;
        }

        for (int i = 0; i < n; i++) {
            prereq[i] = 0;
            sc[i] = score[i];
        }
        for (auto& e : edges) {
            prereq[e[1]] |= (1 << e[0]);
        }

        timer++;
        // Bottom-up with global array + fast bitwise iteration
        int full = (1 << n) - 1;
        dp[0] = 0;
        vis[0] = timer;

        // Track reachable masks via a small queue/array
        int total = 1 << n;
        for (int mask = 0; mask < total; mask++) {
            if (vis[mask] != timer) continue;
            int cur = dp[mask];
            int pos = __builtin_popcount(mask) + 1;
            int avail = full ^ mask;

            while (avail) {
                int i = __builtin_ctz(avail);
                int bit = 1 << i;
                avail ^= bit;

                if ((prereq[i] & mask) == prereq[i]) {
                    int nxt = mask | bit;
                    int val = cur + pos * sc[i];
                    if (vis[nxt] != timer || val > dp[nxt]) {
                        vis[nxt] = timer;
                        dp[nxt] = val;
                    }
                }
            }
        }
        return dp[full];
    }
};