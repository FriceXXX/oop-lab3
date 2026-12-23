#pragma once

#include <cstddef>
#include <iosfwd>

struct GeoCoordinate {
    double latitude = 0.0;
    double longitude = 0.0;

    bool valid() const noexcept;
    bool operator==(const GeoCoordinate&) const noexcept = default;
    bool operator<(const GeoCoordinate& other) const noexcept;
};

std::ostream& operator<<(std::ostream& out, const GeoCoordinate& point);

class GeoCoordinateSet {
public:
    GeoCoordinateSet() noexcept = default;
    GeoCoordinateSet(const GeoCoordinateSet& other);
    GeoCoordinateSet(GeoCoordinateSet&& other) noexcept;
    GeoCoordinateSet& operator=(const GeoCoordinateSet& other);
    GeoCoordinateSet& operator=(GeoCoordinateSet&& other) noexcept;
    ~GeoCoordinateSet();

    std::size_t size() const noexcept;
    bool empty() const noexcept;
    bool add(const GeoCoordinate& point);
    bool remove(const GeoCoordinate& point) noexcept;
    bool contains(const GeoCoordinate& point) const noexcept;
    bool operator()(const GeoCoordinate& point) const noexcept;

    GeoCoordinateSet& operator+=(const GeoCoordinate& point);
    GeoCoordinateSet& operator-=(const GeoCoordinate& point);
    GeoCoordinateSet operator|(const GeoCoordinateSet& other) const;
    GeoCoordinateSet operator&(const GeoCoordinateSet& other) const;
    GeoCoordinateSet operator-(const GeoCoordinateSet& other) const;

    bool operator<=(const GeoCoordinateSet& other) const noexcept;
    bool operator==(const GeoCoordinateSet& other) const noexcept;
    bool operator!=(const GeoCoordinateSet& other) const noexcept;

    friend std::ostream& operator<<(std::ostream& out, const GeoCoordinateSet& set);

private:
    enum class Operation { unite, intersect, subtract };

    void reserve(std::size_t capacity);
    void append_sorted(const GeoCoordinate& point);
    void swap(GeoCoordinateSet& other) noexcept;
    std::size_t lower_bound(const GeoCoordinate& point) const noexcept;
    GeoCoordinateSet merge(const GeoCoordinateSet& other, Operation operation) const;

    GeoCoordinate* data_ = nullptr;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;
};
