#include<stdio.h>
#include<stdlib.h>

int avail[10], alloc[10][10], max[10][10], need[10][10], work[10];
int n, m;

int compare(int p)
{
    for(int j = 0; j < m; j++)
    {
        if(need[p][j] > work[j])
            return 0; // cannot execute
    }
    return 1; // can execute
}

int main()
{
    int finish[10] = {0}, safe[10], count = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    printf("Enter number of resources: ");
    scanf("%d", &m);

    printf("Enter Allocation Matrix:\n");
    for(int i = 0; i < n; i++)
        for(int j = 0; j < m; j++)
            scanf("%d", &alloc[i][j]);

    printf("Enter Max Matrix:\n");
    for(int i = 0; i < n; i++)
        for(int j = 0; j < m; j++)
            scanf("%d", &max[i][j]);

    // Need = Max - Allocation
    for(int i = 0; i < n; i++)
        for(int j = 0; j < m; j++)
            need[i][j] = max[i][j] - alloc[i][j];

    printf("Enter Available Resources:\n");
    for(int i = 0; i < m; i++)
        scanf("%d", &avail[i]);

    // Initialize work = available
    for(int i = 0; i < m; i++)
        work[i] = avail[i];

    // Safety Algorithm
    while(count < n)
    {
        int found = 0;

        for(int i = 0; i < n; i++)
        {
            if(finish[i] == 0 && compare(i))
            {
                // Add allocated resources to work
                for(int j = 0; j < m; j++)
                    work[j] += alloc[i][j];

                safe[count++] = i;
                finish[i] = 1;
                found = 1;
            }
        }

        if(found == 0)
        {
            printf("\nSystem is NOT SAFE\n");
            return 0;
        }
    }

    printf("\nSystem is SAFE\nSafe sequence: ");
    for(int i = 0; i < n; i++)
        printf("P%d ", safe[i]);

    return 0;
}
