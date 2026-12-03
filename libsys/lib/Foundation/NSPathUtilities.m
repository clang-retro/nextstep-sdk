/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The string methods for POSIX path names, and the home directory and
 * user name functions. A path separator is '/'. These methods do not
 * touch the file system, except stringByResolvingSymlinksInPath and
 * completePathIntoString:.
 */
#import "NSPrivate.h"

#include <dirent.h>
#include <limits.h>
#include <pwd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/param.h>
#include <unistd.h>

#ifndef MAXPATHLEN
#define MAXPATHLEN 1024
#endif

/* Return the home directory of the user with the given password entry,
 * or nil. */
static NSString *
home_from_entry(struct passwd *pw)
{
    if (pw == NULL || pw->pw_dir == NULL)
        return nil;
    return [NSString stringWithCString:pw->pw_dir];
}

/* Return the home directory of the current user. Use $HOME first. */
NSString *
NSHomeDirectory(void)
{
    const char *h = getenv("HOME");
    NSString *s;
    if (h && *h)
        return [NSString stringWithCString:h];
    s = home_from_entry(getpwuid(getuid()));
    return s ? s : @"/";
}

/* Return the home directory of the user userName, or nil. */
NSString *
NSHomeDirectoryForUser(NSString *userName)
{
    if (userName == nil)
        return NSHomeDirectory();
    return home_from_entry(getpwnam([userName cString]));
}

/* Return the login name of the current user. */
NSString *
NSUserName(void)
{
    struct passwd *pw = getpwuid(getuid());
    const char *u;
    if (pw && pw->pw_name)
        return [NSString stringWithCString:pw->pw_name];
    u = getenv("USER");
    return [NSString stringWithCString:u ? u : ""];
}

/* Return the index of the last '/' in the first n characters of s, or
 * -1. */
static int
last_slash(const unichar *s, unsigned n)
{
    while (n > 0)
        if (s[--n] == '/')
            return (int)n;
    return -1;
}

/* Return the length of s without the '/' characters at its end. Keep a
 * single "/". */
static unsigned
strip_trailing(const unichar *s, unsigned n)
{
    while (n > 1 && s[n - 1] == '/')
        n--;
    return n;
}

/* Get the characters of str in a new buffer and the count in *n. */
static unichar *
path_chars(NSString *str, unsigned *n)
{
    unichar *s;
    *n = [str length];
    s = malloc((*n ? *n : 1) * sizeof(unichar));
    [str getCharacters:s range:NSMakeRangeLocal(0, *n)];
    return s;
}

/* Return the index of the '.' of the extension of the last component,
 * or -1. */
static int
extension_dot(const unichar *s, unsigned n)
{
    int slash = last_slash(s, n), i;
    for (i = (int)n - 1; i > slash; i--)
        if (s[i] == '.')
            return i > slash + 1 ? i : -1;
    return -1;
}

/* NSObject.m refers to this symbol, so that the linker links this
 * file. */
char _NSPathUtilitiesLink;

@implementation NSString (NSStringPathExtensions)

/* Return the text after the last '.' of the last component, or "". */
- (NSString *)pathExtension
{
    unsigned n;
    unichar *s = path_chars(self, &n);
    NSString *r;
    int dot;
    n = strip_trailing(s, n);
    dot = extension_dot(s, n);
    r = dot < 0 ? @"" : _NSStringWithChars(s + dot + 1, n - dot - 1);
    free(s);
    return r;
}

/* Return the text after the last '/'. "/" stays "/". */
- (NSString *)lastPathComponent
{
    unsigned n;
    unichar *s = path_chars(self, &n);
    NSString *r;
    int slash;
    n = strip_trailing(s, n);
    if (n == 1 && s[0] == '/') {
        free(s);
        return @"/";
    }
    slash = last_slash(s, n);
    r = _NSStringWithChars(s + slash + 1, n - slash - 1);
    free(s);
    return r;
}

