// SPDX-License-Identifier: GPL-2.0-only OR GPL-3.0-or-later
#include "platform.h"

int error_intr=EINTR;
void logline(const char *prefix,const char *msg,const char *detail) {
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
