#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <omp.h>
#include <math.h>

int roll(int max){
    return rand() % max;
}

int roll6(){
    return rand() % 6;
}

int main(){
    const int size = 11;
    int rolls[size] = {0,0,0,0,0,0,0,0,0,0,0};
    int k = INT_MAX;
    double start, end;
    #pragma omp parallel
    {
        srand(omp_get_thread_num() + time(0));
        int local_rolls[size] = {0,0,0,0,0,0,0,0,0,0,0};
        start = omp_get_wtime();
        #pragma omp for
            
            for (int i = 0; i < k; i++){
                local_rolls[roll6() + roll6()] += 1;
            }
            #pragma omp critical
            {
                for (int j = 0; j < size; j++){
                    rolls[j] += local_rolls[j];
                }
            }
        end = omp_get_wtime();
    }
    float xv = 0, Dv = 0, temp = -1;
    int m = -1;
    for (int i = 0; i < size; i++){
        printf("%d: %d - %.6f\n", i + 2, rolls[i], (float) rolls[i] / k);
        xv += (i + 2) * rolls[i];
    }
    xv /= k;
    for (int i = 0; i < size; i++){
        Dv += pow(i + 2 - xv,2) * rolls[i];
        if (rolls[i] > temp){
            temp = rolls[i];
            m = i;
        }
    }
    Dv /= k;
    printf("\n");
    printf("xv: %f\n", xv);
    printf("Dv: %f\n", Dv);
    printf("RealD: %f\n", Dv * k / (k - 1));
    printf("AVG SQ: %f\n",sqrt( Dv * k / (k - 1)));
    printf("Max: %d\n", m + 1);
    printf("time: %f\n", end - start);
    return 0;
}