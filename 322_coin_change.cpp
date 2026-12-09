/* 零钱兑换 完整题目：
给你一个整数数组 coins ，表示不同面额的硬币；以及一个整数 amount ，表示总金额。
计算并返回可以凑成总金额所需的 最少的硬币个数 。如果没有任何一种硬币组合能组成总金额，返回 -1 。
你可以认为每种硬币的数量是无限的。

示例 1：
输入：coins = [1, 2, 5], amount = 11
输出：3
解释：11 = 5 + 5 + 1

示例 2：
输入：coins = [2], amount = 3
输出：-1

示例 3：
输入：coins = [1], amount = 0
输出：0

假设你要凑出金额 11。你手里有 1、2、5 三种硬币。
你凑出 11 的最后一步，可能是：
用了一张 1 块的，那说明你之前已经凑出了 10 块。
用了一张 2 块的，那说明你之前已经凑出了 9 块。
用了一张 5 块的，那说明你之前已经凑出了 6 块。

因为题目要求“最少硬币个数”，所以你要在这三种情况里选一个硬币数最少的：
dp[11] = min(dp[10] + 1, dp[9] + 1, dp[6] + 1)

也就是：dp[i] = min(dp[i - coin] + 1)
*/
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class Solution
{
public:
    int coinChange(vector<int>& coins, int amount)
    {
        //创建一个 dp 数组，长度为 amount + 1（因为要包含 0 到 amount）
         // 初始值全部设为 amount + 1（代表无穷大，凑不出来）
         vector<int> dp(amount + 1, amount + 1);

        // 凑金额为0 只需要0个硬币
        dp[0] = 0;

        // 外层循环：遍历所有金额，从 1 凑到 amount
        for(int i = 1; i <= amount; i++)
        {
            // 内层循环 遍历所有硬币面额
            for(size_t j = 0; j < coins.size(); j++)
            {
                // 如果当前硬币面额小于等于我们要凑的金额
                if(coins[j] <= i)
                {
                    // 状态转移方程：取最小方案
                    dp[i] = min(dp[i], dp[i - coins[j]] + 1);
                }
            }
        }
        // 如果最后结果还是 amount + 1，说明凑不出来，返回 -1
        return dp[amount] == amount + 1 ? -1 : dp[amount];
    }
};

int main() {
    Solution sol;
    
    // 示例 1
    vector<int> coins1 = {1, 2, 5};
    int amount1 = 11;
    cout << "示例1 最少硬币数: " << sol.coinChange(coins1, amount1) << endl; // 期望 3

    // 示例 2
    vector<int> coins2 = {2};
    int amount2 = 3;
    cout << "示例2 最少硬币数: " << sol.coinChange(coins2, amount2) << endl; // 期望 -1

    // 示例 3
    vector<int> coins3 = {1};
    int amount3 = 0;
    cout << "示例3 最少硬币数: " << sol.coinChange(coins3, amount3) << endl; // 期望 0

    return 0;
}