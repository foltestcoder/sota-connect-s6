/* Generate the native seccomp filter consumed by bubblewrap. */
#include <errno.h>
#include <seccomp.h>
#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>

int main(void)
{
    scmp_filter_ctx filter = seccomp_init(SCMP_ACT_ALLOW);
    if (!filter) return 1;

    unsigned deny = SCMP_ACT_ERRNO(EPERM);
    int rc = seccomp_rule_add(filter, deny, SCMP_SYS(open_by_handle_at), 0);
    if (!rc) rc = seccomp_rule_add(filter, deny, SCMP_SYS(name_to_handle_at), 0);
    for (int family = 0; !rc && family < AF_MAX; ++family) {
        if (family == AF_UNIX || family == AF_INET ||
            family == AF_INET6 || family == AF_NETLINK) continue;
        rc = seccomp_rule_add(filter, deny, SCMP_SYS(socket), 1,
                              SCMP_A0(SCMP_CMP_EQ, family));
    }
    if (!rc) rc = seccomp_rule_add(filter, deny, SCMP_SYS(socket), 1,
                                   SCMP_A0(SCMP_CMP_GE, AF_MAX));
    if (!rc) rc = seccomp_export_bpf(filter, STDOUT_FILENO);
    seccomp_release(filter);
    if (rc) { errno = -rc; perror("seccomp"); }
    return rc != 0;
}
