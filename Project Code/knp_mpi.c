#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>

#define MAX_QUERY_LEN 50
#define MAX_DOC_LEN 5000

// KMP pre-processing function
void computeLPSArray(char* pattern, int M, int* lps) {
  int len = 0;
  lps[0] = 0;
  int i = 1;

  while (i < M) {
    if (pattern[i] == pattern[len]) {
      len++;
      lps[i] = len;
      i++;
    } else {
      if (len != 0) {
        len = lps[len - 1];
      } else {
        lps[i] = 0;
        i++;
      }
    }
  }
}

// KMP search function
void KMPSearch(char* pattern, char* text, char* doc_name) {
  int M = strlen(pattern);
  int N = strlen(text);

  int* lps = (int*)malloc(sizeof(int) * M);
  computeLPSArray(pattern, M, lps);

  int i = 0;
  int j = 0;

  while (i < N) {
    if (pattern[j] == text[i]) {
      j++;
      i++;
    }

    if (j == M) {
      printf("Match found in %s\n", doc_name);
      j = lps[j - 1];
    } else if (i < N && pattern[j] != text[i]) {
      if (j != 0) {
        j = lps[j - 1];
      } else {
        i++;
      }
    }
  }

  free(lps);
}

double get_time() {
  struct timeval tv;
  gettimeofday(&tv, NULL);
  return (double)tv.tv_sec + (double)tv.tv_usec * 1e-6;
}

int main(int argc, char** argv) {
  int rank, size;
  MPI_Init(&argc, &argv);
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);
  MPI_Comm_size(MPI_COMM_WORLD, &size);

  char query[MAX_QUERY_LEN];
  if (rank == 0) {
    printf("Enter search query: ");
    fgets(query, MAX_QUERY_LEN, stdin);
    query[strcspn(query, "\n")] = '\0';
  }

  // Broadcast query to all processes
  MPI_Bcast(query, MAX_QUERY_LEN, MPI_CHAR, 0, MPI_COMM_WORLD);

  char* docs[] = {"doc1.txt", "doc2.txt", "doc3.txt", "doc4.txt", "doc5.txt", "doc6.txt", "doc7.txt", "doc8.txt", "doc9.txt", "doc10.txt", "doc11.txt", "doc12.txt", "doc13.txt", "doc14.txt", "doc15.txt", "doc16.txt", "doc17.txt", "doc18.txt", "doc19.txt", "doc20.txt", "doc21.txt", "doc22.txt", "doc23.txt", "doc24.txt", "doc25.txt"};
  int num_docs = sizeof(docs) / sizeof(char*);

  double start_time = get_time();

  printf("Searching in process %d:\n", rank);

  for (int i = 0; i < num_docs; i++) {
    FILE* fp = fopen(docs[i], "r");
    if (fp == NULL) {
      printf("Error opening file: %s\n", docs[i]);
      continue;
    }

    char doc[MAX_DOC_LEN];
    fgets(doc, MAX_DOC_LEN, fp);

    // Perform document search using KMP algorithm
    KMPSearch(query, doc, docs[i]);

    fclose(fp);
  }

  double end_time = get_time();
  double execution_time = end_time - start_time;

  double max_execution_time;
  MPI_Reduce(&execution_time, &max_execution_time, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);

  if (rank == 0) {
    printf("Total execution time: %.6f seconds\n", max_execution_time);
  }

  MPI_Finalize();
  return 0;
}


