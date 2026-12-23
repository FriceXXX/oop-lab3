#include "geo_set.h"

#include <iostream>
#include <utility>

bool GeoCoordinate::valid() const noexcept {
    return latitude >= -90 && latitude <= 90
        && longitude >= -180 && longitude <= 180;
}

bool GeoCoordinate::operator<(const GeoCoordinate& other) const noexcept {
    return latitude < other.latitude
        || (latitude == other.latitude && longitude < other.longitude);
}

std::ostream& operator<<(std::ostream& out, const GeoCoordinate& point) {
    return out << '(' << point.latitude << ", " << point.longitude << ')';
}

GeoCoordinateSet::GeoCoordinateSet(const GeoCoordinateSet& other) {
    reserve(other.capacity_);
    for (std::size_t i = 0; i < other.size_; ++i) {
        data_[i] = other.data_[i];
    }
    size_ = other.size_;
}

GeoCoordinateSet::GeoCoordinateSet(GeoCoordinateSet&& other) noexcept {
    swap(other);
}

GeoCoordinateSet& GeoCoordinateSet::operator=(const GeoCoordinateSet& other) {
    if (this != &other) {
        GeoCoordinateSet copy(other);
        swap(copy);
    }
    return *this;
}

GeoCoordinateSet& GeoCoordinateSet::operator=(GeoCoordinateSet&& other) noexcept {
    if (this != &other) {
        GeoCoordinateSet moved(std::move(other));
        swap(moved);
    }
    return *this;
}

GeoCoordinateSet::~GeoCoordinateSet() {
    delete[] data_;
}

void GeoCoordinateSet::swap(GeoCoordinateSet& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

void GeoCoordinateSet::reserve(std::size_t capacity) {
    if (capacity <= capacity_) {
        return;
    }
    auto* expanded = new GeoCoordinate[capacity];
    for (std::size_t i = 0; i < size_; ++i) {
        expanded[i] = data_[i];
    }
    delete[] data_;
    data_ = expanded;
    capacity_ = capacity;
}

std::size_t GeoCoordinateSet::lower_bound(const GeoCoordinate& point) const noexcept {
    std::size_t first = 0;
    std::size_t last = size_;
    while (first < last) {
        const auto middle = first + (last - first) / 2;
        if (data_[middle] < point) {
            first = middle + 1;
        } else {
            last = middle;
        }
    }
    return first;
}

bool GeoCoordinateSet::add(const GeoCoordinate& point) {
    if (!point.valid()) {
        return false;
    }
    const auto index = lower_bound(point);
    if (index < size_ && data_[index] == point) {
        return false;
    }
    if (size_ == capacity_) {
        reserve(capacity_ == 0 ? 1 : 2 * capacity_);
    }
    for (auto i = size_; i > index; --i) {
        data_[i] = data_[i - 1];
    }
    data_[index] = point;
    ++size_;
    return true;
}

bool GeoCoordinateSet::remove(const GeoCoordinate& point) noexcept {
    if (!point.valid()) {
        return false;
    }
    const auto index = lower_bound(point);
    if (index == size_ || data_[index] != point) {
        return false;
    }
    for (auto i = index + 1; i < size_; ++i) {
        data_[i - 1] = data_[i];
    }
    --size_;
    return true;
}

bool GeoCoordinateSet::contains(const GeoCoordinate& point) const noexcept {
    if (!point.valid()) {
        return false;
    }
    const auto index = lower_bound(point);
    return index < size_ && data_[index] == point;
}

bool GeoCoordinateSet::operator()(const GeoCoordinate& point) const noexcept {
    return contains(point);
}

std::size_t GeoCoordinateSet::size() const noexcept {
    return size_;
}

bool GeoCoordinateSet::empty() const noexcept {
    return size_ == 0;
}

GeoCoordinateSet& GeoCoordinateSet::operator+=(const GeoCoordinate& point) {
    add(point);
    return *this;
}

GeoCoordinateSet& GeoCoordinateSet::operator-=(const GeoCoordinate& point) {
    remove(point);
    return *this;
}

void GeoCoordinateSet::append_sorted(const GeoCoordinate& point) {
    if (size_ == capacity_) {
        reserve(capacity_ == 0 ? 1 : 2 * capacity_);
    }
    data_[size_++] = point;
}

GeoCoordinateSet GeoCoordinateSet::merge(const GeoCoordinateSet& other,
                                         Operation operation) const {
    GeoCoordinateSet result;
    std::size_t left = 0;
    std::size_t right = 0;
    while (left < size_ && right < other.size_) {
        if (data_[left] < other.data_[right]) {
            if (operation != Operation::intersect) result.append_sorted(data_[left]);
            ++left;
        } else if (other.data_[right] < data_[left]) {
            if (operation == Operation::unite) result.append_sorted(other.data_[right]);
            ++right;
        } else {
            if (operation != Operation::subtract) result.append_sorted(data_[left]);
            ++left;
            ++right;
        }
    }
    if (operation != Operation::intersect) {
        while (left < size_) result.append_sorted(data_[left++]);
    }
    if (operation == Operation::unite) {
        while (right < other.size_) result.append_sorted(other.data_[right++]);
    }
    return result;
}

GeoCoordinateSet GeoCoordinateSet::operator|(const GeoCoordinateSet& other) const {
    return merge(other, Operation::unite);
}

GeoCoordinateSet GeoCoordinateSet::operator&(const GeoCoordinateSet& other) const {
    return merge(other, Operation::intersect);
}

GeoCoordinateSet GeoCoordinateSet::operator-(const GeoCoordinateSet& other) const {
    return merge(other, Operation::subtract);
}

bool GeoCoordinateSet::operator<=(const GeoCoordinateSet& other) const noexcept {
    if (size_ > other.size_) return false;
    std::size_t left = 0;
    std::size_t right = 0;
    while (left < size_ && right < other.size_) {
        if (data_[left] < other.data_[right]) return false;
        if (data_[left] == other.data_[right]) ++left;
        ++right;
    }
    return left == size_;
}

bool GeoCoordinateSet::operator==(const GeoCoordinateSet& other) const noexcept {
    if (size_ != other.size_) return false;
    for (std::size_t i = 0; i < size_; ++i) {
        if (data_[i] != other.data_[i]) return false;
    }
    return true;
}

bool GeoCoordinateSet::operator!=(const GeoCoordinateSet& other) const noexcept {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& out, const GeoCoordinateSet& set) {
    out << '{';
    for (std::size_t i = 0; i < set.size_; ++i) {
        out << (i == 0 ? " " : ", ") << set.data_[i];
    }
    return out << (set.empty() ? "}" : " }");
}
