#include <stdio.h>
#include <stdlib.h>

#include <mpi.h>

#define INITIALIZE_MATRIX(matrix, size, expr) \
    for (int i = 0; i < size; i++) \
        for( int j = 0; j < size; j++) \
            matrix[i * size + j] = expr;

/* Function to print the matrix */
void print_matrix(int* matrix, int size)
{
    for (int i = 0; i < size; i++)
    {
        for( int j = 0; j < size; j++)
        {
            printf("%3i ", matrix[i*size+j]);
        }
        printf("\n");
    }
}

/* Function to print the datatype extent and size */
void print_typeinfo(MPI_Datatype type, const char* typename)
{
    int size;
    MPI_Aint lb, extent;
    MPI_Type_size(type, &size);
    MPI_Type_get_extent(type, &lb, &extent);

    printf("%s: size=%d, lb=%ld, extent=%ld\n", typename, size, lb, extent);
}

int main(int argc, char** argv)
{
    int my_rank, num_ranks, tag = 0;
    MPI_Datatype contigtype, vectortype, matrixtype;

    /* MPI Initialization */
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_rank);
    MPI_Comm_size(MPI_COMM_WORLD, &num_ranks);

    /* Allocation and initialization of the matrix */
    int* matrix = calloc(10*10, sizeof(int));

    if (my_rank == 0)
    {
        INITIALIZE_MATRIX(matrix, 10, i*100+j);
    }
    else
    {
        INITIALIZE_MATRIX(matrix, 10, 0);
    }

    if (my_rank == 0)
    {
        int count = 10, blocklength = 1, stride = 10;
        MPI_Type_vector(count, blocklength, stride, MPI_INT, &vectortype);

        MPI_Aint displ[10]; MPI_Datatype dtypes[10]; int blocklengths[10];
        MPI_Aint matrix_start;                      // Reference address of matrix start
        MPI_Get_address(matrix, &matrix_start);     // Get start of matrix
        for (int i = 0; i < 10; i++)
        {
            MPI_Get_address(&matrix[i], &displ[i]); // Get absolute address of column start
            displ[i] -= matrix_start;               // Make relative to start of matrix
            blocklengths[i] = 1;                    // Set blocklength to 1 (single column)
            dtypes[i] = vectortype;                 // Use vectortype (for column)
        }
        MPI_Type_create_struct(count, blocklengths, displ, dtypes, &matrixtype);

        MPI_Type_commit(&matrixtype);

        print_typeinfo(matrixtype, "matrix(vector)");
        print_matrix(matrix, 10);

        MPI_Send(matrix, 1, matrixtype, 1, tag, MPI_COMM_WORLD);

        MPI_Type_free(&vectortype);
    MPI_Type_free(&matrixtype);
    }
    else
    {
        MPI_Type_contiguous(10, MPI_INT, &contigtype);
        MPI_Type_contiguous(10, contigtype, &matrixtype);
        MPI_Type_commit(&matrixtype);

        MPI_Recv(matrix, 1, matrixtype, 0, tag, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

        print_typeinfo(matrixtype, "matrix(contiguous)");
        print_matrix(matrix, 10);

        MPI_Type_free(&contigtype);
    MPI_Type_free(&matrixtype);
    }

    /* MPI Finalization */
    MPI_Finalize();

    return EXIT_SUCCESS;
}
