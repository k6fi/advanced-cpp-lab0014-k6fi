#include "project/set.h"

#include <algorithm>
#include <stdexcept>

Set::Set() = default;

bool Set::empty() const noexcept {
    return elements_.empty();
}

std::size_t Set::size() const noexcept {
    return elements_.size();
}

bool Set::contains(int value) const {
    return containsInternal(value);
}

bool Set::insert(int value) {
    if (contains(value)) {
        return false;
    }
    elements_.push_back(value);
    return true;
}

bool Set::erase(int value) {
    auto it = std::find(elements_.begin(), elements_.end(), value);
    if (it != elements_.end()) {
        elements_.erase(it);
        return true;
    }
    return false;
}

void Set::clear() {
    elements_.clear();
}

std::vector<int> Set::toVector() const {
    
    std::vector<int> result = elements_;
    std::sort(result.begin(), result.end());
    return result;
}

bool Set::isSubsetOf(const Set& other) const {
    for (const auto& value : elements_) {
        if (!other.contains(value)) {
            return false;
        }
    }
    return true;
}

bool Set::equals(const Set& other) const {
    if (size() != other.size()) {
        return false;
    }
    for (const auto& value : elements_) {
        if (!other.contains(value)) {
            return false;
        }
    }
    return true;
}

Set Set::unionWith(const Set& other) const {
    Set result = *this;
    for (const auto& value : other.elements_) {
        result.insert(value);
    }
    return result;
}

Set Set::intersectionWith(const Set& other) const {
    Set result;
    for (const auto& value : elements_) {
        if (other.contains(value)) {
            result.insert(value);
        }
    }
    return result;
}

Set Set::difference(const Set& other) const {
    Set result;
    for (const auto& value : elements_) {
        if (!other.contains(value)) {
            result.insert(value);
        }
    }
    return result;
}

bool Set::containsInternal(int value) const {
    return std::find(elements_.begin(), elements_.end(), value) != elements_.end();
}