/* Return the path without the extension of the last component. */
- (NSString *)stringByDeletingPathExtension
{
    unsigned n;
    unichar *s = path_chars(self, &n);
    NSString *r;
    int dot;
    n = strip_trailing(s, n);
    dot = extension_dot(s, n);
    r = _NSStringWithChars(s, dot < 0 ? n : (unsigned)dot);
    free(s);
    return r;
}

/* Return the path with "." and str after the last component. */
- (NSString *)stringByAppendingPathExtension:(NSString *)str
{
    unsigned n;
    unichar *s = path_chars(self, &n);
    NSString *base;
    n = strip_trailing(s, n);
    base = _NSStringWithChars(s, n);
    free(s);
    return [NSString stringWithFormat:@"%@.%@", base, str];
}

/* Return the path without its last component. "/a" gives "/", and "a"
 * gives "". */
- (NSString *)stringByDeletingLastPathComponent
{
    unsigned n;
    unichar *s = path_chars(self, &n);
    NSString *r;
    int slash;
    n = strip_trailing(s, n);
    slash = last_slash(s, n);
    if (slash < 0)
        r = @"";
    else if (slash == 0)
        r = @"/";
    else
        r = _NSStringWithChars(s, strip_trailing(s, (unsigned)slash));
    free(s);
    return r;
}

/* Return the path with "/" and str after it. */
- (NSString *)stringByAppendingPathComponent:(NSString *)str
{
    unsigned n;
    unichar *s = path_chars(self, &n);
    NSString *base, *r;
    n = strip_trailing(s, n);
    base = _NSStringWithChars(s, n);
    free(s);
    if (n == 0)
        r = str;
    else if ([str length] == 0)
        r = base;
    else if (n == 1 && [base characterAtIndex:0] == '/')
        r = [base stringByAppendingString:str];
    else if ([str characterAtIndex:0] == '/')
        r = [base stringByAppendingString:str];
    else
        r = [NSString stringWithFormat:@"%@/%@", base, str];
    return r;
}

/* Replace "~" or "~user" at the start with the home directory. */
- (NSString *)stringByExpandingTildeInPath
{
    unsigned n, i;
    unichar *s;
    NSString *home, *rest;
    if ([self length] == 0 || [self characterAtIndex:0] != '~')
        return self;
    s = path_chars(self, &n);
    for (i = 1; i < n && s[i] != '/'; i++)
        ;
    if (i == 1)
        home = NSHomeDirectory();
    else
        home = NSHomeDirectoryForUser(_NSStringWithChars(s + 1, i - 1));
    rest = _NSStringWithChars(s + i, n - i);
    free(s);
    if (home == nil)
        return self;
    if ([rest length] == 0)
        return home;
    return [home stringByAppendingPathComponent:[rest substringFromIndex:1]];
}

/* Replace the home directory at the start with "~". */
- (NSString *)stringByAbbreviatingWithTildeInPath
{
    NSString *home = NSHomeDirectory();
    unsigned hn = [home length];
    if (hn <= 1 || ![self hasPrefix:home])
        return self;
    if ([self length] == hn)
        return @"~";
    if ([self characterAtIndex:hn] != '/')
        return self;
    return [@"~" stringByAppendingString:[self substringFromIndex:hn]];
}

/* Expand "~", remove "." and empty components, and remove ".." with the
 * component before it. Remove "/private" before "/tmp" and "/var". */
- (NSString *)stringByStandardizingPath
{
    NSString *path = [self stringByExpandingTildeInPath];
    NSArray *parts = [path componentsSeparatedByString:@"/"];
    NSMutableArray *out = [NSMutableArray array];
    BOOL absolute = [path length] > 0 && [path characterAtIndex:0] == '/';
    unsigned i, count = [parts count];
    NSString *r;

    for (i = 0; i < count; i++) {
        NSString *c = [parts objectAtIndex:i];
        if ([c length] == 0 || [c isEqualToString:@"."])
            continue;
        if ([c isEqualToString:@".."] && [out count] > 0 &&
            ![[out lastObject] isEqualToString:@".."]) {
            [out removeLastObject];
            continue;
        }
        if ([c isEqualToString:@".."] && absolute)
            continue;
        [out addObject:c];
    }
    r = [out componentsJoinedByString:@"/"];
    if (absolute)
        r = [@"/" stringByAppendingString:r];
    if ([r hasPrefix:@"/private/tmp"] || [r hasPrefix:@"/private/var"])
        r = [r substringFromIndex:8];
    return [r length] ? r : (absolute ? @"/" : @"");
}

