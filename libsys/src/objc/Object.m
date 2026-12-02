/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Object: the root class, and the default functions that make, copy and
 * release objects. */
/* NeXT code reads isa directly; the warning is for a later run time. */
#pragma clang diagnostic ignored "-Wdeprecated-objc-isa-usage"

#include <objc/Protocol.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void __objc_error(id obj, const char *format, ...);

/* Make an object of class cls with extra bytes after its instance
 * variables, in zone. All the bytes are 0. */
static id
zone_alloc(Class cls, unsigned extra, NXZone *zone)
{
    id obj;

    if (!zone)
        zone = NXDefaultMallocZone();
    obj = (id)NXZoneCalloc(zone, 1, cls->instance_size + extra);
    if (obj)
        obj->isa = cls;
    return obj;
}

/* Make an object of class cls in the default zone. */
static id
default_alloc(Class cls, unsigned extra)
{
    return zone_alloc(cls, extra, NXDefaultMallocZone());
}

/* Copy obj with extra bytes into zone. */
static id
zone_copy(id obj, unsigned extra, NXZone *zone)
{
    id copy = (*_zoneAlloc)(obj->isa, extra, zone);

    if (copy)
        memcpy(copy, obj, obj->isa->instance_size + extra);
    return copy;
}

/* Copy obj with extra bytes into the zone of obj. */
static id
default_copy(id obj, unsigned extra)
{
    return zone_copy(obj, extra, NXZoneFromPtr(obj));
}

/* Change the size of obj to size bytes, in zone. */
static id
zone_realloc(id obj, unsigned size, NXZone *zone)
{
    return (id)NXZoneRealloc(zone, obj, size);
}

/* Change the size of obj to size bytes, in its zone. */
static id
default_realloc(id obj, unsigned size)
{
    return zone_realloc(obj, size, NXZoneFromPtr(obj));
}

/* Release obj. Return nil. */
static id
default_dealloc(id obj)
{
    NXZone *zone = NXZoneFromPtr(obj);

    obj->isa = Nil;
    NXZoneFree(zone, obj);
    return nil;
}

id (*_alloc)(Class, unsigned) = default_alloc;
id (*_copy)(id, unsigned) = default_copy;
id (*_realloc)(id, unsigned) = default_realloc;
id (*_dealloc)(id) = default_dealloc;
id (*_zoneAlloc)(Class, unsigned, NXZone *) = zone_alloc;
id (*_zoneRealloc)(id, unsigned, NXZone *) = zone_realloc;
id (*_zoneCopy)(id, unsigned, NXZone *) = zone_copy;

/* Make an object of class cls. */
id
class_createInstance(Class cls, unsigned extra_bytes)
{
    return (*_alloc)(cls, extra_bytes);
}

/* Make an object of class cls in zone. */
id
class_createInstanceFromZone(Class cls, unsigned extra_bytes, NXZone *zone)
{
    return (*_zoneAlloc)(cls, extra_bytes, zone);
}

/* Copy obj. */
id
object_copy(id obj, unsigned extra_bytes)
{
    return (*_copy)(obj, extra_bytes);
}

/* Copy obj into zone. */
id
object_copyFromZone(id obj, unsigned extra_bytes, NXZone *zone)
{
    return (*_zoneCopy)(obj, extra_bytes, zone);
}

/* Change the size of obj. */
id
object_realloc(id obj, unsigned size)
{
    return (*_realloc)(obj, size);
}

/* Change the size of obj, in zone. */
id
object_reallocFromZone(id obj, unsigned size, NXZone *zone)
{
    return (*_zoneRealloc)(obj, size, zone);
}

/* Release obj. Return nil. */
id
object_dispose(id obj)
{
    return obj ? (*_dealloc)(obj) : nil;
}

/* Return the name of the class of obj. */
const char *
object_getClassName(id obj)
{
    return obj ? obj->isa->name : "nil";
}

/* Return the address of the extra bytes of obj. */
void *
object_getIndexedIvars(id obj)
{
    return (char *)obj + obj->isa->instance_size;
}

/* Set the instance variable with the name in obj to value (a pointer
 * size variable). Return the variable, or NULL. */
Ivar
object_setInstanceVariable(id obj, const char *name, void *value)
{
    Ivar v = obj ? class_getInstanceVariable(obj->isa, name) : NULL;

    if (v)
        *(void **)((char *)obj + v->ivar_offset) = value;
    return v;
}

/* Get the instance variable with the name in obj into *value. Return the
 * variable, or NULL. */
Ivar
object_getInstanceVariable(id obj, const char *name, void **value)
{
    Ivar v = obj ? class_getInstanceVariable(obj->isa, name) : NULL;

    if (v && value)
        *value = *(void **)((char *)obj + v->ivar_offset);
    return v;
}

