#include <iostream>
#include <cmath> 
#include <vector>
using namespace std;

vector<double> f(double x){
    double f1 = exp(x) + x - 5;
    double f2 = cbrt(x);
    return{f1, f2};
};

vector<vector<double>> R = {
    {0, 2},
    {-0.1, 0.2}
};

int main(void){
    for (int i = 0; i < 2;i++){
        double a = R[i][0], b = R[i][1];
        int count = 0;
        while(abs(b - a) > 1e-12){
            double c = (a + b) / 2;
            if(f(c)[i] < 0){
                a = c;
            }else if(f(c)[i] == 0){
                a = b = c;
                break;
            }else{
                b = c;
            }
            count++;
    }
    cout << "解の範囲は" << a << "<" << "x" << "<" << b <<"である。"<< endl;
    cout << count << "回特定にかかりました。" << endl;
    }
}