using namespace std;

class Solution {
    long long gcd(long long x, long long y) {
        return y == 0 ? x : gcd(y, x % y);
    }

    long long lcm(long long x, long long y, long long lim) {
        long long q = x / gcd(x, y);
        return q > lim / y ? lim + 1 : q * y;
    }

public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long l = 1, r = 2000000000LL;
        long long ab = lcm(a, b, r), bc = lcm(b, c, r), ac = lcm(a, c, r), abc = lcm(ab, c, r);

        while (l < r) {
            long long m = l + (r - l) / 2;
            long long cnt = m / a + m / b + m / c - m / ab - m / bc - m / ac + m / abc;
            if (cnt >= n) r = m;
            else l = m + 1;
        }
        return (int)l;
    }
};