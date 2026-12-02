/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * NXBundle: a directory of resources. The SDK makes only static programs,
 * so a bundle does not load code: all classes are in the program, and
 * classNamed: finds them with objc_getClass. The main bundle is the
 * directory of the program (NXArgv[0]).
 *
 * getPath:forResource:ofType: looks for NAME.EXT first in
 * LANGUAGE.lproj for each language of setSystemLanguages: (or of the
 * LANGUAGE environment variable, a list separated by colons), then in
 * English.lproj, then in the directory.
 */
#include <limits.h>
#include <objc/HashTable.h>
#include <objc/NXBundle.h>
#include <objc/NXStringTable.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

extern char **NXArgv;
extern int NXArgc;

static NXBundle *main_bundle;
static const char *const *system_languages;

/* Copy at most PATH_MAX - 1 characters of the path dir/sub/name.ext to
 * path (sub and ext can be NULL). Return 1 if the file exists. */
static int
try_path(char *path, const char *dir, const char *sub, const char *name, const char *ext)
{
    int n = snprintf(path, PATH_MAX, "%s/%s%s%s%s%s", dir, sub ? sub : "", sub ? "/" : "", name,
                     ext && *ext ? "." : "", ext ? ext : "");

    return n > 0 && n < PATH_MAX && access(path, F_OK) == 0;
}

/* Look for name.ext in the language directories of dir, then in dir.
 * Put the path in path and return YES if the file exists. */
static BOOL
find_resource(char *path, const char *dir, const char *name, const char *ext)
{
    char lproj[64];
    const char *env;
    int i;

    if (dir == NULL || name == NULL)
        return NO;
    if (system_languages) {
        for (i = 0; system_languages[i]; i++) {
            snprintf(lproj, sizeof(lproj), "%s.lproj", system_languages[i]);
            if (try_path(path, dir, lproj, name, ext))
                return YES;
        }
    } else if ((env = getenv("LANGUAGE")) != NULL) {
        while (*env) {
            size_t n = strcspn(env, ":");

            if (n > 0 && n < sizeof(lproj) - 6) {
                memcpy(lproj, env, n);
                strcpy(lproj + n, ".lproj");
                if (try_path(path, dir, lproj, name, ext))
                    return YES;
            }
            env += n;
            if (*env == ':')
                env++;
        }
    }
    if (try_path(path, dir, "English.lproj", name, ext))
        return YES;
    return try_path(path, dir, NULL, name, ext) ? YES : NO;
}

@implementation NXBundle

/* Initialize a bundle for the directory path. */
- initForDirectory:(const char *)path
{
    [super init];
    if (path == NULL)
        return [super free];
    _directory = NXCopyStringBufferFromZone(path, [self zone]);
    _principalClass = Nil;
    _codeLoaded = YES;
    _bundleVersion = 0;
    return self;
}

/* Return the bundle of the directory of the program. */
+ mainBundle
{
    if (main_bundle == nil) {
        char dir[PATH_MAX];
        const char *prog = NXArgc > 0 && NXArgv ? NXArgv[0] : NULL;
        const char *slash = prog ? strrchr(prog, '/') : NULL;

        if (slash == NULL)
            strcpy(dir, ".");
        else if (slash == prog)
            strcpy(dir, "/");
        else
            snprintf(dir, sizeof(dir), "%.*s", (int)(slash - prog), prog);
        main_bundle = [[NXBundle alloc] initForDirectory:dir];
    }
    return main_bundle;
}

/* Return the bundle of aClass: the main bundle, because all classes are
 * in the program. */
+ bundleForClass:aClass
{
    (void)aClass;
    return [self mainBundle];
}

/* Return the directory of the bundle. */
- (const char *)directory
{
    return _directory;
}

/* Return the class className, or nil. */
- classNamed:(const char *)className
{
    return objc_getClass(className);
}

/* Return the principal class, or nil if none is set. */
- principalClass
{
    return _principalClass;
}

/* Set the version of the bundle. */
- setVersion:(int)version
{
    _bundleVersion = version;
    return self;
}

/* Return the version of the bundle. */
- (int)version
{
    return _bundleVersion;
}

/* Release the bundle. The main bundle stays. */
- free
{
    if (self == main_bundle)
        return self;
    if (_directory)
        free(_directory);
    return [super free];
}

/* Find name.ext in the bundle directory bundlePath. Put the path in path
 * (PATH_MAX bytes) and return YES if the file exists. */
+ (BOOL)getPath:(char *)path
    forResource:(const char *)name
         ofType:(const char *)ext
    inDirectory:(const char *)bundlePath
    withVersion:(int)version
{
    (void)version;
    return find_resource(path, bundlePath, name, ext);
}

/* Find name.ext in the bundle. Put the path in path (PATH_MAX bytes) and
 * return YES if the file exists. */
- (BOOL)getPath:(char *)path forResource:(const char *)name ofType:(const char *)ext
{
    return find_resource(path, _directory, name, ext);
}

/* Set the list of languages (ends with NULL) for the resource search. The
 * list must stay valid. */
+ setSystemLanguages:(const char *const *)languages
{
    system_languages = languages;
    return self;
}

@end

/* Return the string for key from the table (default "Localizable") of
 * bundle (default the main bundle). Return value, or key, if the table or
 * the key is not found. */
const char *
NXLoadLocalizedStringFromTableInBundle(const char *table, NXBundle *bundle, const char *key,
                                       const char *value)
{
    static HashTable *tables;
    char path[PATH_MAX];
    NXStringTable *t = nil;
    const char *r = NULL;

    if (bundle == nil)
        bundle = [NXBundle mainBundle];
    if (table == NULL)
        table = "Localizable";
    if (key && [bundle getPath:path forResource:table ofType:"strings"]) {
        NXAtom p = NXUniqueString(path);

        if (tables == nil)
            tables = [[HashTable alloc] initKeyDesc:"%" valueDesc:"@"];
        t = [tables valueForKey:p];
        if (t == nil) {
            t = [[NXStringTable alloc] init];
            if ([t readFromFile:p] == nil) {
                [t free];
                t = nil;
            } else {
                [tables insertKey:p value:t];
            }
        }
        if (t)
            r = [t valueForStringKey:key];
    }
    if (r == NULL)
        r = value ? value : key;
    return r;
}

/* The same as NXLoadLocalizedStringFromTableInBundle. */
const char *
NXLoadLocalStringFromTableInBundle(const char *table, NXBundle *bundle, const char *key,
                                   const char *value)
{
    return NXLoadLocalizedStringFromTableInBundle(table, bundle, key, value);
}
