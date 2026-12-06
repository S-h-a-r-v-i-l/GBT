#include <cmath>
#include <iostream>
#include <vector>
#include "Jet2.h"
#include "Binning.h"



int main(){
    std::cout << "Build successful \n";
    std::vector<double> feat = {1, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 4, 5, 6, 7, 8, 9, 10};
    std::vector vc_feature = make_valuecount_feature(feat);
    for(auto& vc : vc_feature){
        std::cout << vc.toString() << " ";
    }
    std::cout << "\n";
    std::vector edges = find_feature_edges(vc_feature, 3);
    for(double edge : edges){
        std::cout << std::to_string(edge) << " ";
    }
}