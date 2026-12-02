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
    // TODO b): Use MPI function calls to get the type size and extent.



    // TODO b): Uncomment once you implemented the TODO above.
    // printf("%s: size=%d, lb=%ld, extent=%ld\n", typename, size, lb, extent);
}

int main(int argc, char** argv)
{
    // TODO: If you need additional variables for your solutions, declare them here.
    int my_rank, num_ranks, tag = 0;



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
        // TODO a): Define your derived datatype.




        print_typeinfo(/*TODO*/, "send type"); //TODO: Replace TODO with your datatype.
        print_matrix(matrix, 10);

        // TODO a): Send the matrix using your defined derived datatype.
        for (int i = 0; i < 10; i++)
        {
            // TODO
        }

        //TODO a): Free your derived datatype.

    }
    else
    {
        // TODO a): Define your derived datatype.



        // TODO a): Receive the matrix using your defined derived datatype.
        for (int i = 0; i < 10; i++)
        {
            // TODO
        }

        print_typeinfo(/*TODO*/, "recv type"); //TODO: Replace TODO with your datatype.
        print_matrix(matrix, 10);

        //TODO a): Free your derived datatype.

    }

    /* MPI Finalization */
    MPI_Finalize();

    return EXIT_SUCCESS;
}
