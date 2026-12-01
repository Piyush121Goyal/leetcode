class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long A = a, B = b, C = c;
        long long ab = lcm(A, B), ac = lcm(A, C), bc = lcm(B, C);
        long long abc = lcm(ab, C);

        auto count = [&](long long x) {
            return x / A + x / B + x / C - x / ab - x / ac - x / bc + x / abc;
        };

        long long lo = 1, hi = 2000000000LL;
        while (lo < hi) {
            long long mid = lo + (hi - lo) / 2;
            if (count(mid) >= n) hi = mid;
            else lo = mid + 1;
        }
        return (int)lo;
    }
};
