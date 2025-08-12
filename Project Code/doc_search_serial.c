#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUERY_LEN 50
#define MAX_DOC_LEN 5000

int main() {
  char query[MAX_QUERY_LEN];
  printf("Enter search query: ");
  fgets(query, MAX_QUERY_LEN, stdin);
  query[strcspn(query, "\n")] = '\0';

  char* docs[] = {"doc1.txt", "doc2.txt", "doc3.txt", "doc4.txt", "doc5.txt", "doc6.txt", "doc7.txt", "doc8.txt", "doc9.txt", "doc10.txt", "doc11.txt", "doc12.txt", "doc13.txt", "doc14.txt", "doc15.txt", "doc16.txt", "doc17.txt", "doc18.txt", "doc19.txt", "doc20.txt", "doc21.txt", "doc22.txt", "doc23.txt", "doc24.txt", "doc25.txt"};
  int num_docs = sizeof(docs) / sizeof(char*);

  printf("Searching:\n");

  clock_t start_time = clock();

  for (int i = 0; i < num_docs; i++) {
    FILE* fp = fopen(docs[i], "r");
    if (fp == NULL) {
      printf("Error opening file: %s\n", docs[i]);
      continue;
    }

    char doc[MAX_DOC_LEN];
    fgets(doc, MAX_DOC_LEN, fp);

    if (strstr(doc, query) != NULL) {
      printf("Match found in %s\n", docs[i]);
    }

    fclose(fp);
  }

  clock_t end_time = clock();
  double total_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;
  printf("Total execution time: %.8lf seconds\n", total_time);

  return 0;
}
