#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <pthread.h>
#include "signali.h"


void obradi_dogadjaj(int sig) {
  printf("Obrada signala; Ispis broja =  %d\n", aktivni_broj);
  printf("Kraj obrade signala %d\n", sig);
}

void obradi_sigterm(int sig) {
  FILE * status;
  status = fopen("status.txt", "w");
  printf("Primio signal SIGTERM, pospremam prije izlaska iz programa\n");
  fprintf(status, "%d", aktivni_broj);
  fclose(status);
  nije_kraj = 0;
}

void obradi_sigint(int sig) {
  printf("Primio signal SIGINT, prekidam rad\n");
  exit(1);
}