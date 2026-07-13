#pragma once

#include <mutex>
#include <optional>
#include <string>
#include <unordered_map>

namespace async_forge {

class KeyValueStore {
public:
    void set(const std::string& key, const std::string &value);
    std::optional<std::string> get(const std::string& key) const;
    bool erase(const std::string& key);
    bool exists(const std::string& key) const;

private:
    mutable std::mutex mutex_;
    std::unordered_map<std::string, std::string> values_;
};

} // namespace async_forge
