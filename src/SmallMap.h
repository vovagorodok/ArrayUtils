#pragma once
#include <array>
#include <utility>
#include <algorithm>
#include <optional>

template <typename Key, typename Value, std::size_t N>
class SmallMap {
 public:
    constexpr SmallMap() :
        _arr() {}
    constexpr SmallMap(std::array<std::pair<Key, Value>, N> arr) :
        _arr(arr) {}
    constexpr SmallMap(std::initializer_list<std::pair<Key, Value>> list) :
        _arr() {
        std::copy(list.begin(), list.end(), _arr.begin());
    }
    constexpr std::size_t size() const { return N; }
    constexpr decltype(auto) begin() const { return _arr.begin(); }
    constexpr decltype(auto) cbegin() const { return _arr.cbegin(); }
    constexpr decltype(auto) end() const { return _arr.end(); }
    constexpr decltype(auto) cend() const { return _arr.cend(); }

    constexpr decltype(auto) find(const Key& key) {
        return std::find_if(_arr.begin(), _arr.end(), [&key](const auto& pair) { return pair.first == key; });
    }
    constexpr decltype(auto) find(const Key& key) const {
        return std::find_if(_arr.begin(), _arr.end(), [&key](const auto& pair) { return pair.first == key; });
    }
    constexpr decltype(auto) findByKey(const Key& key) {
        return std::find_if(_arr.begin(), _arr.end(), [&key](const auto& pair) { return pair.first == key; });
    }
    constexpr decltype(auto) findByKey(const Key& key) const {
        return std::find_if(_arr.begin(), _arr.end(), [&key](const auto& pair) { return pair.first == key; });
    }
    constexpr decltype(auto) findByValue(const Value& value) {
        return std::find_if(_arr.begin(), _arr.end(), [&value](const auto& pair) { return pair.second == value; });
    }
    constexpr decltype(auto) findByValue(const Value& value) const {
        return std::find_if(_arr.begin(), _arr.end(), [&value](const auto& pair) { return pair.second == value; });
    }
    constexpr std::optional<Value> findValueByKey(const Key& key) const {
        const auto search = findByKey(key);
        if (search != _arr.end()) {
            return search->second;
        }
        return std::nullopt;
    }
    constexpr std::optional<Key> findKeyByValue(const Value& value) const {
        const auto search = findByValue(value);
        if (search != _arr.end()) {
            return search->first;
        }
        return std::nullopt;
    }
    bool operator==(const SmallMap<Key, Value, N>& other) const { return _arr == other._arr; }

 private:
    std::array<std::pair<Key, Value>, N> _arr;
};
