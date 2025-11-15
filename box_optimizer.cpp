#include "box_optimizer.hpp"

#include <unordered_map>

std::pair<int, int> findItemsForBox(const std::vector<int>& item_weights,
                                    int box_capacity) {
    // value -> index
    std::unordered_map<int, int> weight_index;

    for (int i = 0; i < static_cast<int>(item_weights.size()); ++i) {
        int w = item_weights[i];
        int remaining = box_capacity - w;

        auto it = weight_index.find(remaining);
        if (it != weight_index.end()) {
            int idx1 = it->second;
            int idx2 = i;
            if (idx1 > idx2) {
                std::swap(idx1, idx2);
            }
            return {idx1, idx2};
        }

        // record first for a given weight
        if (weight_index.find(w) == weight_index.end()) {
            weight_index[w] = i;
        }
    }

    return {-1, -1};
}
