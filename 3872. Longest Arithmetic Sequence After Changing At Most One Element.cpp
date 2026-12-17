#include<bits/stdc++.h>;
using namespace std;


class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();

        if (n <= 2) return n;

        vector<int> left(n, 1), right(n, 1);

        for (int i = 1; i < n; i++) {
            if (i >= 2 &&
                (long long)nums[i] - nums[i - 1] ==
                (long long)nums[i - 1] - nums[i - 2]) {
                left[i] = left[i - 1] + 1;
            } else {
                left[i] = 2;
            }
        }

        
        for (int i = n - 2; i >= 0; i--) {
            if (i + 2 < n &&
                (long long)nums[i + 1] - nums[i] ==
                (long long)nums[i + 2] - nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            } else {
                right[i] = 2;
            }
        }

        int ans = 1;

        for (int i = 0; i < n; i++) {

            int l = (i > 0) ? left[i - 1] : 0;
            int r = (i + 1 < n) ? right[i + 1] : 0;

            ans = max(ans, l + 1);

            ans = max(ans, r + 1);

            if (i == 0 || i == n - 1)
                continue;

            long long sum =
                (long long)nums[i - 1] + nums[i + 1];

            if (sum % 2 != 0)
                continue;

            long long d =
                ((long long)nums[i + 1] - nums[i - 1]) / 2;

            int newL = l;
            int newR = r;
            if (l >= 2) {
                long long ld =
                    (long long)nums[i - 1] - nums[i - 2];

                if (ld != d)
                    newL = 1;
            }
            if (r >= 2) {
                long long rd =
                    (long long)nums[i + 2] - nums[i + 1];

                if (rd != d)
                    newR = 1;
            }

            ans = max(ans, newL + newR + 1);
        }

        return ans;
    }
};
