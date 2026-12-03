/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* File name completion and "~" expansion for the Save panel. */
#include <appkit/SavePanel.h>
#include <dirent.h>
#include <pwd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define PATH_SIZE 1024

/* Expand "~" and "~user" at the start of path, in place. */
char *
NXExpandFilename(char *path)
{
    char user[256], tmp[PATH_SIZE];
    const char *home = NULL, *rest;
    struct passwd *pw;
    size_t n;

    if (!path || path[0] != '~')
        return path;
    rest = strchr(path, '/');
    if (!rest)
        rest = path + strlen(path);
    n = rest - path - 1;
    if (n == 0) {
        home = getenv("HOME");
        if (!home || !*home) {
            pw = getpwuid(getuid());
            home = pw ? pw->pw_dir : NULL;
        }
    } else if (n < sizeof(user)) {
        memcpy(user, path + 1, n);
        user[n] = '\0';
        pw = getpwnam(user);
        home = pw ? pw->pw_dir : NULL;
    }
    if (!home || strlen(home) + strlen(rest) >= PATH_SIZE)
        return path;
    strcpy(tmp, home);
    strcat(tmp, rest);
    strcpy(path, tmp);
    return path;
}

/* Complete the last component of path. Return the number of matches. */
int
NXCompleteFilename(char *path, int maxPathSize)
{
    char dir[PATH_SIZE], prefix[PATH_SIZE], best[PATH_SIZE], full[PATH_SIZE];
    const char *slash;
    DIR *d;
    struct dirent *e;
    struct stat st;
    size_t plen, dlen;
    int count = 0;

    if (!path || maxPathSize <= 0 || strlen(path) >= PATH_SIZE)
        return 0;
    slash = strrchr(path, '/');
    if (slash) {
        dlen = slash - path + 1;
        memcpy(dir, path, dlen);
        dir[dlen] = '\0';
        strcpy(prefix, slash + 1);
    } else {
        dlen = 0;
        strcpy(dir, "");
        strcpy(prefix, path);
    }
    plen = strlen(prefix);
    d = opendir(dlen ? dir : ".");
    if (!d)
        return 0;
    while ((e = readdir(d)) != NULL) {
        size_t i;
        if (strncmp(e->d_name, prefix, plen) != 0)
            continue;
        if (strcmp(e->d_name, ".") == 0 || strcmp(e->d_name, "..") == 0)
            continue;
        if (count++ == 0) {
            strncpy(best, e->d_name, sizeof(best) - 1);
            best[sizeof(best) - 1] = '\0';
            continue;
        }
        for (i = 0; best[i] && best[i] == e->d_name[i]; i++)
            ;
        best[i] = '\0';
    }
    closedir(d);
    if (count == 0)
        return 0;
    if (dlen + strlen(best) + 2 > sizeof(full))
        return count;
    strcpy(full, dir);
    strcat(full, best);
    if (count == 1 && stat(full, &st) == 0 && S_ISDIR(st.st_mode))
        strcat(full, "/");
    if ((int)strlen(full) < maxPathSize)
        strcpy(path, full);
    return count;
}
