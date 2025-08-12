#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUERY_LEN 50
#define MAX_DOC_LEN 5000



int main(int argc, char** argv) {
  int rank, size;
  double start_time, end_time;
  
 // int count = 0;
 
  MPI_Init(&argc, &argv);
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);
  MPI_Comm_size(MPI_COMM_WORLD, &size);
  char query[MAX_QUERY_LEN];
  
  if (rank == 0) {
    // Master process reads the query and documents
    
   // printf("Enter search query: ");
    fgets(query, MAX_QUERY_LEN, stdin);
    query[strcspn(query, "\n")] = '\0';
    char* docs[] = {"doc1.txt", "doc2.txt", "doc3.txt", "doc4.txt", "doc5.txt", "doc6.txt", "doc7.txt", "doc8.txt", "doc9.txt", "doc10.txt", "doc11.txt", "doc12.txt", "doc13.txt", "doc14.txt", "doc15.txt", "doc16.txt", "doc17.txt", "doc18.txt", "doc19.txt", "doc20.txt", "doc21.txt", "doc22.txt", "doc23.txt", "doc24.txt", "doc25.txt"};
    int num_docs = sizeof(docs) / sizeof(char*);

    start_time = MPI_Wtime();
    // Send query and documents to each worker
    for (int i = 1; i < size; i++) {
      MPI_Send(query, strlen(query) + 1, MPI_CHAR, i, 0, MPI_COMM_WORLD);
      MPI_Send(&num_docs, 1, MPI_INT, i, 0, MPI_COMM_WORLD);
      for (int j = 0; j < num_docs; j++) {
        FILE* fp = fopen(docs[j], "r");
        if (fp == NULL) {
          printf("Error opening file: %s\n", docs[j]);
          MPI_Abort(MPI_COMM_WORLD, 1);
        }
        char doc[MAX_DOC_LEN];
        fgets(doc, MAX_DOC_LEN, fp);
        MPI_Send(doc, strlen(doc) + 1, MPI_CHAR, i, 0, MPI_COMM_WORLD);
        fclose(fp);
      }
    }

    // Master process searches its own documents
    printf("Searching in master process:\n");
    for (int i = 0; i < num_docs; i++) {
      FILE* fp = fopen(docs[i], "r");
      if (fp == NULL) {
        printf("Error opening file: %s\n", docs[i]);
        MPI_Abort(MPI_COMM_WORLD, 1);
      }
      char doc[MAX_DOC_LEN];
      fgets(doc, MAX_DOC_LEN, fp);
      if (strstr(doc, query) != NULL) {
        printf("Match found in %s\n", docs[i]);
      }
      fclose(fp);
    }
    
    end_time = MPI_Wtime();

    printf("Total execution time: %lf seconds\n", end_time - start_time);
  } 
  else 
  {
    // Master process reads the query and documents
    if(rank == 3)
    {
      printf("Enter search query: \n");
    }

    // Worker processes receive the query and documents
   // printf("rank = %d\n", rank);
    char query[MAX_QUERY_LEN];
    MPI_Recv(query, MAX_QUERY_LEN, MPI_CHAR, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    int num_docs;
    MPI_Recv(&num_docs, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

    printf("Worker %d searching:\n", rank);

    for (int i = 0; i < num_docs; i++) 
    {
      char doc[MAX_DOC_LEN];
    //  printf("%d", i);
      MPI_Recv(doc, MAX_DOC_LEN, MPI_CHAR, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
      if (strstr(doc, query) != NULL) {
        printf("Match found in doc%d.txt\n", i + 1);
      }
    }
  }

  MPI_Finalize();  
  return 0;
}

