
#include <stdio.h>
#include <stdlib.h>
#include <sys/shm.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <string.h>
#include "common.h"

#define MAX_LEN 80

int main() {
    char *buff;
    int shm_id, sem_id;
    struct sembuf sem_op;

    shm_id = shmget(SHM_KEY, 4096, IPC_CREAT | 0666);
    if (shm_id == -1) exit(-1);

    sem_id = semget(SEM_KEY, 1, IPC_CREAT | 0666);
    if (sem_id == -1) exit(-1);

    semctl(sem_id, 0, SETVAL, 0);

    buff = shmat(shm_id, NULL, 0);

    while (1) {
        printf("Enter message: ");
        if (fgets(buff, MAX_LEN, stdin) == NULL) break;

        sem_op.sem_num = 0;
        sem_op.sem_op = 1;
        sem_op.sem_flg = 0;
        semop(sem_id, &sem_op, 1);
    }

    shmdt(buff);
    return 0;
}
