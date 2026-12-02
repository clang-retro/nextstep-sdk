/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Object: the root class (NeXTSTEP SDK). */
#ifndef _OBJC_OBJECT_H_
#define _OBJC_OBJECT_H_

#include <objc/objc-runtime.h>

typedef struct _NXTypedStream NXTypedStream;
@class Protocol;
struct objc_method_description;

__attribute__((objc_root_class))
@interface Object
{
    Class isa;
}

+ initialize;
- init;
+ new;
+ free;
- free;
+ alloc;
+ allocFromZone:(NXZone *)zone;
- copy;
- copyFromZone:(NXZone *)zone;
- shallowCopy;
- deepCopy;
- (NXZone *)zone;

+ (Class)class;
- (Class)class;
+ (Class)superclass;
- (Class)superclass;
+ (const char *)name;
- (const char *)name;
- self;
- (unsigned int)hash;
- (BOOL)isEqual:anObject;

- (BOOL)isKindOf:aClassObject;
- (BOOL)isMemberOf:aClassObject;
- (BOOL)isKindOfClassNamed:(const char *)aClassName;
- (BOOL)isMemberOfClassNamed:(const char *)aClassName;

+ (int)version;
+ setVersion:(int)aVersion;

- (BOOL)respondsTo:(SEL)aSelector;
+ (BOOL)instancesRespondTo:(SEL)aSelector;
+ (BOOL)conformsTo:(Protocol *)aProtocol;
- (BOOL)conformsTo:(Protocol *)aProtocol;
- (IMP)methodFor:(SEL)aSelector;
+ (IMP)instanceMethodFor:(SEL)aSelector;
- (struct objc_method_description *)descriptionForMethod:(SEL)aSelector;
+ (struct objc_method_description *)descriptionForInstanceMethod:(SEL)aSelector;

- perform:(SEL)aSelector;
- perform:(SEL)aSelector with:anObject;
- perform:(SEL)aSelector with:object1 with:object2;
- forward:(SEL)aSelector :(marg_list)argFrame;
- performv:(SEL)aSelector :(marg_list)argFrame;

+ poseAs:aClassObject;

- subclassResponsibility:(SEL)aSelector;
- notImplemented:(SEL)aSelector;
- doesNotRecognize:(SEL)aSelector;
- error:(const char *)aString, ...;

- (void)printForDebugger:(NXStream *)stream;
- write:(NXTypedStream *)stream;
- read:(NXTypedStream *)stream;
- awake;
- finishUnarchiving;
- startArchiving:(NXTypedStream *)stream;

@end

#endif /* _OBJC_OBJECT_H_ */
