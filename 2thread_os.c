#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define ITERATIONS 1000000

// Shared variables
volatile int flag[2] = {0, 0};
volatile int turn = 0;
volatile int milk = 0;   // 0 = no milk, 1 = milk bought

void *buy_milk(void *arg) {
    int id = *(int *)arg;
    int other = 1 - id;

    // ENTRY SECTION (Solution #3 - flag + turn)
    flag[id] = 1;
    turn = other;
    while (flag[other] && turn == other) { // busy wait
    }

    // CRITICAL SECTION
    if (milk == 0) { // artificial context switch (optional, for testing)
        usleep(rand() % 50);
        milk = 1;
    }

    // EXIT SECTION
    flag[id] = 0;

    return NULL;
}

int main() {
    pthread_t t1, t2;
    int id1 = 0;
    int id2 = 1;

    long correct = 0;
    long no_buyer = 0;
    long two_buyers = 0;

    for (int i = 0; i < ITERATIONS; i++) { // reset shared variables
        milk = 0;
        flag[0] = 0;
        flag[1] = 0;
        turn = 0;

        pthread_create(&t1, NULL, buy_milk, &id1);
        pthread_create(&t2, NULL, buy_milk, &id2);

        pthread_join(t1, NULL);
        pthread_join(t2, NULL);

        // analyze result
        if (milk == 1)
            correct++;
        else if (milk == 0)
            no_buyer++;
        else
            two_buyers++;
    }

    printf("=== 2 Thread Too Much Milk Task ===\n\n");
    printf("Total Iterations : %d\n", ITERATIONS);
    printf("Correct: %ld\n", correct);
    printf("No buyer: %ld\n", no_buyer);
    printf("Two buyers: %ld\n\n", two_buyers);
    printf("Program finished.\n");

    return 0;
}
