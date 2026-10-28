#include "image.hpp"

typedef unsigned char uchar;

int main(void){
    Image sample("sample.png");
    Image grayscale_image(sample.w, sample.h, 3);

    for(int y=0; y < sample.h; y++){
        for(int x=0; x < sample.w; x++){
            int color = 0;
            for(int c=0; c < sample.ch; c++){
                uchar v = sample.GetPixel(y,x,c);
                color = color + v;
            }
            uchar v_ = color / 3;
            for(int i=0; i < sample.ch;i++){
                grayscale_image.SetPixel(y,x,i,v_);
            }
        }
    }
    grayscale_image.save("grayscale.png");

    return 0;
}