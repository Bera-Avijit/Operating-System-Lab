#include <stdio.h>
#include <stdlib.h>


int rc = 0;   
int w = 0;      
int mutex = 1;  
int db = 1;     


void wait(int *s) { 
    if (*s > 0) *s = *s - 1; 
}

void signal(int *s) { 
    *s = *s + 1; 
}


void reader() {
    if (w == 1) {
        printf("A writer is currently writing!\n");
        printf("Do you want to STOP the writer and start reading? (y/n): ");
        char c; 
        scanf(" %c", &c);

        if (c == 'y' || c == 'Y') {
            printf("Writer stopped.\n");
            w = 0;
            signal(&db);
        } else {
            printf("Read request cancelled.\n");
            return;
        }
    }

    wait(&mutex);
    rc++;
    printf("Reader %d started reading.\n", rc);

    if (rc == 1)
    {
        wait(&db);
    }

    signal(&mutex);
}


void writer() {
    if (rc > 0) {
        printf("%d reader(s) are currently reading!\n", rc);
        printf("Do you want to STOP all readers and start writing? (y/n): ");
        char c; 
        scanf(" %c", &c);

        if (c == 'y' || c == 'Y') {
            printf("All readers stopped.\n");
            rc = 0;
            signal(&db);
        } else {
            printf("Write request cancelled.\n");
            return;
        }
    }

    if (w == 1) {
        printf("A writer is already writing!\n");
        printf("Do you want to STOP the writer and continue? (y/n): ");
        char c; 
        scanf(" %c", &c);

        if (c == 'y' || c == 'Y') {
            printf("Writer stopped.\n");
            w = 0;
            signal(&db);
        } else {
            printf("Write request cancelled.\n");
            return;
        }
    }

    wait(&db);
    w = 1;
    printf("Writer started writing.\n");
}


int main() {
    int choice;

    do {
        printf("\n==============================\n");
        printf("1. Read\n");
        printf("2. Write\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: reader(); break;
            case 2: writer(); break;
            case 3: printf("Exiting...\n"); break;
            default: printf("Invalid choice!\n");
        }

    } while (choice != 3);

    return 0;
}
