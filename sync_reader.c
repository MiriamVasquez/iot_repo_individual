
#include <stdio.h>
#include <stdlib.h>
#include <sys/shm.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include "common.h"

#define MAX_LEN 80

int main() {
    char *buff;
    int shm_id, sem_id;
    struct sembuf sem_op;

    shm_id = shmget(SHM_KEY, 4096, 0666);
    if (shm_id == -1) exit(-1);

    sem_id = semget(SEM_KEY, 1, 0666);
    if (sem_id == -1) exit(-1);

    buff = shmat(shm_id, NULL, 0);

    while (1) {
        sem_op.sem_num = 0;
        sem_op.sem_op = -1;
        sem_op.sem_flg = 0;
        semop(sem_id, &sem_op, 1);

        printf("Reader received: %s", buff);
    }

    shmdt(buff);
    return 0;
}
