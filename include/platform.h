#pragma once
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>
#include <time.h>
#include <string.h>
#include <signal.h>
#include "syscall.h"
#include "wait.h"
void service_log(const char *name);
void kernel_log(void);
#define INFO "- runit: "
#define WARNING "- runit: warning: "
#define FATAL "- runit: fatal: "
void logline(const char *,const char *,const char *);
#define strerr_warn2(a,b,e) logline(a,b,"")
#define strerr_warn3(a,b,c,e) logline(a,b,c)
_Noreturn void shell(const char *,char *const *);
int exists(const char *);
