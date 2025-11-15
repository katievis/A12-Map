#include "api_monitor.hpp"

#include <algorithm>
#include <unordered_map>

std::pair<std::vector<std::string>, int>
find_most_frequent_endpoints(const std::vector<std::string>& log_data) {
    std::pair<std::vector<std::string>, int> result;
    result.second = 0; 

    if (log_data.empty()) {
        return result; // { {}, 0 }
    }

    std::unordered_map<std::string, int> api_call_count;

    // Count freq
    for (const auto& ep : log_data) {
        ++api_call_count[ep];
    }

    // Find max freq
    int max_count = 0;
    for (const auto& entry : api_call_count) {
        if (entry.second > max_count) {
            max_count = entry.second;
        }
    }

    // Collect endpoints w/ max freq
    std::vector<std::string> most_frequent;
    for (const auto& entry : api_call_count) {
        if (entry.second == max_count) {
            most_frequent.push_back(entry.first);
        }
    }

    std::sort(most_frequent.begin(), most_frequent.end());

    result.first = std::move(most_frequent);
    result.second = max_count;
    return result;
}
