/*
  Copyright (C) 2014 Szilard Biro
  Copyright (C) 2018 Harry Sintonen

  This software is provided 'as-is', without any express or implied
  warranty.  In no event will the authors be held liable for any damages
  arising from the use of this software.

  Permission is granted to anyone to use this software for any purpose,
  including commercial applications, and to alter it and redistribute it
  freely, subject to the following restrictions:

  1. The origin of this software must not be misrepresented; you must not
     claim that you wrote the original software. If you use this software
     in a product, an acknowledgment in the product documentation would be
     appreciated but is not required.
  2. Altered source versions must be plainly marked as such, and must not be
     misrepresented as being the original software.
  3. This notice may not be removed or altered from any source distribution.
*/

#ifndef PTHREAD_H
#define PTHREAD_H

/* libpthread is built against libnix: it calls libnix's errno, setjmp(),
   gettimeofday() and malloc(), and its headers need newlib's types, which
   clash with clib2's */
#if defined(__CLIB2__)
#error "pthreads are not available with -mcrt=clib2: use -mcrt=nix20 or -mcrt=newlib"
#endif

/* The calling convention of libpthread's functions and of the functions they
   call back: the stack, as the library is built, also in programs built with
   -mregparm.  Define PTHREAD_API to match a library rebuilt with -mregparm. */
#ifndef PTHREAD_API
	#if defined(__amigaos__) && defined(__GNUC__)
		#define PTHREAD_API __stdargs
	#else
		#define PTHREAD_API
	#endif
#endif

#include <errno.h>
#include <sched.h>

struct __OpaqueMinNode {
	struct __OpaqueMinNode * mln_Succ, * mln_Pred;
};

struct __OpaqueNode {
	struct __OpaqueNode * ln_Succ, * ln_Pred;
	char ln_Type, ln_Pri;
	char * n;
};

struct __OpaqueMinList {
	struct __OpaqueNode * mlh_Head, *mlh_Tail, *mlh_TailPred;
};

struct __OpaqueSemaphoreRequest {
	struct __OpaqueMinNode sr_Link;
	void	*sr_Waiter;
};

struct __OpaqueSemaphore {
	struct __OpaqueNode ss_Link;
	short ss_NestCount;
	struct __OpaqueMinList ss_WaitQueue;
	struct __OpaqueSemaphoreRequest	ss_MultipleLink;
	void	*ss_Owner;
	short ss_QueueCount;
};

#ifndef __PTHREAD_SEMAPHORE_TYPE
#define __PTHREAD_SEMAPHORE_TYPE struct __OpaqueSemaphore
#endif
#ifndef __PTHREAD_MINLIST_TYPE
#define __PTHREAD_MINLIST_TYPE struct __OpaqueMinList
#endif

//
// POSIX options
//

#undef _POSIX_THREADS
#define _POSIX_THREADS
#undef _POSIX_READER_WRITER_LOCKS
#define _POSIX_READER_WRITER_LOCKS
#undef _POSIX_SPIN_LOCKS
#define _POSIX_SPIN_LOCKS
#undef _POSIX_THREAD_ATTR_STACKSIZE
#define _POSIX_THREAD_ATTR_STACKSIZE
#undef _POSIX_THREAD_PRIORITY_SCHEDULING
#define _POSIX_THREAD_PRIORITY_SCHEDULING


//
// POSIX limits
//

#define PTHREAD_KEYS_MAX                      64
#define PTHREAD_STACK_MIN                     40960
#define PTHREAD_THREADS_MAX                   2019
#define PTHREAD_DESTRUCTOR_ITERATIONS         4

#define _POSIX_THREADS
#include <sys/_pthreadtypes.h>

//
// POSIX pthread types
//

typedef __uint32_t pthread_t;
typedef __uint32_t pthread_key_t;

//
// POSIX thread attribute values
//
#ifndef PTHREAD_CREATE_JOINABLE
#define PTHREAD_CREATE_JOINABLE       0
#endif

#ifndef PTHREAD_CREATE_DETACHED
#define PTHREAD_CREATE_DETACHED       1
#endif

#ifndef PTHREAD_INHERIT_SCHED
#define PTHREAD_INHERIT_SCHED         0
#endif

