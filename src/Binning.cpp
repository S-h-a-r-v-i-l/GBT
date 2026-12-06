#include "Binning.h"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <limits>
#include <numeric>

std::vector<ValueCount> make_valuecount_feature(std::span<const double> feature){
    assert(!std::ranges::any_of(feature, [](double x) {
        return std::isnan(x);
    }));
    if(feature.empty()) return {};

    std::vector<double> sorted_feature(feature.begin(), feature.end());
    std::sort(sorted_feature.begin(), sorted_feature.end());

    std::vector<ValueCount> ret_vec;

    double last_val = sorted_feature[0];
    size_t start_index = 0;
    for(size_t i = 0; i < sorted_feature.size(); i++){
        double curr_val = sorted_feature[i];
        if(last_val != curr_val){
            ret_vec.push_back(ValueCount{last_val, i - start_index});
            start_index = i;
            last_val = curr_val;
        }
    }
    ret_vec.push_back(ValueCount{last_val, sorted_feature.size() - start_index});
    return ret_vec;
}

std::vector<double> find_feature_edges(std::span<const ValueCount> pairs, std::size_t max_bin){
    assert(max_bin != 0);
    assert(!pairs.empty());
    if(pairs.size() <= max_bin){
        std::vector<double> edges;
        for(size_t i = 0; i < pairs.size() - 1; i++){
            edges.push_back(std::midpoint(pairs[i].value, pairs[i+1].value));
        }
        edges.push_back(std::numeric_limits<double>::infinity());
        return edges;
    }  

    size_t total_rows = std::accumulate(
        pairs.begin(),
        pairs.end(),
        std::size_t{0},
        [](size_t acc, const ValueCount& pair){
            return acc + pair.count;
        }
    );

    double target = static_cast<double>(total_rows)/max_bin;
    std::vector<bool> is_big(pairs.size());
    size_t big_rows = 0;
    size_t num_big = 0;
    for(size_t i = 0; i < pairs.size(); i++){
        if(static_cast<double>(pairs[i].count) >= target){
            is_big[i] = 1;
            big_rows += pairs[i].count;
            num_big++;
        }
    }
    assert(num_big <= max_bin);
    size_t rows_left = total_rows - big_rows;
    size_t bins_left = max_bin - num_big;
    assert(bins_left != 0);
    target = static_cast<double>(rows_left)/bins_left;

    size_t bin_count = 0;
    std::vector<double> edges;
    for(size_t i = 0; i < pairs.size() - 1; i++){
        bin_count += pairs[i].count;
        if(!is_big[i]) rows_left -= pairs[i].count;
        bool should_close = static_cast<double>(bin_count) >= target || is_big[i] || (is_big[i + 1] && static_cast<double>(bin_count) >= std::fmax(1.0, target/2));
        if(should_close){
            edges.push_back(std::midpoint(pairs[i].value, pairs[i+1].value));
            bin_count = 0;
            if(bins_left != 0 && !is_big[i]){
                --bins_left;
                if(bins_left > 0) target = static_cast<double>(rows_left)/bins_left;
            }
            if(edges.size() >= max_bin - 1) break;
        }
    }
    edges.push_back(std::numeric_limits<double>::infinity());
    return edges;
}