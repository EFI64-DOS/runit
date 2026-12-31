# runit for EFI64-DOS

Build from the workspace with `cmake --build cmake-build-debug --target bootdisk installer-iso`. Configuration copies the pinned upstream runit and runsvdir sources into the build directory and applies edos.patch there. Both executables use the sibling musl-libc runtime. See COPYING for upstream terms and LICENSE for the EFI64-DOS changes.

## Boot and services

The boot image and Setup share the required paths in include/files.inc. Install these with the matching kernel, Bash and LOGIN.EXE. PID 1 collects orphans and runs three Bash shell scripts in order.

* /etc/runit/1 runs once. A crash or exit status 100 skips supervision and goes to shutdown.
* /etc/runit/2 executes RUNSVDIR.EXE. PID 1 restarts this stage after a crash or failed exit. The tty1 service claims the console and always runs LOGIN.EXE. Secondary virtual terminals require the same authentication. Logging out returns to login.
* /etc/runit/3 runs before reset. Request an orderly reboot with `runit reboot` as root.

On a writable installation, create /etc/service/NAME/run as a shell script containing an absolute foreground command such as `exec /bin/MYDAEMON.EXE`. The working directory is the service directory. Services run as root. Protect scripts and parent directories from untrusted writes. Create /etc/service/NAME/down to send SIGTERM to the process group and disable restarts. Remove down to start again.

The EDOS runsvdir port directly supervises up to 24 services. It rescans once per second, ignores hidden entries and requires fewer than 128 directory entries. Separate runsv processes, sv control FIFOs and log subservices are outside this port. Additional virtual terminals still start on demand in the kernel.

## License

Original EFI64-DOS contributions use [GPL-2.0-only OR GPL-3.0-or-later](LICENSE), subject to the exceptions listed there.

## Persistent logs

On writable root filesystems, init creates `/var/log/journal` with mode
0700. The supervisor copies the kernel message ring to `kernel.log`
without consuming `/proc/kmsg`. It records service starts and exits in
`runit.log`. The alternative systemd manager uses `systemd.log`.
Non-console services inherit a per-service log for stdout and stderr.
Console login sessions keep their own terminals.

Log files are created with mode 0600. At 1 MiB the next open rotates the
file to a single `.1` backup. Long-running services retain an open file
until restart and can exceed this size. Logs are best effort. Read-only
media cannot persist them, and a burst larger than the kernel ring can
overwrite messages between polls. A supervisor restart can repeat recent
kernel messages.
