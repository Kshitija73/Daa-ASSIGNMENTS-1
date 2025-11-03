#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Item {
    string name;
    int weight;
    int utility;
    int priority;  // Lower number = higher priority
};

int main() {
    int W = 50;  // Maximum weight capacity of truck

    // Define the relief items
    vector<Item> items = {
        {"Medicines", 10, 60, 1},
        {"Water Bottles", 20, 100, 1},
        {"Blankets", 30, 120, 2},
        {"Food Packets", 15, 90, 1},
        {"Tents", 25, 80, 2}
    };

    int n = items.size();

    // DP table: (n+1) x (W+1)
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));

    // Build DP table
    for (int i = 1; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            if (items[i - 1].weight <= w) {
                // Either include or exclude item
                dp[i][w] = max(items[i - 1].utility + dp[i - 1][w - items[i - 1].weight],
                               dp[i - 1][w]);
            } else {
                dp[i][w] = dp[i - 1][w];
            }
        }
    }
    int maxUtility = dp[n][W];

    // Trace back to find selected items
    int w = W;
    vector<Item> selectedItems;
    for (int i = n; i > 0 && maxUtility > 0; i--) {
        if (maxUtility != dp[i - 1][w]) {
            selectedItems.push_back(items[i - 1]);
            maxUtility -= items[i - 1].utility;
            w -= items[i - 1].weight;
        }
    }

    // Output
    cout << " Earthquake Relief Loading \n";

    cout << "Truck Capacity: " << W << " kg\n\n";

    cout << "Selected Items:\n";
    int totalWeight = 0;
    int totalUtility = 0;
    for (auto &it : selectedItems) {
        cout << " - " << it.name 
             << " (Weight: " << it.weight 
             << " kg, Utility: " << it.utility << ")\n";
        totalWeight += it.weight;
        totalUtility += it.utility;
    }

    cout << "\nTotal Weight: " << totalWeight << " kg\n";
    cout << "Total Utility: " << totalUtility << "\n";


    return 0;
}
