#include "cart_analysis.hpp"

#include <algorithm>
#include <unordered_map>

std::vector<std::string>
commonProductsAcrossCarts(const std::vector<std::vector<std::string>>& carts) {
    std::vector<std::string> result;

    if (carts.empty()) {
        return result;
    }

    std::unordered_map<std::string, int> product_count;
    int num_carts = static_cast<int>(carts.size());

    // Counts how many carts each product appears in
    for (const auto& cart : carts) {
        for (const auto& product : cart) {
            ++product_count[product];
        }
    }

    
    for (const auto& entry : product_count) {
        if (entry.second == num_carts) {
            result.push_back(entry.first);
        }
    }

    std::sort(result.begin(), result.end());
    return result;
}
