/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Read numbers and strings from a string. */
#ifndef _FOUNDATION_NSSCANNER_H_
#define _FOUNDATION_NSSCANNER_H_

#import <foundation/NSCharacterSet.h>
#import <foundation/NSString.h>

@interface NSScanner : NSObject <NSCopying>
- (NSString *)string;
- (void)setScanLocation:(unsigned)pos;
- (unsigned)scanLocation;
- (void)setCharactersToBeSkipped:(NSCharacterSet *)set;
- (void)setCaseSensitive:(BOOL)flag;
@end

@interface NSScanner (NSExtendedScanner)
- (NSCharacterSet *)charactersToBeSkipped;
- (BOOL)caseSensitive;
- (BOOL)scanInt:(int *)value;
- (BOOL)scanLongLong:(long long *)value;
- (BOOL)scanFloat:(float *)value;
- (BOOL)scanDouble:(double *)value;
- (BOOL)scanString:(NSString *)string intoString:(NSString **)value;
- (BOOL)scanCharactersFromSet:(NSCharacterSet *)set intoString:(NSString **)value;
- (BOOL)scanUpToString:(NSString *)string intoString:(NSString **)value;
- (BOOL)scanUpToCharactersFromSet:(NSCharacterSet *)set intoString:(NSString **)value;
- (BOOL)isAtEnd;
- initWithString:(NSString *)string;
+ scannerWithString:(NSString *)string;
@end

#endif /* _FOUNDATION_NSSCANNER_H_ */
