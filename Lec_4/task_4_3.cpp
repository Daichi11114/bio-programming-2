#include "image.hpp"
#include <vector>
using namespace std;

typedef unsigned char uchar;

vector<double> hist(256,0);
vector<double> potential(256,0);
vector<double> cdf(256,0);
vector<double> s(256,0);


int main(void){
    Image stap("stap.png");
    Image hist_stap(stap.w,stap.h,3);
    for(int y = 0; y < stap.h; y++){
        for(int x = 0; x < stap.w; x++){
                uchar v = stap.GetPixel(y,x,0);
                hist[v]++;
        }
    }
    int N_total = 0;
    for(int i = 0; i < hist.size(); i++){
        N_total += hist[i];
    }
    for(int k = 0; k < hist.size(); k++){
        potential[k] = hist[k] / N_total;
    }
    cdf[0] = potential[0];
    for(int k = 1; k < hist.size(); k++){
        cdf[k] = cdf[k-1] + potential[k];
        s[k] = cdf[k]*255;
    }

    for(int y=0; y < stap.h; y++){
        for(int x=0; x < stap.w; x++){
            uchar v = stap.GetPixel(y,x,0);
            uchar new_v = s[v];
            for(int c = 0; c < 3; c++){
                hist_stap.SetPixel(y,x,c,new_v);
            }
        }
    }
    hist_stap.save("hist_stap.png");

    return 0;
}
