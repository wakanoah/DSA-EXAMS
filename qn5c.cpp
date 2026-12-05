#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
 
struct Item {
    std::string name;
    int weight;
    int value;
};
 
struct Result {
    int maximumValue;
    int totalWeight;
    std::vector<std::string> selectedItems;
};
 
Result solveKnapsack(const std::vector<Item>& items, int capacity) {
    if (capacity < 0)
        throw std::invalid_argument("Capacity cannot be negative");
 
    for (const Item& item : items) {
        if (item.weight < 0 || item.value < 0)
            throw std::invalid_argument("Weight and value must be non-negative");
    }
 
    const int n = static_cast<int>(items.size());
    std::vector<std::vector<int>> dp(
        n + 1, std::vector<int>(capacity + 1, 0)
    );
 
    // Fill the DP table one item at a time.
    for (int i = 1; i <= n; ++i) {
        int weight = items[i - 1].weight;
        int value = items[i - 1].value;
 
        for (int w = 0; w <= capacity; ++w) {
            dp[i][w] = dp[i - 1][w]; // option 1: do not take item
 
            if (weight <= w) {
                int take = dp[i - 1][w - weight] + value;
                if (take > dp[i][w])
                    dp[i][w] = take;
            }
        }
    }
 
    // Work backwards through the table to find selected items.
    Result result{dp[n][capacity], 0, {}};
    int remaining = capacity;
 
    for (int i = n; i >= 1; --i) {
        if (dp[i][remaining] != dp[i - 1][remaining]) {
            const Item& item = items[i - 1];
            result.selectedItems.push_back(item.name);
            result.totalWeight += item.weight;
            remaining -= item.weight;
        }
    }
 
    std::reverse(result.selectedItems.begin(), result.selectedItems.end());
    return result;
}
 
int main() {
    std::vector<Item> items = {
        {"A - Maize flour", 6, 30},
        {"B - Blankets", 3, 14},
        {"C - Medical kits", 4, 16},
        {"D - Water tablets", 2, 9}
    };
 
    const int capacity = 10;
    Result answer = solveKnapsack(items, capacity);
 
    std::cout << "Maximum value: " << answer.maximumValue << '\n';
    std::cout << "Total weight: " << answer.totalWeight << " tonnes\n";
    std::cout << "Selected consignments:\n";
    for (const std::string& name : answer.selectedItems)
        std::cout << "- " << name << '\n';
    return 0;
}
