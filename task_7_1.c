#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void){
    const int loop = 65536, n = 8192;
    float a[n], b[n], c[n], d[n];
    float ib[n], id[n];

    for(int i=0; i<n; i++){
        a[i] = (float)random() / (float)RAND_MAX;
        b[i] = (float)random() / (float)RAND_MAX + 0.1f;
        c[i] = (float)random() / (float)RAND_MAX;
        d[i] = (float)random() / (float)RAND_MAX + 0.1f;

        ib[i] = 1.0f / b[i];
        id[i] = 1.0f / d[i];
    }

    clock_t start, end;
    double sum;
    start = clock();
    sum = 0.0;
    for(int i=0; i<loop; i++){
        for(int j=0; j<n;j++){
            sum += a[j]*ib[j]*c[j]*id[j];
        }
    }
    end = clock();
    printf("sum1 = %f\n", (float)sum);
    printf("time1: %f\n", (double)(end - start)/CLOCKS_PER_SEC);

    return 0;
}

/*
1.最適化していない場合：sum1 = 748698880.000000   time1: 0.782776
2.最適化した場合：sum1 = 748698880.000000   time1: 0.288526
3.最適化せず除算しなかった場合：sum1 = 748698880.000000 time1: 0.782965
4.最適化して除算しなかった場合：sum1 = 748698880.000000 time1: 0.287914
*/