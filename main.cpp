
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<long long> a(n + 2);
    a[0] = 1;
    a[n + 1] = 1;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
    }

    if (n == 0) {
        cout << 0 << endl;
        return 0;
    }

    vector<vector<long long>> dp(n + 2, vector<long long>(n + 2, 0));

    for (int len = 1; len <= n; ++len) {
        for (int i = 1; i <= n - len + 1; ++i) {
            int j = i + len - 1;
            for (int k = i; k <= j; ++k) {
                long long left_val = (i == 1) ? 1 : a[i - 1];
                long long right_val = (j == n) ? 1 : a[j + 1];
                
                // Wait, the problem says:
                // 如果只剩一张卡牌，那么点燃后获得的就是它的价值。
                // 如果这是第一张牌，那么点燃后获得的就是它和下一张卡牌的价值的乘积
                // 如果是最后一张，那么点燃后获得的就是它和上一张卡牌的价值的乘积
                // a_{i-1} * a_i * a_{i+1}
                
                // Let's re-read carefully.
                // a_{i-1} * a_i * a_{i+1}
                // If only one card left: a_i
                // If first card: a_i * a_{i+1}
                // If last card: a_{i-1} * a_i
                
                // This is exactly what a[i-1] * a[i] * a[i+1] would give if we define a[0] = 1 and a[n+1] = 1
                // when those cards are NOT present.
                
                // In interval DP, dp[i][j] is the max value from cards i to j.
                // When card k is the LAST one to be burned in the interval [i, j]:
                // The cards to its left (i to k-1) have already been burned.
                // The cards to its right (k+1 to j) have already been burned.
                // So when k is burned, its current neighbors are the cards that were 
                // originally at i-1 and j+1.
                
                long long current_val = a[k];
                if (i > 1) current_val *= a[i - 1];
                if (j < n) current_val *= a[j + 1];
                
                dp[i][j] = max(dp[i][j], dp[i][k - 1] + dp[k + 1][j] + current_val);
            }
        }
    }

    cout << dp[1][n] << endl;

    return 0;
}
