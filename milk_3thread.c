#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>

/* ===== Shared Variables ===== */
volatile int flag[3] = {0, 0, 0};
volatile int turn = 0;
volatile int milk = 0;

/* ===== Entry Protocol ===== */
void enter_cs(int i) {
    int j;

    flag[i] = 1;
    turn = (i + 1) % 3;

    while (1) {
        int can_enter = 1;

        for (j = 0; j < 3; j++) {
            if (j != i && flag[j] == 1 && turn == j) {
                can_enter = 0;
            }
        }

        if (can_enter)
            break;
    }
}

/* ===== Exit Protocol ===== */
void exit_cs(int i) {
    flag[i] = 0;
}

/* ===== Thread Function ===== */
void* buyer(void* arg) {
    int id = *(int*)arg;

    enter_cs(id);

    usleep(rand() % 50);

    if (milk == 0) {
        milk = 1;
    }

    usleep(rand() % 50);

    exit_cs(id);

    return NULL;
}

/* ===== Test Harness ===== */
int main() {
    pthread_t t[3];
    int ids[3] = {0, 1, 2};

    int zero_buyers = 0;

/* ===== Exit Protocol ===== */
void exit_cs(int i) {
    flag[i] = 0;   
}

/* ===== Thread Function ===== */ 
void* buyer(void* arg) {
    int id = *(int*)arg;

    enter_cs(id);

    usleep(rand() % 50);
    
    if (milk == 0) {
        milk = 1;
    }

    usleep(rand() % 50);
        
    exit_cs(id);
        
    return NULL;
}
             
/* ===== Test Harness ===== */
int main() {
    pthread_t t[3];   
    int ids[3] = {0, 1, 2};
     
    int zero_buyers = 0;
    int one_buyer = 0;
    int multiple_buyers = 0;   

    srand(time(NULL));
 
    for (int iter = 0; iter < 10000; iter++) {
        milk = 0;
        flag[0] = flag[1] = flag[2] = 0;
    
        for (int i = 0; i < 3; i++)
            pthread_create(&t[i], NULL, buyer, &ids[i]);

        for (int i = 0; i < 3; i++)
            pthread_join(t[i], NULL);
    
        if (milk == 0)
            zero_buyers++;
        else if (milk == 1)
            one_buyer++;
        else
            multiple_buyers++;
    }
    
    printf("0 buyers: %d\n", zero_buyers);
    printf("1 buyer (correct): %d\n", one_buyer);
    printf(">1 buyers (ERROR): %d\n", multiple_buyers);

    return 0;
}
