// SPDX-License-Identifier: GPL-2.0-only OR GPL-3.0-or-later
#include "platform.h"

#define JOURNAL_CALL(n,a,b,c) edos_call(n,(uintptr_t)(a),(uintptr_t)(b),(uintptr_t)(c))
#include "init_journal.h"
void kernel_log(void) { journal_kernel(); }
void service_log(const char *name) {
    journal_line(LOGDIR "runit.log",INFO,"starting ",name);
    if (strncmp(name,"tty",3)) journal_service(name);
}

int error_intr=EINTR;
void logline(const char *prefix,const char *msg,const char *detail) {
    if (!getuid()) {
        if (getpid()==1) journal_start();
        journal_line(LOGDIR "runit.log",prefix,msg,detail);
    }
    write(2,prefix,strlen(prefix));
    write(2,msg,strlen(msg));
    write(2,detail,strlen(detail));
    write(2,"\n",1);
}
int exists(const char *path) {
    int fd=syscall(SYS_OPEN,path,0,0);
    if (fd<0) return 0;
    syscall(SYS_CLOSE,fd);
    return 1;
}
_Noreturn void shell(const char *script,char *const *env) {
    char *args[]={"/bin/sh.exe",(char *)script,NULL};
    if (exists(script)) execve(args[0],args,env);
    logline(FATAL,"cannot run ",script);
    _exit(111);
}
