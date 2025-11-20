#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

typedef struct {
    long long work;
} worker_arg_t;

void busy_work(long long n) {
    volatile long long x = 0;
    for (long long i = 0; i < n; i++) {
        x += i;
    }
}

void* worker(void* arg) {
    worker_arg_t* w = (worker_arg_t*)arg;
    busy_work(w->work);
    return NULL;
}

int main(int argc, char* argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <num_threads> <cut_work> <eat_work>\n", argv[0]);
        return 1;
    }

    int num_threads = atoi(argv[1]);
    long long cut_work = atoll(argv[2]);
    long long eat_work = atoll(argv[3]);

    // 設定 time
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);

    // 1. 切披薩：不可平行部分
    busy_work(cut_work);

    // 2. 吃披薩：可平行部分
    pthread_t* th = malloc(sizeof(pthread_t) * num_threads);
    worker_arg_t* args = malloc(sizeof(worker_arg_t) * num_threads);

    long long per_thread = eat_work / num_threads;

    for (int i = 0; i < num_threads; i++) {
        args[i].work = per_thread;
        pthread_create(&th[i], NULL, worker, &args[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(th[i], NULL);
    }

    clock_gettime(CLOCK_MONOTONIC, &end);

    double elapsed =
        (end.tv_sec - start.tv_sec) +
        (end.tv_nsec - start.tv_nsec) / 1e9;

    printf("threads=%d time=%.6f sec\n", num_threads, elapsed);

    free(th);
    free(args);
    return 0;
}
