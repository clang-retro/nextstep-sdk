/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The string methods for POSIX path names, and the home directory. */
#ifndef _FOUNDATION_NSPATHUTILITIES_H_
#define _FOUNDATION_NSPATHUTILITIES_H_

#import <foundation/NSArray.h>
#import <foundation/NSString.h>

@interface NSString (NSStringPathExtensions)
- (NSString *)pathExtension;
- (NSString *)lastPathComponent;
- (NSString *)stringByDeletingPathExtension;
- (NSString *)stringByAppendingPathExtension:(NSString *)str;
- (NSString *)stringByDeletingLastPathComponent;
- (NSString *)stringByAppendingPathComponent:(NSString *)str;
- (NSString *)stringByExpandingTildeInPath;
- (NSString *)stringByAbbreviatingWithTildeInPath;
- (NSString *)stringByStandardizingPath;
- (NSString *)stringByResolvingSymlinksInPath;
- (unsigned)completePathIntoString:(NSString **)outputName
                     caseSensitive:(BOOL)flag
                  matchesIntoArray:(NSArray **)outputArray
                       filterTypes:(NSArray *)filterTypes;
@end

#ifdef __cplusplus
extern "C" {
#endif
NSString *NSHomeDirectory(void);
NSString *NSUserName(void);
NSString *NSHomeDirectoryForUser(NSString *userName);
#ifdef __cplusplus
}
#endif

#endif /* _FOUNDATION_NSPATHUTILITIES_H_ */