/* Return YES if the protocol list (and the lists in it) has proto. */
static BOOL
list_conforms(struct objc_protocol_list *list, Protocol *proto)
{
    for (; list; list = list->next) {
        int i;
        for (i = 0; i < list->count; i++)
            if (list->list[i] == proto || [(Protocol *)list->list[i] conformsTo:proto])
                return YES;
    }
    return NO;
}

/* Return YES if class cls or a superclass conforms to proto. */
static BOOL
class_conforms(Class cls, Protocol *proto)
{
    for (; cls; cls = cls->super_class)
        if (list_conforms(cls->protocols, proto))
            return YES;
    return NO;
}

@implementation Object

/* Do nothing. A subclass can initialize itself here. */
+ initialize
{
    return self;
}

/* Initialize a new object. */
- init
{
    return self;
}

/* Make and initialize a new object. */
+ new
{
    return [[self alloc] init];
}

/* A class object cannot be released. */
+ free
{
    return nil;
}

/* Release the object. */
- free
{
    return object_dispose(self);
}

/* Make a new object. */
+ alloc
{
    return class_createInstance((Class)self, 0);
}

/* Make a new object in zone. */
+ allocFromZone:(NXZone *)zone
{
    return class_createInstanceFromZone((Class)self, 0, zone);
}

/* Copy the object. */
- copy
{
    return [self copyFromZone:[self zone]];
}

/* Copy the object into zone. */
- copyFromZone:(NXZone *)zone
{
    return object_copyFromZone(self, 0, zone);
}

/* Copy the object (its instance variables only). */
- shallowCopy
{
    return object_copy(self, 0);
}

/* Copy the object. A subclass also copies the objects it owns. */
- deepCopy
{
    return [self copy];
}

/* Return the zone of the object. */
- (NXZone *)zone
{
    NXZone *z = NXZoneFromPtr(self);

    return z ? z : NXDefaultMallocZone();
}

/* Return the class object. */
+ (Class)class
{
    return (Class)self;
}

/* Return the class of the object. */
- (Class)class
{
    return isa;
}

/* Return the superclass. */
+ (Class)superclass
{
    return ((Class)self)->super_class;
}

/* Return the superclass of the class of the object. */
- (Class)superclass
{
    return isa->super_class;
}

/* Return the name of the class. */
+ (const char *)name
{
    return ((Class)self)->name;
}

/* Return the name of the class of the object. */
- (const char *)name
{
    return isa->name;
}

/* Return the receiver. */
- self
{
    return self;
}

/* Return a hash value: the address of the object. */
- (unsigned int)hash
{
    return (unsigned int)self >> 2;
}

/* Return YES if anObject is the receiver. */
- (BOOL)isEqual:anObject
{
    return anObject == self;
}

/* Return YES if the object is of class aClassObject or a subclass. */
- (BOOL)isKindOf:aClassObject
{
    Class c;

    for (c = isa; c; c = c->super_class)
        if (c == (Class)aClassObject)
            return YES;
    return NO;
}

/* Return YES if the object is of class aClassObject. */
- (BOOL)isMemberOf:aClassObject
{
    return isa == (Class)aClassObject;
}

/* Return YES if the object is of the class with the name, or a subclass. */
- (BOOL)isKindOfClassNamed:(const char *)aClassName
{
    Class c;

    for (c = isa; c; c = c->super_class)
        if (strcmp(c->name, aClassName) == 0)
            return YES;
    return NO;
}

/* Return YES if the object is of the class with the name. */
- (BOOL)isMemberOfClassNamed:(const char *)aClassName
{
    return strcmp(isa->name, aClassName) == 0;
}

/* Return the version of the class. */
+ (int)version
{
    return class_getVersion((Class)self);
}

/* Set the version of the class. */
+ setVersion:(int)aVersion
{
    class_setVersion((Class)self, aVersion);
    return self;
}

/* Return YES if the object has a method for aSelector. */
- (BOOL)respondsTo:(SEL)aSelector
{
    return class_getInstanceMethod(isa, aSelector) != NULL;
}

/* Return YES if objects of the class have a method for aSelector. */
+ (BOOL)instancesRespondTo:(SEL)aSelector
{
    return class_getInstanceMethod((Class)self, aSelector) != NULL;
}

/* Return YES if the class conforms to aProtocol. */
+ (BOOL)conformsTo:(Protocol *)aProtocol
{
    return class_conforms((Class)self, aProtocol);
}

/* Return YES if the class of the object conforms to aProtocol. */
- (BOOL)conformsTo:(Protocol *)aProtocol
{
    return class_conforms(isa, aProtocol);
}

/* Return the IMP of the method for aSelector, or NULL. */
- (IMP)methodFor:(SEL)aSelector
{
    Method m = class_getInstanceMethod(isa, aSelector);

    return m ? m->method_imp : (IMP)0;
}

/* Return the IMP of the instance method for aSelector, or NULL. */
+ (IMP)instanceMethodFor:(SEL)aSelector
{
    Method m = class_getInstanceMethod((Class)self, aSelector);

    return m ? m->method_imp : (IMP)0;
}

