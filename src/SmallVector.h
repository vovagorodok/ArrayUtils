#pragma once
#include <array>
#include <type_traits>

template <typename T, std::size_t N>
class SmallVector {
 public:
    constexpr SmallVector() :
        _arr(),
        _size() {}
    template <typename... OtherT>
    constexpr SmallVector(OtherT&&... args) :
        _arr(),
        _size() {
        static_assert(sizeof...(args) <= N);
        ((_arr[_size++] = T(std::forward<OtherT>(args))), ...);
    }

    constexpr std::size_t capacity() const { return N; }
    constexpr std::size_t available() const { return N - _size; }
    constexpr std::size_t size() const { return _size; }
    constexpr bool empty() const { return !_size; }
    constexpr bool full() const { return _size >= N; }

    constexpr decltype(auto) begin() { return _arr.begin(); }
    constexpr decltype(auto) begin() const { return _arr.begin(); }
    constexpr decltype(auto) cbegin() const { return _arr.cbegin(); }
    constexpr decltype(auto) end() { return _arr.begin() + _size; }
    constexpr decltype(auto) end() const { return _arr.begin() + _size; }
    constexpr decltype(auto) cend() const { return _arr.cbegin() + _size; }

    constexpr T& at(std::size_t pos) { return _arr.at(pos); }
    constexpr const T& at(std::size_t pos) const { return _arr.at(pos); }
    constexpr T& operator[](std::size_t pos) { return _arr[pos]; }
    constexpr const T& operator[](std::size_t pos) const { return _arr[pos]; }
    constexpr T& front() { return _arr.front(); }
    constexpr const T& front() const { return _arr.front(); }
    constexpr T& back() { return _arr[_size - 1]; }
    constexpr const T& back() const { return _arr[_size - 1]; }

    constexpr void clear() {
        if constexpr (std::is_trivially_destructible_v<T>) {
            clearFast();
        } else {
            clearSafe();
        }
    }
    constexpr void clearFast() { _size = 0; }
    constexpr void clearSafe() {
        for (std::size_t pos = 0; pos < _size; pos++) {
            _arr[pos] = T{};
        }
        _size = 0;
    }
    template <typename... Args>
    constexpr bool emplace(Args&&... args) {
        if (full()) {
            return false;
        }
        _arr[_size++] = T(std::forward<Args>(args)...);
        return true;
    }
    constexpr bool push(const T& value) {
        if (full()) {
            return false;
        }
        _arr[_size++] = value;
        return true;
    }
    constexpr bool push(T&& value) {
        if (full()) {
            return false;
        }
        _arr[_size++] = std::move(value);
        return true;
    }
    template <std::size_t OtherN>
    constexpr bool push(const SmallVector<T, OtherN>& other) {
        return push(other._arr.data(), other.size());
    }
    template <std::size_t OtherN>
    constexpr bool push(const std::array<T, OtherN>& arr) {
        return push(arr.data(), arr.size());
    }
    constexpr bool push(const T* ptr, std::size_t size) {
        if (_size + size > N) {
            return false;
        }
        for (std::size_t pos = 0; pos < size; pos++) {
            _arr[_size + pos] = ptr[pos];
        }
        _size += size;
        return true;
    }
    constexpr bool operator==(const SmallVector& other) const {
        if (_size != other._size) {
            return false;
        }
        for (size_t pos = 0; pos < other.count; pos++) {
            if (_arr[pos] != other._arr[pos]) {
                return false;
            }
        }
        return true;
    }
    template <typename OtherT, std::size_t OtherN>
    friend class SmallVector;

 private:
    std::array<T, N> _arr;
    std::size_t _size;
};
