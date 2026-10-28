#include "image.hpp"
#include <vector>

typedef unsigned char uchar;

int main(void){
    Image sample("sample.png");
    Image grayscale("grayscale.png");
    Image binary_image(sample.w, sample.h, 3);

    int array[256] = {};
    for(int y=0; y < grayscale.h; y++){
        for(int x=0; x < grayscale.w; x++){
            for(int c=0; c < grayscale.ch; c++){
                uchar v = grayscale.GetPixel(y,x,c);
                array[v]++;
            }
        }
    }
    int total = 0;
    int t_total = 0;
    int T_total = 0;
    int omega1 = 0;
    int omega2 = 0;
    int omega_total = 0;
    int m1 = 0;
    int m2 = 0;
    int t = 0;
    for(int i=0; i < 256;i++){
        total += i*array[i];
        omega_total += array[i];
    }
    int mt = total / sample.w*sample.h;
    double sigma = -1;
    double max_sigma = -1;
    int best_t;
    
    for(t; t < 255; t++){
        omega1 += array[t];
        omega2 = omega_total - omega1;
        t_total += t*array[t];
        T_total = total - t_total;
        m1 = t_total/omega1;
        m2 = T_total/omega2;
        sigma = (omega1*(m1 - mt)*(m1 - mt) + omega2*(m2 - mt)*(m2 - mt)) / total;
        if(sigma > max_sigma){
            max_sigma = sigma;
            best_t = t;
        }
    }
    for (int y = 0; y < sample.h; y++) {
        for (int x = 0; x < sample.w; x++) {
                uchar v = grayscale.GetPixel(y,x,0);
                uchar out;
                if(v > best_t){
                    out = 255;
                }else{
                    out = 0;
                }
                for (int c = 0; c < 3; c++) {
                binary_image.SetPixel(y, x, c, out);
        }
    
        }
    }
    binary_image.save("binary.png");
    return 0;
}