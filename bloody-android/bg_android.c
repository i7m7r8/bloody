// Host helper for the Bloody Android browser: runs one page fetch on a
// detached pthread. The thread enters the Blood embedding runtime, calls the
// pure-Blood export `blood_android_bg_run`, and leaves the runtime again.
#include <pthread.h>
#include <stdint.h>

extern uint32_t blood_android_bg_run(uint64_t job);
extern int32_t blood_thread_enter(void);
extern void blood_thread_leave(void);

static pthread_mutex_t bg_mu = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t bg_cv = PTHREAD_COND_INITIALIZER;
static int bg_active = 0;

static void *bg_trampoline(void *arg) {
    uint64_t job = (uint64_t)(uintptr_t)arg;
    if (blood_thread_enter() == 0) {
        (void)blood_android_bg_run(job);
        blood_thread_leave();
    } else {
        (void)blood_android_bg_run(job);
    }
    pthread_mutex_lock(&bg_mu);
    bg_active -= 1;
    pthread_cond_broadcast(&bg_cv);
    pthread_mutex_unlock(&bg_mu);
    return NULL;
}

uint64_t blood_android_bg_spawn(uint64_t job) {
    pthread_mutex_lock(&bg_mu);
    bg_active += 1;
    pthread_t th;
    int rc = pthread_create(&th, NULL, bg_trampoline, (void *)(uintptr_t)job);
    if (rc != 0) {
        bg_active -= 1;
        pthread_mutex_unlock(&bg_mu);
        return 0u64;
    }
    pthread_detach(th);
    pthread_mutex_unlock(&bg_mu);
    return 1u64;
}

void blood_android_bg_wait(void) {
    pthread_mutex_lock(&bg_mu);
    while (bg_active > 0) {
        pthread_cond_wait(&bg_cv, &bg_mu);
    }
    pthread_mutex_unlock(&bg_mu);
}
