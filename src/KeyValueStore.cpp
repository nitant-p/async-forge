#include "async_forge/KeyValueStore.hpp"

using namespace std;

namespace async_forge {

void KeyValueStore::set(const string& key, const string &value) {
    lock_guard<mutex> guard{mutex_};
    values_[key] = value;
}

optional<string> KeyValueStore::get(const string& key) const {
    lock_guard<mutex> guard{mutex_};
    auto it = values_.find(key);
    if (it == values_.end()) return nullopt;
    return it->second;
}

bool KeyValueStore::erase(const std::string& key) {
    lock_guard<mutex> guard{mutex_};
    auto it = values_.find(key);
    if (it == values_.end()) return false;

    values_.erase(it);
    return true;
}

bool KeyValueStore::exists(const std::string& key) const {
    lock_guard<mutex> guard{mutex_};
    auto it = values_.find(key);
    if (it == values_.end()) return false;
    return true;
}

} // namespace async_forge