#ifndef PTHREAD_EXPLICIT_SCHED
#define PTHREAD_EXPLICIT_SCHED        1
#endif

#define PTHREAD_SCOPE_PROCESS         0
#define PTHREAD_SCOPE_SYSTEM          1

#define PTHREAD_CANCEL_ENABLE         0
#define PTHREAD_CANCEL_DISABLE        1

#define PTHREAD_CANCEL_ASYNCHRONOUS   0
#define PTHREAD_CANCEL_DEFERRED       1

#define PTHREAD_PROCESS_PRIVATE       0
#define PTHREAD_PROCESS_SHARED        1

//
// Threads
//

struct pthread_attr
{
	void *stackaddr;
	size_t stacksize;
#ifdef __MORPHOS__
	size_t stacksize68k;
#endif
	struct sched_param param;
	short detachstate;
	short inheritsched;
	int contentionscope;
};

typedef struct pthread_attr pthread_attr_t;

#define PTHREAD_CANCELED              ((void *)-1)

//
// Once key
//

struct pthread_once
{
	volatile int done;
	int lock;
};

typedef struct pthread_once pthread_once_t;

#define PTHREAD_ONCE_INIT       {0, 0}

//
// Mutex
//

#define PTHREAD_MUTEX_NORMAL     0
#define PTHREAD_MUTEX_RECURSIVE  1
#define PTHREAD_MUTEX_ERRORCHECK 2
#define PTHREAD_MUTEX_DEFAULT    PTHREAD_MUTEX_NORMAL

struct pthread_mutexattr
{
	int pshared;
	int kind;
};

typedef struct pthread_mutexattr pthread_mutexattr_t;

/* <benaphore.h>'s benaphore_recursive_t, laid out here so that this header
   doesn't bring in its inline functions: the lock with its sleepers, the
   owner task and its count.  All zeros is unlocked. */
struct __pthread_benaphore
{
	void *__last;
	void *__owner;
	unsigned long __count;
};

struct pthread_mutex
{
	int kind;
	struct __pthread_benaphore lock;
	int incond;		/* tasks in a condition wait on it */
};

typedef struct pthread_mutex pthread_mutex_t;

//#ifndef __AROS__
#define NULL_MINLIST {0, 0, 0}
//#else
//#define NULL_MINLIST {0, 0, {0}}
//#endif
#define NULL_MINNODE {0, 0}
#define NULL_NODE {0, 0, 0, 0, 0}
#define NULL_SEMAPHOREREQUEST {NULL_MINNODE, 0}
#define NULL_SEMAPHORE {NULL_NODE, 0, NULL_MINLIST, NULL_SEMAPHOREREQUEST, 0, 0}

#define __PTHREAD_BENAPHORE_INITIALIZER {0, 0, 0}
#define PTHREAD_MUTEX_INITIALIZER {PTHREAD_MUTEX_NORMAL, __PTHREAD_BENAPHORE_INITIALIZER, 0}
#define PTHREAD_RECURSIVE_MUTEX_INITIALIZER {PTHREAD_MUTEX_RECURSIVE, __PTHREAD_BENAPHORE_INITIALIZER, 0}
#define PTHREAD_ERRORCHECK_MUTEX_INITIALIZER {PTHREAD_MUTEX_ERRORCHECK, __PTHREAD_BENAPHORE_INITIALIZER, 0}

//
// Condition variables
//

struct pthread_condattr
{
	int pshared;
};

typedef struct pthread_condattr pthread_condattr_t;

/* <benaphore.h>'s benaphore_cond_t: the first and the last waiter.  All
   zeros has none. */
struct pthread_cond
{
	void *__head, *__tail;
};

typedef struct pthread_cond pthread_cond_t;

/* newlib's <sys/_pthreadtypes.h> has a copy of the initializer for the
   layout before this one: this header's is the one that holds. */
#undef PTHREAD_COND_INITIALIZER
#define PTHREAD_COND_INITIALIZER {0, 0}

//
// Barriers
//

#define PTHREAD_BARRIER_SERIAL_THREAD 1

struct pthread_barrierattr
{
	int pshared;
};

typedef struct pthread_barrierattr pthread_barrierattr_t;

