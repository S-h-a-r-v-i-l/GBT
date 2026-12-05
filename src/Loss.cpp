#include "Jet2.h"
#include <vector>
#include <cmath>
#include <cassert>

std::vector<Jet2> calcJets(const std::vector<double>& y_pred, const std::vector<double>& y){
    assert(y_pred.size() == y.size());
    std::vector<Jet2> retVec;
    retVec.reserve(y.size());
    for(size_t i = 0; i < y.size(); i++){
        double residual = y_pred[i] - y[i];
        double gradient = std::tanh(residual);
        retVec.push_back(Jet2{gradient, 1 - gradient * gradient});
    }
    return retVec;
}