#include <mpi.h>
#include <stdio.h>

int main(int argc, char* argv[]) {
    int rank, size;
    int value;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == 0) {
        value = 47;               
        value = value * value;    
        printf("Proceso %d inicializó y modificó el valor a %d\n", rank, value);
    }

    MPI_Bcast(&value, 1, MPI_INT, 0, MPI_COMM_WORLD);

    printf("Proceso %d recibió el valor %d después del broadcast\n", rank, value);

    MPI_Finalize();
    return 0;
}
