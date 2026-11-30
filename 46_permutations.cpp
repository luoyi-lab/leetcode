/* 全排列 完整题目
给定一个不含重复数字的数组 nums ，返回其 所有可能的全排列 。你可以 按任意顺序 返回答案

示例 1：
输入：nums = [1,2,3]
输出：[[1,2,3],[1,3,2],[2,1,3],[2,3,1],[3,1,2],[3,2,1]]

示例 2：
输入：nums = [0,1]
输出：[[0,1],[1,0]]

示例 3：
输入：nums = [1]
输出：[[1]]

思路：什么是“回溯”？
想象你在玩一个“抽卡填坑”的游戏。
桌上有 3 张牌：1、2、3。你有 3 个空坑。
第一个坑，你可以放 1、2 或 3。
假设你放了 1。接下来第二个坑，你只能在剩下的 2 和 3 里挑。
假设你放了 2。第三个坑，你只能放 3。
坑填满了！ 你得到了一个答案 [1, 2, 3]。记录在小本本上。
关键动作来了（回溯）：你现在必须把第三个坑里的 3 拿回来（撤销选择），退回到第二个坑。
退回到第二个坑后，你发现刚才放了 2，现在你可以改放 3，再去第三个坑放 2，得到 [1, 3, 2]。
然后再拿回来，退回到第一个坑，换放 2 试试...
“往前试探 -> 记录答案 -> 撤销选择，退回上一步 -> 再尝试别的分支”，这就是回溯！

需要准备三个变量：
path：记录当前已经填好的坑（比如当前的 [1, 2]）
used：记录哪些数字已经被用过了（防止同一层重复选同一个数字）
result：最终收集所有完整排列的大本子
*/
#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
    // 主函数，接收原数组 nums，返回所有排列组合
    vector<vector<int>> permute(vector<int>& nums) // 二维数组 大的result里面装了若干个小path
    {
        vector<vector<int>> result; // 最终的大结果集（装所有小本本）
        vector<int> path;           // 当前正在走的路径（当前排列）
        vector<bool> used(nums.size(), false); // 标记数组：记录哪些数字被用过了
        // 和 nums 一样长的布尔数组，全是 false。
        // 比如 nums 是 [1, 2, 3]，used 就是 [false, false, false]。代表这三个数字目前都没被用过
        
        // 开始递归
        backtrack(nums, used, path, result);
        return result;
    }

private:
    // 核心递归（回溯）函数
    void backtrack(vector<int>& nums, vector<bool>& used, vector<int>& path, vector<vector<int>>& result) 
    {
        
        // 1. 终止条件：如果 path 的长度等于原数组长度，说明坑填满了
        if (path.size() == nums.size()) 
        {
            result.push_back(path); // 收集这个答案，存进大结果集
            return;                 // 原路返回，准备撤销选择
        }

        // 2. 遍历所有的选择
        for (size_t i = 0; i < nums.size(); i++) 
        {
            // 如果这个数字之前已经被用过了，直接跳过（剪枝）
            if (used[i] == true) continue;

            // --- 做选择 ---
            used[i] = true;           // 标记为已使用
            path.push_back(nums[i]);  // 把这个数字放进当前路径里

            // 递归进入下一层  带着刚才做的选择，进入下一层，继续填下一个坑
            backtrack(nums, used, path, result);

            // --- 撤销选择（回溯的核心） ---
            path.pop_back();          // 把刚才放进路径的数字弹出来
            used[i] = false;          // 撤销标记，让下一次循环可以重新用
        }
    }
};

// ==========================================
// 测试主函数
// ==========================================
int main() {
    Solution sol;
    
    // 构造测试用例
    vector<int> nums = {1, 2, 3};
    
    // 调用全排列函数
    vector<vector<int>> result = sol.permute(nums);

    // 打印结果
    cout << "全排列结果如下：" << endl;
    for (size_t i = 0; i < result.size(); i++) {
        cout << "[";
        for (size_t j = 0; j < result[i].size(); j++) {
            cout << result[i][j];
            if (j != result[i].size() - 1) cout << ", ";
        }
        cout << "]" << endl;
    }

    return 0;
}