#pragma once
#include <string>
#include <format>

struct Jet2{
    double gradient = 0.0;
    double hessian = 0.0;

    std::string toString(){
        return std::format("Gradient: {}, Hessian: {}", gradient, hessian);
    }
};

