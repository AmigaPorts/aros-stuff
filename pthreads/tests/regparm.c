/* Built with -mregparm: the library's functions, and the callbacks it calls,
   take their arguments on the stack, as PTHREAD_API declares them. */
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>

static pthread_key_t key;
static pthread_once_t once = PTHREAD_ONCE_INIT;
static sem_t sem;
static int once_runs, destructed, cleaned;

static void PTHREAD_API init(void)
{
	once_runs++;
}

static void PTHREAD_API destructor(void *value)
{
	destructed += (int)(long)value;
}

static void PTHREAD_API cleanup(void *arg)
{
	cleaned += (int)(long)arg;
}

static void * PTHREAD_API worker(void *arg)
{
	pthread_once(&once, init);
	pthread_setspecific(key, (void *)3L);
	pthread_cleanup_push(cleanup, (void *)5L);
	pthread_cleanup_pop(1);
	sem_post(&sem);
	return (void *)((long)arg * 2);
}

int main(void)
{
	pthread_t thread;
	void *ret = NULL;
	int value = -1;

	if (sem_init(&sem, 0, 0) || pthread_key_create(&key, destructor)
	    || pthread_create(&thread, NULL, worker, (void *)21L) || pthread_join(thread, &ret)) {
		puts("a call failed");
		return 1;
	}
	pthread_once(&once, init);
	sem_getvalue(&sem, &value);
	if (ret != (void *)42L || once_runs != 1 || destructed != 3 || cleaned != 5 || value != 1) {
		printf("ret %ld, once %d, destructed %d, cleaned %d, sem %d\n", (long)ret, once_runs,
		       destructed, cleaned, value);
		return 1;
	}
	return 0;
}
