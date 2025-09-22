#include <mpi.h>
#include <stdio.h>

#define SIZE 10000

int main(int argc, char* argv[]) {
    int rank, size;
    float A[SIZE], B[SIZE];

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    for (int i = 0; i < SIZE; i++) A[i] = (float)rank;

    int dest = (rank + 1) % size;
    int src = (rank - 1 + size) % size;

    MPI_Sendrecv(A, SIZE, MPI_FLOAT, dest, 0,
                 B, SIZE, MPI_FLOAT, src, 0,
                 MPI_COMM_WORLD, MPI_STATUS_IGNORE);

    printf("I am process ranked %d and I have received b[0] = %.2f\n", rank, B[0]);

    MPI_Finalize();
    return 0;
}
