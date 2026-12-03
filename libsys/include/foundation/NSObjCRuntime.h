/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Conversions between strings and the names of the run time. */
#ifndef _FOUNDATION_NSOBJCRUNTIME_H_
#define _FOUNDATION_NSOBJCRUNTIME_H_

#import <objc/objc.h>

@class NSString;

#ifdef __cplusplus
extern "C" {
#endif
NSString *NSStringFromSelector(SEL aSelector);
SEL NSSelectorFromString(NSString *aSelectorName);
Class NSClassFromString(NSString *aClassName);
NSString *NSStringFromClass(Class aClass);
#ifdef __cplusplus
}
#endif

#endif /* _FOUNDATION_NSOBJCRUNTIME_H_ */
