
#include <bits/stdc++.h>
using namespace std;

int longestGoodSubsequence(vector<int>& nums, int k) {
    int n = nums.size();

   
    vector<vector<int>> dp(n, vector<int>(k + 1, 1));

    int ans = 1;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {

            for (int changes = 0; changes <= k; changes++) {

                if (nums[i] == nums[j]) {
                    dp[i][changes] = max(
                        dp[i][changes],
                        dp[j][changes] + 1
                    );
                }
                else if (changes > 0) {
                    dp[i][changes] = max(
                        dp[i][changes],
                        dp[j][changes - 1] + 1
                    );
                }

                ans = max(ans, dp[i][changes]);
            }
        }
    }

    return ans;
}

int main() {
    int n, k;

    cout << "Enter n and k: ";
    cin >> n >> k;

    vector<int> nums(n);

    cout << "Enter array elements: ";
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }

    int result = longestGoodSubsequence(nums, k);

    cout << "Longest Good Subsequence Length: "
         << result << endl;

    return 0;
}
