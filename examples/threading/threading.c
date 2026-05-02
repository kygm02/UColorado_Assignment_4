#include "threading.h"
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

#define DEBUG_LOG(msg,...)
//#define DEBUG_LOG(msg,...) printf("threading: " msg "\n" , ##__VA_ARGS__)
#define ERROR_LOG(msg,...) printf("threading ERROR: " msg "\n" , ##__VA_ARGS__)

void* threadfunc(void* thread_param)
{
    // unpack the struct from the void* argument
    struct thread_data* args = (struct thread_data*) thread_param;

    // step 1 — wait before obtaining mutex
    usleep(args->wait_to_obtain_ms * 1000);

    // step 2 — lock the mutex
    if(pthread_mutex_lock(args->mutex) != 0){
        ERROR_LOG("failed to lock mutex");
        args->thread_complete_success = false;
        return thread_param;
    }

    // step 3 — wait before releasing mutex
    usleep(args->wait_to_release_ms * 1000);

    // step 4 — unlock the mutex
    if(pthread_mutex_unlock(args->mutex) != 0){
        ERROR_LOG("failed to unlock mutex");
        args->thread_complete_success = false;
        return thread_param;
    }

    // success
    args->thread_complete_success = true;
    return thread_param;
}

bool start_thread_obtaining_mutex(pthread_t *thread, pthread_mutex_t *mutex,
                                   int wait_to_obtain_ms, int wait_to_release_ms)
{
    // step 1 — allocate memory for thread data
    struct thread_data *data = malloc(sizeof(struct thread_data));
    if(data == NULL){
        ERROR_LOG("malloc failed");
        return false;
    }

    // step 2 — fill in the struct
    data->mutex              = mutex;
    data->wait_to_obtain_ms  = wait_to_obtain_ms;
    data->wait_to_release_ms = wait_to_release_ms;
    data->thread_complete_success = false;

    // step 3 — start the thread
    int rc = pthread_create(thread, NULL, threadfunc, data);
    if(rc != 0){
        ERROR_LOG("pthread_create failed with %d", rc);
        free(data);
        return false;
    }

    // return immediately — do NOT wait for thread to finish
    return true;
}