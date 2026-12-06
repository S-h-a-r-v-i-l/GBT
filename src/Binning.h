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

std::vector<ValueCount> make_valuecount_feature(
    std::span<const double> feature
);
std::vector<double> find_feature_edges(
    std::span<const ValueCount> pairs,
    std::size_t max_bin
);
std::vector<uint8_t> bin_feature(
    const std::vector<double>& edges,
    const std::vector<double>& feature
);
std::vector<std::vector<double>> find_all_feature_edges(
    std::span<const std::vector<double>>& features,
    size_t max_bin
);
std::vector<std::vector<uint8_t>> get_binned_features(
    std::span<const std::vector<double>>& all_feature_edges,
    std::span<const std::vector<double>>& features
);