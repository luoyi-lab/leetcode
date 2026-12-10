/* 不同路径 完整题目：
一个机器人位于一个 m x n 网格的左上角。

机器人每次只能向下或者向右移动一步。机器人试图达到网格的右下角。
问总共有多少条不同的路径？

示例 1：

输入：m = 3, n = 7
输出：28

示例 2：
输入：m = 3, n = 2
输出：3

解释：从左上角开始，总共有 3 条路径可以到达右下角。
1. 向右 -> 向下 -> 向下
2. 向下 -> 向下 -> 向右
3. 向下 -> 向右 -> 向下

示例 3：
输入：m = 7, n = 3
输出：28

示例 4：
输入：m = 3, n = 3
输出：6

这是动态规划DP里最简经典的二维网格问题

假设你是一个机器人，站在网格的终点右下角，即最后一步。回头看，你上一步只有两种可能：

从上面那个格子往下走一步。
从左边那个格子往右走一步。

所以，走到终点的路径总数 = 走到上面格子的路径数 + 走到左边格子的路径数。
这就是状态转移方程：dp[i][j] = dp[i-1][j] + dp[i][j-1]
*/
#include <iostream>
#include <vector>
using namespace std;

class Solution
{
public:
    int uniquePaths(int m, int n)
    {
        // 1.创建二维dp数组 m行n列 初始值设为0
        // dp[i][j] 表示走到第 i 行第 j 列的路径数
        vector<vector<int>> dp(m, vector<int>(n, 0));
        //vector<int>(n, 0)创建一个包含 n 个格子的动态数组
        //vector<vector<int>> dp  创建一个包含m个 vector<int>(n, 0) 的大篮子

        // 2.初始化边界 第一行和第一列只能有一种走法 即一直向右/一直向下
        for(int i = 0; i < m; i++) dp[i][0] = 1;  // 第一列
        for(int j = 0; j < n; j++) dp[0][j] = 1;  // 第一行

        // 3.从(1,1)开始遍历网格
        for(int i = 1; i < m; i++)
        {
            for(int j = 1; j < n; j++)
            {
                // 核心公式：上面格子过来的路径数 + 左边格子过来的路径数
                dp[i][j] = dp[i - 1][j] + dp[i][j - 1];
            }
        }

        // 4.返回终点（m-1,n-1）的路径数
        return dp[m-1][n-1];
    }
};

int main() {
    Solution sol;
    cout << "m=3, n=7 的输出: " << sol.uniquePaths(3, 7) << endl; // 期望 28
    cout << "m=3, n=2 的输出: " << sol.uniquePaths(3, 2) << endl; // 期望 3
    return 0;
}