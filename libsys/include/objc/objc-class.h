/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The structures of Objective-C classes, methods and instance variables
 * (NeXTSTEP SDK). The layout is the layout that the compiler makes with
 * the fragile Objective-C ABI. */
#ifndef _OBJC_OBJC_CLASS_H_
#define _OBJC_OBJC_CLASS_H_

#include <objc/objc.h>

/* One class or metaclass. */
struct objc_class {
    struct objc_class *isa;         /* the metaclass (the root metaclass for a metaclass) */
    struct objc_class *super_class; /* the superclass (a name before the runtime loads it) */
    const char *name;
    long version;
    long info;
    long instance_size;
    struct objc_ivar_list *ivars;
    struct objc_method_list *methods; /* a chain of method lists */
    struct objc_cache *cache;
    struct objc_protocol_list *protocols;
};

#define CLS_CLASS       0x1L
#define CLS_META        0x2L
#define CLS_INITIALIZED 0x4L
#define CLS_POSING      0x8L
#define CLS_MAPPED      0x10L
#define CLS_FLUSH_CACHE 0x20L
#define CLS_GROW_CACHE  0x40L

#define CLS_GETINFO(cls, mask)   ((cls)->info & (mask))
#define CLS_SETINFO(cls, mask)   ((cls)->info |= (mask))
#define ISCLASS(cls)             (((cls)->info & CLS_CLASS) != 0)
#define ISMETA(cls)              (((cls)->info & CLS_META) != 0)
#define GETMETA(cls)             (ISMETA(cls) ? (cls) : (cls)->isa)

/* One instance variable. */
typedef struct objc_ivar {
    char *ivar_name;
    char *ivar_type;
    int ivar_offset;
} *Ivar;

struct objc_ivar_list {
    int ivar_count;
    struct objc_ivar ivar_list[1]; /* ivar_count entries */
};

/* One method. */
typedef struct objc_method {
    SEL method_name;
    char *method_types;
    IMP method_imp;
} *Method;

struct objc_method_list {
    struct objc_method_list *method_next;
    int method_count;
    struct objc_method method_list[1]; /* method_count entries */
};

/* The method cache of a class. */
typedef struct objc_cache {
    unsigned int mask; /* the number of buckets minus 1 */
    unsigned int occupied;
    Method buckets[1];
} *Cache;

/* A category. */
typedef struct objc_category {
    char *category_name;
    char *class_name;
    struct objc_method_list *instance_methods;
    struct objc_method_list *class_methods;
    struct objc_protocol_list *protocols;
} *Category;

struct objc_protocol_list {
    struct objc_protocol_list *next;
    int count;
    id list[1]; /* count protocols */
};

/* The argument types of a method. */
typedef void *marg_list;

#ifdef __cplusplus
extern "C" {
#endif
Ivar class_getInstanceVariable(Class cls, const char *name);
Method class_getInstanceMethod(Class cls, SEL sel);
Method class_getClassMethod(Class cls, SEL sel);
void class_addMethods(Class cls, struct objc_method_list *list);
void class_removeMethods(Class cls, struct objc_method_list *list);
Class class_poseAs(Class imposter, Class original);
int class_getVersion(Class cls);
void class_setVersion(Class cls, int version);
unsigned method_getNumberOfArguments(Method m);
unsigned method_getSizeOfArguments(Method m);
unsigned method_getArgumentInfo(Method m, int arg, const char **type, int *offset);
#ifdef __cplusplus
}
#endif

#define marg_getRef(margs, offset, type) ((type *)((char *)(margs) + (offset)))
#define marg_getValue(margs, offset, type) (*marg_getRef(margs, offset, type))
#define marg_setValue(margs, offset, type, value) (marg_getValue(margs, offset, type) = (value))

#endif /* _OBJC_OBJC_CLASS_H_ */
