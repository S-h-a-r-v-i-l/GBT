#pragma once
#include <format>
#include <string>
#include <vector>
#include <span>

struct ValueCount{
    double value;
    size_t count;

    const std::string toString(){
        return std::format("({}, {})", value, count);
    }
};

std::vector<ValueCount> make_valuecount_feature(std::span<const double> feature);
std::vector<double> find_feature_edges(std::span<const ValueCount> pairs, std::size_t max_bin);
