/* 组合 完整题目：
给定两个整数 n 和 k，返回范围 [1, n] 中所有可能的 k 个数的组合。
你可以按 任何顺序 返回答案。

示例 1：
输入：n = 4, k = 2
输出：
[
  [2,4],
  [3,4],
  [2,3],
  [1,2],
  [1,3],
  [1,4],
]

示例 2：
输入：n = 1, k = 1
输出：[[1]]

要求：
1 <= n <= 20
1 <= k <= n

要从 1 到 n 这 n 个人里，挑出 k 个人组队

先挑第 1 个人，比如挑 1。

然后只能从 1 后面的数字里接着挑，防止出现 [1,2] 和 [2,1] 这种重复组合。

关键点：昨天是“走到哪算哪，每走一步就收集”，今天是“必须凑够 k 个人才能收集”。

如果凑够了 k 个人，就记录答案并原路返回（回溯）。
*/
#include <iostream>
#include <vector>
using namespace std;

class Solution
{
public:
    vector<vector<int>> combine(int n, int k)
    {
        vector<vector<int>> result;
        vector<int> path;
        backtrack(n, k, 1, path, result);  // 从数字1开始选
        return result;
    }

private:
    void backtrack(int n, int k, int start, vector<int>& path, vector<vector<int>>& result)
    {
        // 1.终止条件：如果当前组合的长度达到了k
        if(path.size() == static_cast<size_t>(k))
        {
            result.push_back(path);  // 收集答案
            return;  // 原路返回
        }

        // 2.遍历选择
        for(int i = start; i <= n; i++)
        {
            path.push_back(i);  // 做选择：把数字i放进当前组合

            // 递归 下次只能从i+1开始 无法回头
            backtrack(n, k, i+1, path, result);

            path.pop_back();  // 撤销选择
        }
    } 
};

int main() {
    Solution sol;
    int n = 4, k = 2;
    
    vector<vector<int>> result = sol.combine(n, k);

    cout << "所有组合如下：" << endl;
    for (const auto& subset : result) {
        cout << "[";
        for (size_t i = 0; i < subset.size(); i++) {
            cout << subset[i];
            if (i != subset.size() - 1) cout << ", ";
        }
        cout << "]" << endl;
    }

    return 0;
}