/* Local sidecar input and process boundary helpers. GPL-3.0-or-later. */
#ifndef VARGAMESH_AUXPOW_SAFETY_H
#define VARGAMESH_AUXPOW_SAFETY_H

#include <stdbool.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include <errno.h>
#include <spawn.h>
#include <sys/wait.h>

extern char **environ;

static inline bool auxpow_valid_hash(const char *hash)
{
    return hash && strlen(hash) == 64 &&
           strspn(hash, "0123456789abcdefABCDEF") == 64;
}

static inline bool auxpow_valid_difficulty(double difficulty)
{
    return isfinite(difficulty) && difficulty > 0;
}

static inline bool auxpow_candidate_path(char *out, size_t size, const char *dir,
                                        const char *child, const char *second,
                                        const char *parent)
{
    int written;

    if (!dir || !*dir || !auxpow_valid_hash(child) ||
        !auxpow_valid_hash(parent) || (second && !auxpow_valid_hash(second)))
        return false;
    written = second ? snprintf(out, size, "%s/%s-%s-%s.json", dir, child, second, parent)
                     : snprintf(out, size, "%s/%s-%s.json", dir, child, parent);
    return written >= 0 && (size_t)written < size;
}

/* The trusted configured helper receives ONE literal filename argument;
 * a shell must not reinterpret paths or metacharacters. */
static inline int auxpow_run_helper(const char *helper, const char *candidate)
{
    char *const argv[] = {(char *)helper, (char *)candidate, NULL};
    pid_t pid, result;
    int status, error;

    if (!helper || helper[0] != '/' || !candidate)
        return -1;
    error = posix_spawn(&pid, helper, NULL, NULL, argv, environ);
    if (error)
        return -error;
    do {
        result = waitpid(pid, &status, 0);
    } while (result < 0 && errno == EINTR);
    if (result < 0)
        return -errno;
    return WIFEXITED(status) ? WEXITSTATUS(status) : 128 + WTERMSIG(status);
}
#endif
