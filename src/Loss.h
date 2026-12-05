#pragma once
#include <vector>
#include "Jet2.h"

std::vector<Jet2> calcJets(const std::vector<double>& y_pred,
                           const std::vector<double>& y);