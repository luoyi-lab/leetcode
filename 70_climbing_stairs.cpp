/* 70 爬楼梯  完整题目：
给你 n 阶楼梯，每次可以爬 1 或 2 阶。有多少种不同的方法可以爬到楼顶？

f(n) = f(n-1) + f(n-2)，f(1)=1, f(2)=2

假设你要爬到第 3 层，你有几种走法？
从第 1 层直接跨 2 步上来。
从第 2 层跨 1 步上来。
所以，到达第 3 层的方法数 = 到达第 1 层的方法数 + 到达第 2 层的方法数

必须用动态规划（自底向上），记录下来算过的值，只算一次
*/
#include <iostream>
#include <vector>
using namespace std;

class Solution
{
public:
    int climbStairs(int n)
    {
        if (n <= 2) return n;  // 一层楼一种方法 两层楼两种方法 直接返回边界 因为还没有满足斐波那契数列的三个数字

        vector<int> dp(n + 1);  // 开一个大小为n+1的数组
        dp[1] = 1;  // 一层楼只有一种方法
        dp[2] = 2;  // 两层楼只有两种方法

        // 从第三层开始 每一层是前两层之和
        for(int i = 3; i <= n; i++)
        {
            dp[i] = dp[i-2] + dp[i-1];
        }

        return dp[n];
    }
};

int main()
{
    Solution SOL;
    cout << SOL.climbStairs(10) <<endl;
    cout << SOL.climbStairs(15) <<endl;
    cout << SOL.climbStairs(20) <<endl;

    return 0;
}