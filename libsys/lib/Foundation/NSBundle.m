/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * NSBundle: a cover for NXBundle (libsys). Like NXBundle, NSBundle does
 * not load code: all classes are in the program.
 */
#import "NSPrivate.h"
#import <foundation/NSBundle.h>
#import <objc/NXBundle.h>

#include <limits.h>
#include <stdlib.h>
#include <string.h>

#ifndef PATH_MAX
#define PATH_MAX 1024
#endif

@implementation NSBundle

/* Return an autoreleased bundle for the directory path, or nil. */
+ (NSBundle *)bundleWithPath:(NSString *)path
{
    return [[[self alloc] initWithPath:path] autorelease];
}

/* Initialize the bundle for the directory path. Return nil if there is
 * no such directory. */
- initWithPath:(NSString *)path
{
    self = [super init];
    _realBundle = [[NXBundle alloc] initForDirectory:[path cString]];
    if (!_realBundle) {
        [self release];
        return nil;
    }
    isLoaded = YES;
    return self;
}

/* Initialize the bundle with an NXBundle. */
static NSBundle *
wrap(NXBundle *b)
{
    NSBundle *n;
    if (!b)
        return nil;
    n = [[NSBundle alloc] init];
    n->_realBundle = b;
    n->isLoaded = YES;
    return n;
}

/* Free the NXBundle, except the shared ones. */
- (void)dealloc
{
    if (_realBundle && _realBundle != [NXBundle mainBundle])
        [_realBundle free];
    [super dealloc];
}

/* Return the bundle of the program (the directory of the program
 * file). */
+ (NSBundle *)mainBundle
{
    static NSBundle *main;
    if (!main)
        main = wrap([NXBundle mainBundle]);
    return main;
}

/* Return the bundle of the class: the main bundle, because all classes
 * are in the program. */
+ (NSBundle *)bundleForClass:cls
{
    return [self mainBundle];
}

/* Return the path of the resource name.ext in the bundle directory
 * bundlePath (in the directory of the language first), or nil. */
+ (NSString *)pathForResource:(NSString *)name
                       ofType:(NSString *)ext
                  inDirectory:(NSString *)bundlePath
                  withVersion:(int)version
{
    char path[PATH_MAX];
    if (![NXBundle getPath:path
               forResource:[name cString]
                    ofType:ext ? [ext cString] : NULL
               inDirectory:[bundlePath cString]
               withVersion:version])
        return nil;
    return [NSString stringWithCString:path];
}

/* Return the path of the bundle directory. */
- (NSString *)bundlePath
{
    return [NSString stringWithCString:[_realBundle directory]];
}

/* Return the class with the name, or nil. */
- classNamed:(NSString *)className
{
    return [_realBundle classNamed:[className cString]];
}

/* Return the principal class of the bundle. */
- principalClass
{
    return [_realBundle principalClass];
}

/* Set the version of the resources to look for. */
- (void)setBundleVersion:(unsigned)version
{
    [_realBundle setVersion:(int)version];
}

/* Return the version of the resources to look for. */
- (unsigned)bundleVersion
{
    return (unsigned)[_realBundle version];
}

/* Return the path of the resource name.ext in the bundle, or nil. */
- (NSString *)pathForResource:(NSString *)name ofType:(NSString *)ext
{
    char path[PATH_MAX];
    if (![_realBundle getPath:path forResource:[name cString] ofType:ext ? [ext cString] : NULL])
        return nil;
    return [NSString stringWithCString:path];
}

/* Return the string for key in Localizable.strings. */
- (NSString *)localizedStringForKey:(NSString *)key
                              value:(NSString *)value
                            comment:(NSString *)comment
{
    return [self localizedStringForKey:key value:value comment:comment table:nil];
}

/* Return the string for key in the table tableName.strings (nil for
 * Localizable). If the table or the key is not found, return value, or
 * key if value is nil or empty. */
- (NSString *)localizedStringForKey:(NSString *)key
                              value:(NSString *)value
                            comment:(NSString *)comment
                              table:(NSString *)tableName
{
    static NSMutableDictionary *tables;
    NSString *path = [self pathForResource:tableName ? tableName : @"Localizable"
                                    ofType:@"strings"];
    NSString *r = nil;
    if (path && key) {
        NSDictionary *t;
        if (!tables)
            tables = [[NSMutableDictionary alloc] init];
        t = [tables objectForKey:path];
        if (!t) {
            NSString *text = [[[NSString alloc] initWithContentsOfFile:path] autorelease];
            t = nil;
            NS_DURING
            t = [text propertyListFromStringsFileFormat];
            NS_HANDLER
            t = nil;
            NS_ENDHANDLER
            if (!t)
                t = [NSDictionary dictionary];
            [tables setObject:t forKey:path];
        }
        r = [t objectForKey:key];
    }
    if (r)
        return r;
    return value && [value length] ? value : key;
}

/* Set the languages to look for, in order. */
+ (void)setSystemLanguages:(NSArray *)languages
{
    static const char **list;
    unsigned i, n = [languages count];
    free(list);
    list = malloc((n + 1) * sizeof(char *));
    for (i = 0; i < n; i++)
        list[i] = strdup([[languages objectAtIndex:i] cString]);
    list[n] = NULL;
    [NXBundle setSystemLanguages:list];
}

/* The SDK does not load code: this does nothing. */
+ (void)stripAfterLoading:(BOOL)flag
{
}

@end
