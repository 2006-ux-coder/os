
#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#include <time.h>

#define SIZE 1000

int main(int argc, char *argv[])
{
    int rank, size;
    int data[SIZE];
    int local_sum = 0, global_sum = 0;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    int n = SIZE / size;
    int sub[n];
    if (rank == 0)
    {
        srand(time(NULL));
        printf("Generated Numbers:\n");
        for (int i = 0; i < SIZE; i++)
        {
            data[i] = rand() % 100;
            printf("%d ", data[i]);
        }
        printf("\n");
    }

    MPI_Scatter(data, n, MPI_INT, sub, n, MPI_INT, 0, MPI_COMM_WORLD);
    for (int i = 0; i < n; i++)
    {
        local_sum += sub[i];
    }
    printf("Process %d local sum = %d\n", rank, local_sum);
    MPI_Reduce(&local_sum, &global_sum, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);
    if (rank == 0)
    {
        float average = (float)global_sum / SIZE;
        printf("\nTotal Sum = %d\n", global_sum);
        printf("Average = %.2f\n", average);
    }
    MPI_Finalize();
    return 0;
}
