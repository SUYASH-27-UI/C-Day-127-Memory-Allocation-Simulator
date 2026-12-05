#include <stdio.h>

#define MAX 50

void firstFit(int blocks[], int original[], int n,
              int process[], int m) {
    int allocation[MAX];

    for (int i = 0; i < m; i++)
        allocation[i] = -1;

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (blocks[j] >= process[i]) {
                allocation[i] = j;
                blocks[j] -= process[i];
                break;
            }
        }
    }

    printf("\nFIRST FIT\n");
    printf("Process\tSize\tBlock\n");

    for (int i = 0; i < m; i++) {
        printf("P%d\t%d\t", i + 1, process[i]);

        if (allocation[i] != -1)
            printf("B%d\n", allocation[i] + 1);
        else
            printf("Not Allocated\n");
    }
}

void bestFit(int blocks[], int n, int process[], int m) {
    int allocation[MAX];

    for (int i = 0; i < m; i++)
        allocation[i] = -1;

    for (int i = 0; i < m; i++) {
        int best = -1;

        for (int j = 0; j < n; j++) {
            if (blocks[j] >= process[i]) {
                if (best == -1 || blocks[j] < blocks[best])
                    best = j;
            }
        }

        if (best != -1) {
            allocation[i] = best;
            blocks[best] -= process[i];
        }
    }

    printf("\nBEST FIT\n");
    printf("Process\tSize\tBlock\n");

    for (int i = 0; i < m; i++) {
        printf("P%d\t%d\t", i + 1, process[i]);

        if (allocation[i] != -1)
            printf("B%d\n", allocation[i] + 1);
        else
            printf("Not Allocated\n");
    }
}

void worstFit(int blocks[], int n, int process[], int m) {
    int allocation[MAX];

    for (int i = 0; i < m; i++)
        allocation[i] = -1;

    for (int i = 0; i < m; i++) {
        int worst = -1;

        for (int j = 0; j < n; j++) {
            if (blocks[j] >= process[i]) {
                if (worst == -1 || blocks[j] > blocks[worst])
                    worst = j;
            }
        }

        if (worst != -1) {
            allocation[i] = worst;
            blocks[worst] -= process[i];
        }
    }

    printf("\nWORST FIT\n");
    printf("Process\tSize\tBlock\n");

    for (int i = 0; i < m; i++) {
        printf("P%d\t%d\t", i + 1, process[i]);

        if (allocation[i] != -1)
            printf("B%d\n", allocation[i] + 1);
        else
            printf("Not Allocated\n");
    }
}

int main() {
    int blocks[MAX], original[MAX], process[MAX];
    int n, m;

    printf("Enter number of memory blocks: ");
    scanf("%d", &n);

    if (n < 1 || n > MAX) {
        printf("Invalid number of blocks!\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        printf("Enter size of block %d: ", i + 1);
        scanf("%d", &blocks[i]);

        if (blocks[i] <= 0) {
            printf("Invalid block size!\n");
            return 1;
        }

        original[i] = blocks[i];
    }

    printf("\nEnter number of processes: ");
    scanf("%d", &m);

    if (m < 1 || m > MAX) {
        printf("Invalid number of processes!\n");
        return 1;
    }

    for (int i = 0; i < m; i++) {
        printf("Enter size of process %d: ", i + 1);
        scanf("%d", &process[i]);

        if (process[i] <= 0) {
            printf("Invalid process size!\n");
            return 1;
        }
    }

    firstFit(blocks, original, n, process, m);

    for (int i = 0; i < n; i++)
        blocks[i] = original[i];

    bestFit(blocks, n, process, m);

    for (int i = 0; i < n; i++)
        blocks[i] = original[i];

    worstFit(blocks, n, process, m);

    return 0;
}
