#include <iostream>
#include <vector>
#include <unordered_map>

int main() {
    std::vector<int> nums = {1, 2, 3, 2, 1, 1, 4};

    // 哈希表：key=元素值，value=出现次数
    // 左边是key，右边是value(频率)
    std::unordered_map<int, int> freq;

    // 遍历一遍 vector
    for (int x : nums) {
        freq[x]++;  // 如果 x 不存在，会自动初始化为 0，然后 +1
    }

    // 输出结果
    for (const auto& [num, count] : freq) {
        std::cout << num << " 出现了 " << count << " 次\n";
    }

    return 0;
}