#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long max1 = 0, max2 = 0;
        
        for (int num : nums) {
            long long abs_val = abs((long long)num);
            if (abs_val > max1) {
                max2 = max1;
                max1 = abs_val;
            } else if (abs_val > max2) {
                max2 = abs_val;
            }
        }
        
        return max1 * max2 * 100000LL;
    }
};
