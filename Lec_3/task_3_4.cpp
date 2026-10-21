#include <iostream>
#include <cmath> 
#include <vector>
using namespace std;

vector<vector<double>> f(double x){
    double f1 = exp(x) + x - 5;
    double df1 = exp(x) + 1;
    double f2 = cbrt(x);
    double df2 = 1 / (3 * cbrt(x) * cbrt(x));

    return{
        {f1, df1},
        {f2, df2}
    };
};
vector<double> x = {
    {0, -0.1}
};

int main(void){
    for(int i = 0;i < 2;i++){
        int count = 1;
        while(abs(f(x[i])[i][0]/f(x[i])[i][1]) > 1e-12){
            x[i] = x[i] - (f(x[i])[i][0]/f(x[i])[i][1]);
            count++;
        }
        cout << "解は" << x[i] <<"である。"<< endl;
        cout << count << "回特定にかかりました。" << endl;
    }
    
}

//結果の考察
//f1はニュートン法を用いると5倍以上の速度で解を求めることができたが、f2は値が収束せず発散し結果を求めることができなかった。
//f2が求められなかった原因を探る。x(n+1) = x(n) - (f(x(n))/df(x(n))) = x(n) - (x^(1/3)(n)/ (1/(3*x^(2/3)(n)))) = x(n) - 3*x(n) = -2x(n)という結果が得られる。
//そのため初期値に-0.1を入れることで、f2ではx(n)がnが大きくなるにつれ発散してしまった。また、double型は2＾1024が扱える最大ビット数のため1029回までしかcount回数は増えなかったことが推測される。
//逆にf1は微分を進めていくとexpしか残らないため考えやすい問題となっていたのだろう。
