#include <stdio.h>

int mutex = 1;   
int full = 0;      
int empty = 5;     

void wait(int *s) {
    (*s)--;   
}

void signal(int *s) {
    (*s)++;    
}

void producer() {
    if (mutex == 1 && empty > 0) {
        wait(&mutex);
        signal(&full);
        wait(&empty);

        printf("\nProducer produced 1 item");
        printf("\nItems in buffer = %d\n", full);

        signal(&mutex);
    } else {
        printf("\nBuffer is FULL! Producer cannot add.\n");
    }
}

void consumer() {
    if (mutex == 1 && full > 0) {
        wait(&mutex);
        wait(&full);
        signal(&empty);

        printf("\nConsumer consumed 1 item");
        printf("\nItems left in buffer = %d\n", full);

        signal(&mutex);
    } else {
        printf("\nBuffer is EMPTY! Consumer cannot remove.\n");
    }
}

int main() {
    int choice;

    printf("\nProducer–Consumer Simulation\n");

    do {
        printf("\n-----------------------------------");
        printf("\n1. Produce\n2. Consume\n3. Exit\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                producer();
                break;

            case 2:
                consumer();
                break;

            case 3:
                printf("\nExiting...\n");
                break;

            default:
                printf("\nInvalid choice!\n");
        }

    } while (choice != 3);

    return 0;
}
