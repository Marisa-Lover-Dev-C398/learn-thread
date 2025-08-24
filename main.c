#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

void* run1(void* argv)
{
  sleep(3);
  printf("\n[THREAD:%d] Hello from thread!!\n",pthread_self());
  return NULL;
}

int main(void)
{
  pthread_t* tid;
  tid = malloc(sizeof(pthread_t)*2);
  printf("==> init pthread_t\n");
  if(!tid)
  {
    perror("Malloc");
    exit(1);
  }
  printf("==> Creating thread...\n");
  pthread_create((pthread_t*)tid,NULL,&run1,NULL);
  printf("====> thread1 created\n");
  pthread_create((pthread_t*)++tid,NULL,&run1,NULL);
  printf("====> thread2 created\n");
  printf("====>all pthread created.\n");

  printf("==> Waiting...\n");
  pthread_join((pthread_t)*tid,NULL);
  tid--;
  pthread_join((pthread_t)*tid,NULL);
  free(tid);
  printf("All task complete\n");
  return 0;
}
