#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <errno.h>
#include <time.h>
#include "signali.h"
#include "datoteke.h"

int BROJ_DRETVI = 7;
int POSTAVLJEN_BROJ_DRETVI = 7;

pthread_mutex_t m; //monitor
pthread_cond_t red; //red uvjeta

void * korisnicka(void * rbr);
void * mrezna(void * rbr);
void * kontrola_broja_dretvi(void * rbr);
void * obrada(void * rbr);
int nije_kraj = 1;
int aktivni_broj = 0;
pthread_t opisnik[30];
int id[30];

int main() {
  struct sigaction act;

  /* 1. maskiranje signala SIGUSR1 */
  act.sa_handler = obradi_dogadjaj; /* kojom se funkcijom signal obrađuje */
  sigemptyset( & act.sa_mask);
  sigaddset( & act.sa_mask, SIGTERM); /* blokirati i SIGTERM za vrijeme obrade  trenutnog signala*/
  act.sa_flags = 0; /* naprednije mogućnosti preskočene */
  sigaction(SIGUSR1, & act, NULL); /* maskiranje signala preko sučelja OS-a */

  /* 2. maskiranje signala SIGTERM */
  act.sa_handler = obradi_sigterm;
  sigemptyset( & act.sa_mask);
  sigaction(SIGTERM, & act, NULL);

  /* 3. maskiranje signala SIGINT */
  act.sa_handler = obradi_sigint;
  sigaction(SIGINT, & act, NULL);

  printf("Program s PID=%ld krenuo s radom\n", (long) getpid());

  aktivni_broj = procitaj_status();
  if (aktivni_broj == 0) {
    int zadnji_broj_kv = 0;
    zadnji_broj_kv = pronadji_zadnji_broj();
    while (aktivni_broj * aktivni_broj <= zadnji_broj_kv) aktivni_broj++;
  }
  zapisi_status(0);

  pthread_mutex_init( & m, NULL);
  pthread_cond_init( & red, NULL);

  id[0] = 0;
  if (pthread_create( & opisnik[0], NULL, korisnicka, & id[0])) {
    fprintf(stderr, "Ne mogu stvoriti novu dretvu!\n");
    exit(1);
  }
  id[1] = 1;
  fflush(stdin);
  if (pthread_create( & opisnik[1], NULL, mrezna, & id[1])) {
    fprintf(stderr, "Ne mogu stvoriti novu dretvu!\n");
    exit(1);
  }
  id[2] = 2;
  if (pthread_create( & opisnik[2], NULL, kontrola_broja_dretvi, & id[2])) {
    fprintf(stderr, "Ne mogu stvoriti novu dretvu!\n");
    exit(1);
  }

  for (int j = 3; j < BROJ_DRETVI; j++)
    if (pthread_create( & opisnik[j], NULL, obrada, & id[j])) {
      fprintf(stderr, "Ne mogu stvoriti novu dretvu!\n");
      exit(1);
    }
  for (int j = 0; j < 1; j++)
    pthread_join(opisnik[j], NULL);
  printf("Program s PID=%ld zavrsio s radom\n", (long) getpid());
  return 0;
}

void * kontrola_broja_dretvi(void * rbr) {
  while (nije_kraj) {
    srand(time(NULL));
    int x = (rand() % (91));
    printf("slucajni broj %d.\n", x);
    if (x > 3 && x < 31) {
      printf("Mjenjamo broj aktivnih dretvi na %d.\n", x);
      pthread_mutex_lock( & m);
      POSTAVLJEN_BROJ_DRETVI = x;
      while (POSTAVLJEN_BROJ_DRETVI > BROJ_DRETVI) {
        pthread_create( & opisnik[BROJ_DRETVI], NULL, obrada, & id[BROJ_DRETVI]);
        BROJ_DRETVI++;
      }
      pthread_mutex_unlock( & m);
    }
    sleep(2);
  }
  return NULL;
}

//radi posao iz proslog zadatak
void * obrada(void * rbr) {
  while (nije_kraj) {
    pthread_mutex_lock( & m);
    if (BROJ_DRETVI > POSTAVLJEN_BROJ_DRETVI && * id >= POSTAVLJEN_BROJ_DRETVI) {
      BROJ_DRETVI--;
      pthread_mutex_unlock( & m);
      return NULL;
    }
    int moj_broj = aktivni_broj;
    aktivni_broj++;
    pthread_mutex_unlock( & m);
    if (moj_broj != 0) {
      int kvadrat = moj_broj * moj_broj;
      dodaj_broj(kvadrat);
    }
    sleep(2);
  }
  return NULL;
}
//ceka scanf 
void * korisnicka(void * rbr) {
  while (nije_kraj) {
    int novi_broj;
    if (scanf("%d", & novi_broj) == 1) {
      if (novi_broj <= 0) {
        printf("Unesi broj > 0\n");
        continue;
      }
      printf("Stali na obradi broja %d, nastavljamo s obradom broj %d.\n", aktivni_broj, novi_broj);
      aktivni_broj = novi_broj;
    } else {
      continue;
    }
  }
  return NULL;
}
//ceka mrezu
void * mrezna(void * rbr) {
  while (nije_kraj) {
    FILE * fp;
    int x, y = -1;

    fp = fopen("mreza", "r");
    if (!fp) {
      fprintf(stderr, "Ne mogu otvoriti cijev %s\n", "mreza");
      exit(1);
    }
    if (fscanf(fp, "%d", & x) > 0)
      y = x;
    fclose(fp);
    if (y > 0) aktivni_broj = y;
  }
  return NULL;
}