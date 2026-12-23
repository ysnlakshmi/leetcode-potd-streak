class Solution {
public:
    long long appealSum(string s) {
        long long total = 0;
        long long n = s.length();
        vector<int> last(26, -1);

        for (int i = 0; i < n; ++i) {
            int c = s[i] - 'a';
            total += (long long)(i - last[c]) * (n - i);
            last[c] = i;
        }

        return total;
    }
};