/* Return the standard path with the symbolic links replaced. Stop after
 * 32 links. A relative path does not change. */
- (NSString *)stringByResolvingSymlinksInPath
{
    NSString *path = [self stringByStandardizingPath];
    NSString *done = @"/";
    NSMutableArray *todo;
    char buf[MAXPATHLEN];
    int links = 0;

    if ([path length] == 0 || [path characterAtIndex:0] != '/')
        return path;
    todo = [[[path componentsSeparatedByString:@"/"] mutableCopy] autorelease];
    while ([todo count]) {
        NSString *c = [todo objectAtIndex:0], *next;
        int n;
        [todo removeObjectAtIndex:0];
        if ([c length] == 0)
            continue;
        next = [done stringByAppendingPathComponent:c];
        n = readlink([next cString], buf, sizeof(buf) - 1);
        if (n < 0 || ++links > 32) {
            done = next;
            continue;
        }
        buf[n] = 0;
        {
            NSString *target = [NSString stringWithCString:buf];
            NSArray *more;
            unsigned i;
            if ([target hasPrefix:@"/"])
                done = @"/";
            more = [target componentsSeparatedByString:@"/"];
            for (i = [more count]; i > 0; i--)
                [todo insertObject:[more objectAtIndex:i - 1] atIndex:0];
        }
        done = [done stringByStandardizingPath];
    }
    return [done stringByStandardizingPath];
}

/* Find the files whose names start with the last component of the path.
 * Put the longest common prefix in *outputName and the matches in
 * *outputArray. Return the count of matches. */
- (unsigned)completePathIntoString:(NSString **)outputName
                     caseSensitive:(BOOL)flag
                  matchesIntoArray:(NSArray **)outputArray
                       filterTypes:(NSArray *)filterTypes
{
    NSString *path = [self stringByExpandingTildeInPath];
    BOOL dirOnly = [path hasSuffix:@"/"];
    NSString *dir = dirOnly ? path : [path stringByDeletingLastPathComponent];
    NSString *prefix = dirOnly ? @"" : [path lastPathComponent];
    NSMutableArray *matches = [NSMutableArray array];
    NSString *common = nil;
    DIR *d = opendir([([dir length] ? dir : @".") cString]);
    struct dirent *e;
    unsigned plen = [prefix length];

    if (d == NULL)
        return 0;
    while ((e = readdir(d)) != NULL) {
        NSString *name = [NSString stringWithCString:e->d_name];
        NSString *full;
        if ([name isEqualToString:@"."] || [name isEqualToString:@".."])
            continue;
        if ([name length] < plen)
            continue;
        if (plen) {
            NSString *head = [name substringToIndex:plen];
            if (flag ? ![head isEqualToString:prefix]
                     : [head compare:prefix options:NSCaseInsensitiveSearch] != NSOrderedSame)
                continue;
        }
        if (filterTypes && [filterTypes count] &&
            [filterTypes indexOfObject:[name pathExtension]] == NSNotFound)
            continue;
        full = [dir length] ? [dir stringByAppendingPathComponent:name] : name;
        [matches addObject:full];
        common = common ? [common commonPrefixWithString:full
                                                 options:(flag ? 0 : NSCaseInsensitiveSearch)]
                        : full;
    }
    closedir(d);
    if (outputArray)
        *outputArray = matches;
    if (outputName)
        *outputName = common ? common : self;
    return [matches count];
}

@end
