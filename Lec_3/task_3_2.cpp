#include <iostream>
#include <math.h>
#include <vector>
using namespace std;
vector<float> Vietas_formula(float a, float b, float c){
    float S = -b / a;
    float P = c / a;
    return {S, P};
}
vector<float> quadratic_equation(float S, float P){
    float D = sqrt(S*S / 4 - P);
    float x1, x2;
    if(S >= 0){
        x1 = S / 2 + D;
    }else{
        x1 = S / 2 - D;
    }
    x2 = P / x1;
    return {x1, x2};
}
int main(void){
    float a = 1, b = 10000, c = 1;
    vector<float> V = Vietas_formula(a, b, c);
    float V1 = V[0];
    float V2 = V[1];
    vector<float> A = quadratic_equation(V1, V2);
    cout << A[0] << A[1] << endl;
    return 0;
}