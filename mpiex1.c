#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

#define N 10000  

int main(int argc, char* argv[]) {
    int rank, size;
    float *A, *B;
    int i;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank); 
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (size != 2) {
        if (rank == 0) {
            printf("Este programa debe ejecutarse con exactamente 2 procesos.\n");
        }
        MPI_Finalize();
        return 0;
    }

    A = (float*) malloc(N * sizeof(float));
    B = (float*) malloc(N * sizeof(float));

    for (i = 0; i < N; i++) {
        A[i] = (float) rank;
    }

    int partner = (rank == 0) ? 1 : 0;

    if (rank == 0) {
        MPI_Send(A, N, MPI_FLOAT, partner, 0, MPI_COMM_WORLD);
        MPI_Recv(B, N, MPI_FLOAT, partner, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    } else {
        MPI_Recv(B, N, MPI_FLOAT, partner, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        MPI_Send(A, N, MPI_FLOAT, partner, 0, MPI_COMM_WORLD);
    }

    printf("Proceso %d recibió B[0] = %.1f\n", rank, B[0]);

    free(A);
    free(B);

    MPI_Finalize();
    return 0;
}