/* Return the description of the method for aSelector (the name and the
 * types), or NULL. */
- (struct objc_method_description *)descriptionForMethod:(SEL)aSelector
{
    return (struct objc_method_description *)class_getInstanceMethod(isa, aSelector);
}

/* Return the description of the instance method for aSelector, or NULL. */
+ (struct objc_method_description *)descriptionForInstanceMethod:(SEL)aSelector
{
    return (struct objc_method_description *)class_getInstanceMethod((Class)self, aSelector);
}

/* Send aSelector to the object. */
- perform:(SEL)aSelector
{
    return objc_msgSend(self, aSelector);
}

/* Send aSelector with one argument. */
- perform:(SEL)aSelector with:anObject
{
    return objc_msgSend(self, aSelector, anObject);
}

/* Send aSelector with two arguments. */
- perform:(SEL)aSelector with:object1 with:object2
{
    return objc_msgSend(self, aSelector, object1, object2);
}

/* No method answers aSelector. A subclass can send the message to
 * another object here. The default reports the error. */
- forward:(SEL)aSelector :(marg_list)argFrame
{
    (void)argFrame;
    return [self doesNotRecognize:aSelector];
}

/* Send aSelector with the arguments in argFrame. */
- performv:(SEL)aSelector :(marg_list)argFrame
{
    Method m = class_getInstanceMethod(isa, aSelector);
    unsigned size = m ? method_getSizeOfArguments(m) : 2 * sizeof(id);

    return objc_msgSendv(self, aSelector, size, argFrame);
}

/* Let the class take the place of aClassObject. */
+ poseAs:aClassObject
{
    return (id)class_poseAs((Class)self, (Class)aClassObject);
}

/* Report that a subclass must implement aSelector. */
- subclassResponsibility:(SEL)aSelector
{
    return [self error:"subclass should override %s", sel_getName(aSelector)];
}

/* Report that aSelector is not implemented. */
- notImplemented:(SEL)aSelector
{
    return [self error:"method %s not implemented", sel_getName(aSelector)];
}

/* Report that no method answers aSelector. */
- doesNotRecognize:(SEL)aSelector
{
    return [self error:"%s does not recognize %s", isa->name, sel_getName(aSelector)];
}

/* Report an error with _error, which stops the program. */
- error:(const char *)aString, ...
{
    va_list ap;

    va_start(ap, aString);
    (*_error)(self, aString, ap);
    va_end(ap);
    return self;
}

/* Write the class name and the address of the object to stream. */
- (void)printForDebugger:(NXStream *)stream
{
    NXPrintf(stream, "<%s: 0x%lx>", isa->name, (unsigned long)self);
}

/* Write the object to a typed stream. Object has no data to write. */
- write:(NXTypedStream *)stream
{
    (void)stream;
    return self;
}

/* Read the object from a typed stream. Object has no data to read. */
- read:(NXTypedStream *)stream
{
    (void)stream;
    return self;
}

/* Called after the object is read. Return the object. */
- awake
{
    return self;
}

/* Called after the archive is read. Return nil to keep the object. */
- finishUnarchiving
{
    return nil;
}

/* Called before the object is written. */
- startArchiving:(NXTypedStream *)stream
{
    (void)stream;
    return self;
}

@end

@implementation Protocol

/* Return the name of the protocol. */
- (const char *)name
{
    return protocol_name;
}

/* Return YES if the protocol is aProtocolObject or includes it. */
- (BOOL)conformsTo:(Protocol *)aProtocolObject
{
    if (!aProtocolObject)
        return NO;
    if (strcmp(protocol_name, [aProtocolObject name]) == 0)
        return YES;
    return list_conforms(protocol_list, aProtocolObject);
}

/* Find aSel in list. */
static struct objc_method_description *
find_description(struct objc_method_description_list *list, SEL aSel)
{
    int i;

    if (list)
        for (i = 0; i < list->count; i++)
            if (list->list[i].name == aSel)
                return &list->list[i];
    return NULL;
}

/* Return the description of the instance method aSel of the protocol (or
 * of the protocols it includes), or NULL. */
- (struct objc_method_description *)descriptionForInstanceMethod:(SEL)aSel
{
    struct objc_method_description *d = find_description(instance_methods, aSel);
    struct objc_protocol_list *l;
    int i;

    for (l = protocol_list; !d && l; l = l->next)
        for (i = 0; !d && i < l->count; i++)
            d = [(Protocol *)l->list[i] descriptionForInstanceMethod:aSel];
    return d;
}

/* Return the description of the class method aSel, or NULL. */
- (struct objc_method_description *)descriptionForClassMethod:(SEL)aSel
{
    struct objc_method_description *d = find_description(class_methods, aSel);
    struct objc_protocol_list *l;
    int i;

    for (l = protocol_list; !d && l; l = l->next)
        for (i = 0; !d && i < l->count; i++)
            d = [(Protocol *)l->list[i] descriptionForClassMethod:aSel];
    return d;
}

@end
