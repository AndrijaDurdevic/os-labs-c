#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <errno.h>
#include "datoteke.h"


int procitaj_status() {
  int broj;
  FILE * status;

  status = fopen("status.txt", "r+");
  if (NULL == status) {
    printf("Ne mogu otvoriti status.txt");
    exit(1);
  }
  //provjeri kaj pise u statusu
  if (fscanf(status, "%d", & broj) == EOF) {
    printf("status.txt nepravilnog formata \n");
    exit(2);
  }
  fclose(status);
  return broj;
}

void zapisi_status(int broj) {
  FILE * status;

  status = fopen("status.txt", "w");
  if (NULL == status) {
    printf("Ne mogu otvoriti status.txt");
    exit(1);
  }
  fprintf(status, "%d", 0);
  fclose(status);
  return;
}

void dodaj_broj(int broj) {
  FILE * obradi;

  obradi = fopen("obradi.txt", "a");
  if (NULL == obradi) {
    printf("Ne mogu otvoriti obradi.txt");
    exit(1);
  }
  fprintf(obradi, " %d", broj);
  fclose(obradi);
  return;
}

int pronadji_zadnji_broj() {
  FILE * obradi;
  int broj = 0, num;

  obradi = fopen("obradi.txt", "r");
  if (NULL == obradi) {
    printf("Ne mogu otvoriti obradi.txt");
    exit(1);
  }
  while (fscanf(obradi, "%d", & num) > 0) {
    broj = num;
  }
  fclose(obradi);
  return broj;
}