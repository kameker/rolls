#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <omp.h>
#include <math.h>

int roll(int max){
    return rand() % max;
}

int main(){
    srand(time(0));
    const int size = 12;
    int rolls[size] = {0,0,0,0,0,0};
    int k = 200;
    double start, end;
    #pragma omp parallel
    {
        srand(omp_get_thread_num() + time(0));
        int local_rolls[size] = {0,0,0,0,0,0,0,0,0,0,0,0};
        start = omp_get_wtime();
        #pragma omp for
            
            for (int i = 0; i < k; i++){
                local_rolls[roll(size)] += 1;
            }
            #pragma omp critical
            {
                for (int j = 0; j < size; j++){
                    rolls[j] += local_rolls[j];
                }
                end = omp_get_wtime();
            }
        
    }
    float xv = 0, Dv = 0, temp = -1;
    int m = -1;
    for (int i = 0; i < size; i++){
        printf("%d: %d - %.6f\n", i + 1, rolls[i], (float)rolls[i] / k);
        xv += (i + 1) * (float)rolls[i] / k;
    }
    for (int i = 0; i < size; i++){
        Dv +=(i + 1 - xv) * (i + 1 - xv) * (float)rolls[i] / k;
        if (rolls[i] > temp){
            temp = rolls[i];
            m = i;
        }
    }
    printf("xv: %f\n", xv);
    printf("Dv: %f\n", Dv);
    printf("Max: %d\n", m + 1);
    printf("time: %f\n", end - start);
    return 0;
}