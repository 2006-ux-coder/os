#include<stdio.h>
#include<stdlib.h>
#include<mpi.h>

int main(int argc, char** argv)
{
    int rank, size, i;
    int arr[1000], local_sum = 0, total_sum = 0;

    MPI_Init(NULL, NULL);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if(rank == 0)
    {
        for(i = 0; i < 1000; i++)
        {
            arr[i] = rand() % 100;
        }
    }

    int local_arr[1000/size];

    MPI_Scatter(arr, 1000/size, MPI_INT,
                local_arr, 1000/size, MPI_INT,
                0, MPI_COMM_WORLD);

    for(i = 0; i < 1000/size; i++)
    {
        local_sum += local_arr[i];
    }

    MPI_Reduce(&local_sum, &total_sum, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);

    if(rank == 0)
    {
        printf("Total sum = %d\n", total_sum);
    }

    MPI_Finalize();
    return 0;
}
