#include <iostream>
#include <vector>
#include "Jet2.h"
using namespace std;

vector<Jet2> calcJets(const vector<double>& y_pred, const vector<double>& y);

int main(){
    cout << "Build successful \n";
    vector<double> y = {.8, 1.2, 1.0, .20, .45};
    vector<double> y_pred = {.7, .8, .9, .2, .43};
    vector<Jet2> calculatedVals = calcJets(y_pred, y);
    for(auto cval : calculatedVals){
        cout << cval.toString() << "\n";
    }
}