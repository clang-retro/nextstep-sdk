/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * NSBundle: a directory with resources. NSBundle uses NXBundle (in
 * libsys) and adds methods that use NSString.
 */
#ifndef _FOUNDATION_NSBUNDLE_H_
#define _FOUNDATION_NSBUNDLE_H_

#import <foundation/NSArray.h>

@interface NSBundle : NSObject {
    id _realBundle;
    BOOL isLoaded;
}
+ (NSBundle *)bundleWithPath:(NSString *)path;
- initWithPath:(NSString *)path;
+ (NSBundle *)mainBundle;
+ (NSBundle *)bundleForClass:cls;
+ (NSString *)pathForResource:(NSString *)name
                       ofType:(NSString *)ext
                  inDirectory:(NSString *)bundlePath
                  withVersion:(int)version;
- (NSString *)bundlePath;
- classNamed:(NSString *)className;
- principalClass;
- (void)setBundleVersion:(unsigned)version;
- (unsigned)bundleVersion;
- (NSString *)pathForResource:(NSString *)name ofType:(NSString *)ext;
- (NSString *)localizedStringForKey:(NSString *)key
                              value:(NSString *)value
                            comment:(NSString *)comment;
- (NSString *)localizedStringForKey:(NSString *)key
                              value:(NSString *)value
                            comment:(NSString *)comment
                              table:(NSString *)tableName;
+ (void)setSystemLanguages:(NSArray *)languages;
+ (void)stripAfterLoading:(BOOL)flag;
@end

#endif /* _FOUNDATION_NSBUNDLE_H_ */
