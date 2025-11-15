#include "api_monitor.hpp"
#include "box_optimizer.hpp"
#include "cart_analysis.hpp"
#include "customer_loyalty.hpp"

#include <cassert>
#include <string>
#include <vector>

int main() {
    // Box Fitting Optimizer
    {
        std::vector<int> weights = {10, 20, 30, 40, 50};
        int box_capacity = 70;
        auto indices = findItemsForBox(weights, box_capacity);
        //  indices 2 and 3 (30 + 40 = 70)
        assert(indices.first == 2);
        assert(indices.second == 3);
    }

    //  Products trending in Carts
    {
        std::vector<std::vector<std::string>> carts = {
            {"laptop", "mouse", "keyboard"},
            {"laptop", "mouse", "monitor"},
            {"mouse", "laptop", "webcam"}
        };

        auto common = commonProductsAcrossCarts(carts);
        //{"laptop", "mouse"} in sorted order
        assert(common.size() == 2);
        assert(common[0] == "laptop");
        assert(common[1] == "mouse");
    }

    //Customer Loyalty Tier 
    {
        auto tiers = createLoyaltyTiers();
      
        assert(getLoyaltyTier(tiers, 0) == "Bronze");
        assert(getLoyaltyTier(tiers, 499) == "Bronze");
        assert(getLoyaltyTier(tiers, 500) == "Silver");
        assert(getLoyaltyTier(tiers, 1200) == "Gold");
        assert(getLoyaltyTier(tiers, 5000) == "Platinum");
    }

    // API Endpoint Tracker 
    {
        std::vector<std::string> api_logs = {
            "/api/login",
            "/api/cart",
            "/api/checkout",
            "/api/cart",
            "/api/login",
            "/api/cart",
            "/api/login"
        };

        auto [endpoints, count] = find_most_frequent_endpoints(api_logs);

        // /api/cart and /api/login appear 3 times each
        assert(count == 3);
        assert(endpoints.size() == 2);
        // Sorted order expected: "/api/cart", "/api/login"
        assert(endpoints[0] == "/api/cart");
        assert(endpoints[1] == "/api/login");
    }

    return 0;
}