struct pthread_barrier
{
	__uint32_t curr_height;
	__uint32_t total_height;
	pthread_cond_t breeched;
	pthread_mutex_t lock;
};

typedef struct pthread_barrier pthread_barrier_t;

//
// Read-write locks
//

struct pthread_rwlockattr
{
	int pshared;
};

typedef struct pthread_rwlockattr pthread_rwlockattr_t;

struct pthread_rwlock
{
	__PTHREAD_SEMAPHORE_TYPE semaphore;
};

typedef struct pthread_rwlock pthread_rwlock_t;

#define PTHREAD_RWLOCK_INITIALIZER {NULL_SEMAPHORE}

//
// Spinlocks
//

typedef int pthread_spinlock_t;

#define PTHREAD_SPINLOCK_INITIALIZER 0

//
// POSIX thread routines
//

#ifdef  __cplusplus
extern "C" {
#endif

//
// Thread attribute functions
//

int PTHREAD_API pthread_attr_init(pthread_attr_t *attr);
int PTHREAD_API pthread_attr_destroy(pthread_attr_t *attr);
int PTHREAD_API pthread_attr_getdetachstate(const pthread_attr_t *attr, int *detachstate);
int PTHREAD_API pthread_attr_setdetachstate(pthread_attr_t *attr, int detachstate);
int PTHREAD_API pthread_attr_getstack(const pthread_attr_t *attr, void **stackaddr, size_t *stacksize);
int PTHREAD_API pthread_attr_setstack(pthread_attr_t *attr, void *stackaddr, size_t stacksize);
int PTHREAD_API pthread_attr_getstacksize(const pthread_attr_t *attr, size_t *stacksize);
int PTHREAD_API pthread_attr_setstacksize(pthread_attr_t *attr, size_t stacksize);
int PTHREAD_API pthread_attr_getschedparam(const pthread_attr_t *attr, struct sched_param *param);
int PTHREAD_API pthread_attr_setschedparam(pthread_attr_t *attr, const struct sched_param *param);
int PTHREAD_API pthread_attr_getschedpolicy(pthread_attr_t *attr, int *policy);
int PTHREAD_API pthread_attr_setschedpolicy(pthread_attr_t *attr, int policy);
int PTHREAD_API pthread_attr_getinheritsched(pthread_attr_t *attr, int *inheritsched);
int PTHREAD_API pthread_attr_setinheritsched(pthread_attr_t *attr, int inheritsched);
int PTHREAD_API pthread_attr_getscope(const pthread_attr_t *attr, int *contentionscope);
int PTHREAD_API pthread_attr_setscope(pthread_attr_t *attr, int contentionscope);

//
// Thread functions
//

int PTHREAD_API pthread_create(pthread_t *thread, const pthread_attr_t *attr, void *(PTHREAD_API *start)(void *), void *arg);
int PTHREAD_API pthread_detach(pthread_t thread);
int PTHREAD_API pthread_equal(pthread_t t1, pthread_t t2);
void PTHREAD_API pthread_exit(void *value_ptr);
int PTHREAD_API pthread_join(pthread_t thread, void **value_ptr);
pthread_t PTHREAD_API pthread_self(void);
int PTHREAD_API pthread_cancel(pthread_t thread);
int PTHREAD_API pthread_setcancelstate(int state, int *oldstate);
int PTHREAD_API pthread_setcanceltype(int type, int *oldtype);
void PTHREAD_API pthread_testcancel(void);
int PTHREAD_API pthread_once(pthread_once_t *once_control, void (PTHREAD_API *init_routine)(void));

//
// Scheduling functions
//

int PTHREAD_API pthread_setschedparam(pthread_t thread, int policy, const struct sched_param *param);
int PTHREAD_API pthread_getschedparam(pthread_t thread, int *policy, struct sched_param *param);
int PTHREAD_API pthread_setconcurrency(int level);
int PTHREAD_API pthread_getconcurrency(void);

//
// Thread specific data functions
//

int PTHREAD_API pthread_key_create(pthread_key_t *key, void (PTHREAD_API *destructor)(void *));
int PTHREAD_API pthread_key_delete(pthread_key_t key);
int PTHREAD_API pthread_setspecific(pthread_key_t key, const void *value);
void * PTHREAD_API pthread_getspecific(pthread_key_t key);

//
// Mutex attribute functions
//

int PTHREAD_API pthread_mutexattr_init(pthread_mutexattr_t *attr);
int PTHREAD_API pthread_mutexattr_destroy(pthread_mutexattr_t *attr);
int PTHREAD_API pthread_mutexattr_getpshared(const pthread_mutexattr_t *attr, int *pshared);
int PTHREAD_API pthread_mutexattr_setpshared(pthread_mutexattr_t *attr, int pshared);
int PTHREAD_API pthread_mutexattr_gettype(pthread_mutexattr_t *attr, int *kind);
int PTHREAD_API pthread_mutexattr_settype(pthread_mutexattr_t *attr, int kind);

//
// Mutex functions
//

int PTHREAD_API pthread_mutex_init(pthread_mutex_t *mutex, const pthread_mutexattr_t *attr);
int PTHREAD_API pthread_mutex_destroy(pthread_mutex_t *mutex);
int PTHREAD_API pthread_mutex_lock(pthread_mutex_t *mutex);
int PTHREAD_API pthread_mutex_timedlock(pthread_mutex_t *mutex, const struct timespec *abstime);
int PTHREAD_API pthread_mutex_trylock(pthread_mutex_t *mutex);
int PTHREAD_API pthread_mutex_unlock(pthread_mutex_t *mutex);

//
// Condition variable attribute functions
//

int PTHREAD_API pthread_condattr_init(pthread_condattr_t *attr);
int PTHREAD_API pthread_condattr_destroy(pthread_condattr_t *attr);
int PTHREAD_API pthread_condattr_getpshared(const pthread_condattr_t *attr, int *pshared);
int PTHREAD_API pthread_condattr_setpshared(pthread_condattr_t *attr, int pshared);

//
// Condition variable functions
//

int PTHREAD_API pthread_cond_init(pthread_cond_t *cond, const pthread_condattr_t *attr);
int PTHREAD_API pthread_cond_destroy(pthread_cond_t *cond);
int PTHREAD_API pthread_cond_wait(pthread_cond_t *cond, pthread_mutex_t *mutex);
int PTHREAD_API pthread_cond_timedwait(pthread_cond_t *cond, pthread_mutex_t *mutex, const struct timespec *abstime);
int PTHREAD_API pthread_cond_signal(pthread_cond_t *cond);
int PTHREAD_API pthread_cond_broadcast(pthread_cond_t *cond);

//
// Barrier attribute functions
//

int PTHREAD_API pthread_barrierattr_init(pthread_barrierattr_t *attr);
int PTHREAD_API pthread_barrierattr_destroy(pthread_barrierattr_t *attr);
int PTHREAD_API pthread_barrierattr_getpshared(const pthread_barrierattr_t *attr, int *pshared);
int PTHREAD_API pthread_barrierattr_setpshared(pthread_barrierattr_t *attr, int pshared);

//
// Barrier functions
//

int PTHREAD_API pthread_barrier_init(pthread_barrier_t *barrier, const pthread_barrierattr_t *attr, unsigned int count);
int PTHREAD_API pthread_barrier_destroy(pthread_barrier_t *barrier);
int PTHREAD_API pthread_barrier_wait(pthread_barrier_t *barrier);

//
// Read-write lock attribute functions
//

int PTHREAD_API pthread_rwlockattr_init(pthread_rwlockattr_t *attr);
int PTHREAD_API pthread_rwlockattr_destroy(pthread_rwlockattr_t *attr);
int PTHREAD_API pthread_rwlockattr_getpshared(const pthread_rwlockattr_t *attr, int *pshared);
int PTHREAD_API pthread_rwlockattr_setpshared(pthread_rwlockattr_t *attr, int pshared);

//
// Read-write lock functions
//

int PTHREAD_API pthread_rwlock_init(pthread_rwlock_t *lock, const pthread_rwlockattr_t *attr);
int PTHREAD_API pthread_rwlock_destroy(pthread_rwlock_t *lock);
int PTHREAD_API pthread_rwlock_tryrdlock(pthread_rwlock_t *lock);
int PTHREAD_API pthread_rwlock_trywrlock(pthread_rwlock_t *lock);
int PTHREAD_API pthread_rwlock_rdlock(pthread_rwlock_t *lock);
int PTHREAD_API pthread_rwlock_timedrdlock(pthread_rwlock_t *lock, const struct timespec *abstime);
int PTHREAD_API pthread_rwlock_wrlock(pthread_rwlock_t *lock);
int PTHREAD_API pthread_rwlock_timedwrlock(pthread_rwlock_t *lock, const struct timespec *abstime);
int PTHREAD_API pthread_rwlock_unlock(pthread_rwlock_t *lock);

//
// Spinlock functions
//

int PTHREAD_API pthread_spin_init(pthread_spinlock_t *lock, int pshared);
int PTHREAD_API pthread_spin_destroy(pthread_spinlock_t *lock);
int PTHREAD_API pthread_spin_lock(pthread_spinlock_t *lock);
int PTHREAD_API pthread_spin_trylock(pthread_spinlock_t *lock);
int PTHREAD_API pthread_spin_unlock(pthread_spinlock_t *lock);

//
// Non-portable functions
//

int PTHREAD_API pthread_setname_np(pthread_t thread, const char *name);
int PTHREAD_API pthread_getname_np(pthread_t thread, char *name, size_t len);
int PTHREAD_API pthread_cond_timedwait_relative_np(pthread_cond_t *cond, pthread_mutex_t *mutex, const struct timespec *reltime);

//
// Cancellation cleanup
//

void PTHREAD_API pthread_cleanup_push(void (PTHREAD_API *routine)(void *), void *arg);
void PTHREAD_API pthread_cleanup_pop(int execute);

//
// Signalling
//

int PTHREAD_API pthread_kill(pthread_t thread, int sig);

//
// Wrap cancellation points
//

#ifdef _UNISTD_H_
#define close(...) (pthread_testcancel(), close(__VA_ARGS__))
#define fsync(...) (pthread_testcancel(), fsync(__VA_ARGS__))
#define read(...) (pthread_testcancel(), read(__VA_ARGS__))
#ifdef __MORPHOS__
#define select(...) (pthread_testcancel(), select(__VA_ARGS__))
#endif
#define sleep(...) (pthread_testcancel(), sleep(__VA_ARGS__))
#define usleep(...) (pthread_testcancel(), usleep(__VA_ARGS__))
#endif

#ifdef _FCNTL_H_
#define creat(...) (pthread_testcancel(), creat(__VA_ARGS__))
#define fcntl(...) (pthread_testcancel(), fcntl(__VA_ARGS__))
#define open(...) (pthread_testcancel(), open(__VA_ARGS__))
#endif

#ifdef _TIME_H_
#define nanosleep(...) (pthread_testcancel(), nanosleep(__VA_ARGS__))
#endif

#ifdef _SYS_UIO_H_
#define readv(...) (pthread_testcancel(), readv(__VA_ARGS__))
#endif

#ifdef _STDLIB_H_
#define system(...) (pthread_testcancel(), system(__VA_ARGS__))
#endif

#if defined(CLIB_BSDSOCKET_PROTOS_H) || defined(CLIB_SOCKET_PROTOS_H)
#define accept(...) (pthread_testcancel(), accept(__VA_ARGS__))
#define connect(...) (pthread_testcancel(), connect(__VA_ARGS__))
#define CloseSocket(...) (pthread_testcancel(), CloseSocket(__VA_ARGS__))
#define recv(...) (pthread_testcancel(), recv(__VA_ARGS__))
#define recvfrom(...) (pthread_testcancel(), recvfrom(__VA_ARGS__))
#define recvmsg(...) (pthread_testcancel(), recvmsg(__VA_ARGS__))
#ifdef __AROS__
#define select(...) (pthread_testcancel(), select(__VA_ARGS__))
#endif
#define send(...) (pthread_testcancel(), send(__VA_ARGS__))
#define sendmsg(...) (pthread_testcancel(), sendmsg(__VA_ARGS__))
#define sendto(...) (pthread_testcancel(), sendto(__VA_ARGS__))
#endif

#ifdef  __cplusplus
}
#endif

#endif
