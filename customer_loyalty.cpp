#include "customer_loyalty.hpp"

#include <iterator>

std::map<int, std::string> createLoyaltyTiers() {
    std::map<int, std::string> tiers;
    tiers[0]    = "Bronze";
    tiers[500]  = "Silver";
    tiers[1000] = "Gold";
    tiers[2000] = "Platinum";
    return tiers;
}

std::string getLoyaltyTier(const std::map<int, std::string>& tiers, int score) {
    if (tiers.empty()) {
        return "";
    }

    // largest key <= score.
    auto it = tiers.lower_bound(score);

    if (it == tiers.begin()) {
        // score is <= first key
        return it->second;
    }

    if (it == tiers.end()) {
        // score greater than all keys
        auto last = tiers.end();
        --last;
        return last->second;
    }

    if (it->first == score) {
        // match
        return it->second;
    }

    // > score → go back one steptd::pr
    auto prev_it = std::prev(it);
    return prev_it->second;
}
