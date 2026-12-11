/* 最长公共子序列 完整题目：
给定两个字符串 text1 和 text2，返回这两个字符串的最长 公共子序列 的长度。如果不存在 公共子序列 ，返回 0 。
一个字符串的 子序列 是指这样一个新的字符串：它是由原字符串在不改变字符的相对顺序的情况下删除某些字符（也可以不删除任何字符）后组成的新字符串。

例如，"ace" 是 "abcde" 的子序列，但 "aec" 不是 "abcde" 的子序列。

两个字符串的 公共子序列 是这两个字符串所共同拥有的子序列。

示例 1：
输入：text1 = "abcde", text2 = "ace" 
输出：3  
解释：最长公共子序列是 "ace" ，它的长度为 3 。

示例 2：
输入：text1 = "abc", text2 = "abc"
输出：3

示例 3：
输入：text1 = "abc", text2 = "def"
输出：0

*/
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

class Solution
{
public:
    int longestCommonSubsequence(string text1, string text2)
    {
        int m = text1.length();
        int n = text2.length();

        // 1. 创建一个 (m+1) x (n+1) 的二维表格，全填 0
         // dp[i][j] 代表 text1 前 i 个字符 和 text2 前 j 个字符 的最长公共子序列长度
         vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

         // 2.从 1 开始遍历，因为 0 代表空串，空串的 LCS 是 0，已经初始化好了
         for(int i = 1; i <= m; i++)
         {
            for(int j = 1; j <= n; j++)
            {
                if(text1[i-1] == text2[j-1])
                {
                    dp[i][j] = dp[i-1][j-1] + 1;
                }
                else
                {
                    dp[i][j] = max(dp[i-1][j], dp[i][j-1]);
                }
            }
         }
         return dp[m][n];
    }
};

int main() {
    Solution sol;
    
    // 示例 1
    string text1 = "abcde", text2 = "ace";
    cout << "示例1 最长公共子序列长度: " << sol.longestCommonSubsequence(text1, text2) << endl; // 期望 3

    // 示例 2
    string text3 = "abc", text4 = "abc";
    cout << "示例2 最长公共子序列长度: " << sol.longestCommonSubsequence(text3, text4) << endl; // 期望 3

    // 示例 3
    string text5 = "abc", text6 = "def";
    cout << "示例3 最长公共子序列长度: " << sol.longestCommonSubsequence(text5, text6) << endl; // 期望 0

    return 0;
}
