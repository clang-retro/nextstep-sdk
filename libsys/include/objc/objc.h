/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Basic Objective-C types (NeXTSTEP SDK). */
#ifndef _OBJC_OBJC_H_
#define _OBJC_OBJC_H_

typedef struct objc_class *Class;
typedef struct objc_object {
    Class isa;
} *id;
typedef struct objc_selector *SEL;
typedef char *STR;
typedef id (*IMP)(id, SEL, ...);
typedef char BOOL;

#define YES ((BOOL)1)
#define NO  ((BOOL)0)
#define Nil ((Class)0)
#define nil ((id)0)

#ifdef __cplusplus
extern "C" {
#endif
const char *sel_getName(SEL sel);
SEL sel_getUid(const char *str);
SEL sel_registerName(const char *str);
BOOL sel_isMapped(SEL sel);
const char *object_getClassName(id obj);
void *object_getIndexedIvars(id obj);
#ifdef __cplusplus
}
#endif

#endif /* _OBJC_OBJC_H_ */
