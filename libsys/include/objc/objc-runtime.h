/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The Objective-C run time: messages, classes and modules (NeXTSTEP SDK). */
#ifndef _OBJC_OBJC_RUNTIME_H_
#define _OBJC_OBJC_RUNTIME_H_

#include <mach-o/loader.h>
#include <objc/hashtable.h>
#include <objc/objc-class.h>
#include <objc/zone.h>
#include <stdarg.h>
#include <streams/streams.h>

/* A module: the Objective-C part of one compiled file. */
struct objc_symtab {
    unsigned long sel_ref_cnt;
    SEL *refs;
    unsigned short cls_def_cnt;
    unsigned short cat_def_cnt;
    void *defs[1]; /* cls_def_cnt classes, then cat_def_cnt categories */
};
typedef struct objc_symtab *Symtab;

typedef struct objc_module {
    unsigned long version;
    unsigned long size;
    const char *name;
    Symtab symtab;
} *Module;

/* The receiver and the class for a message to super. */
struct objc_super {
    id receiver;
    Class class;
};

#ifdef __cplusplus
extern "C" {
#endif
id objc_getClass(const char *name);
id objc_getMetaClass(const char *name);
id objc_lookUpClass(const char *name);
void objc_addClass(Class cls);
NXHashTable *objc_getClasses(void);
Module *objc_getModules(void);
int objc_loadModules(char *files[], NXStream *stream, void (*callback)(Class, Category),
                     struct mach_header **header, char *debug_file);
long objc_unloadModules(NXStream *stream, void (*callback)(Class, Category));
void objc_setClassHandler(int (*handler)(const char *));
void objc_setMultithreaded(BOOL flag);

id objc_msgSend(id self, SEL op, ...);
id objc_msgSendSuper(struct objc_super *super, SEL op, ...);
id objc_msgSendv(id self, SEL op, unsigned arg_size, marg_list arg_frame);

id class_createInstance(Class cls, unsigned extra_bytes);
id class_createInstanceFromZone(Class cls, unsigned extra_bytes, NXZone *zone);
id object_copy(id obj, unsigned extra_bytes);
id object_copyFromZone(id obj, unsigned extra_bytes, NXZone *zone);
id object_realloc(id obj, unsigned size);
id object_reallocFromZone(id obj, unsigned size, NXZone *zone);
id object_dispose(id obj);
Ivar object_setInstanceVariable(id obj, const char *name, void *value);
Ivar object_getInstanceVariable(id obj, const char *name, void **value);

extern id (*_alloc)(Class cls, unsigned extra);
extern id (*_copy)(id obj, unsigned extra);
extern id (*_realloc)(id obj, unsigned size);
extern id (*_dealloc)(id obj);
extern id (*_zoneAlloc)(Class cls, unsigned extra, NXZone *zone);
extern id (*_zoneRealloc)(id obj, unsigned size, NXZone *zone);
extern id (*_zoneCopy)(id obj, unsigned extra, NXZone *zone);
extern void (*_error)(id obj, const char *format, va_list args);
#ifdef __cplusplus
}
#endif

#endif /* _OBJC_OBJC_RUNTIME_H_ */
