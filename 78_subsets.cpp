/* 78 子集 完整题目：
给你一个整数数组 nums ，数组中的元素 互不相同 。返回该数组所有可能的子集（幂集）。
解集 不能 包含重复的子集。你可以按 任意顺序 返回解集。

示例 1：
输入：nums = [1,2,3]
输出：[[],[1],[2],[1,2],[3],[1,3],[2,3],[1,2,3]]

示例 2：
输入：nums = [0]
输出：[[],[0]]

假设有 [1, 2, 3] 三个人。
你要组队，规则是：只能往后选，不能回头选（防止组出 [1,2] 和 [2,1] 这种重复队伍）
一开始，空队伍 []，直接算作一个答案。
选 1，队伍变成 [1]，算作一个答案。然后继续往后，选 2 变成 [1,2]，选 3 变成 [1,2,3]。
1 开头的队伍选完了，退回来。把 1 踢掉，换成选 2，队伍变成 [2]，算作一个答案。继续往后选 3，变成 [2,3]。
退回来，换选 3，变成 [3]。
结束
*/
#include <iostream>
#include <vector>
using namespace std;

class Solution
{
public:
    vector<vector<int>> subsets(vector<int>& nums)
    {
        vector<vector<int>> result;  // 装所有子集
        vector<int> path;  // 当前正在凑的子集

        // 从第0个位置开始选
        backtrack(nums, 0, path, result);   // 这里对应了start一开始是0
        return result;
    }

private:
    // 核心回溯函数
    // start 的作用：控制 for 循环的起点，保证只往后选，不往前选
    void backtrack(vector<int>& nums, int start, vector<int>& path, vector<vector<int>>& result)
    {
        // 进来第一件事：把当前path存下来
         // 因为空集、单元素、双元素……全都要
         result.push_back(path);  // 第一步path是空集 也要塞进去

         // 从start开始遍历 一直到最后
         for(size_t i =start; i < nums.size(); i++)
         {
            // 做选择
            path.push_back(nums[i]);   // 选中当前数字 比如一开始选了nums[0] 也就是1 path变成[1]

            // 递归：下一次只能从i+1开始选 不能回头
            backtrack(nums, i+1, path, result);

            // 撤销选择（回溯）
            path.pop_back();  // 撤销选择。一层的分支走完了，比如把 1 从队伍里踢出去，把位置腾出来，让 for 循环去尝试选下一个数字 
         }   
     }    
};

// 测试主函数
int main() 
{
    Solution sol;
    vector<int> nums = {1, 2, 3};
    
    vector<vector<int>> result = sol.subsets(nums);

    cout << "所有子集如下：" << endl;
    // 使用 auto 避免类型警告
    for (const auto& subset : result) 
    {
        cout << "[";
        for (size_t i = 0; i < subset.size(); i++) 
        {
            cout << subset[i];
            if (i != subset.size() - 1) cout << ", ";
        }
        cout << "]" << endl;
    }

    return 0;
}