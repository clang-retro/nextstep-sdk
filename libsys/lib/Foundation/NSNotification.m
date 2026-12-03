/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Notifications and the notification center. The center keeps a list
 * of observations: the observer, the selector, the name (nil for all
 * names) and the object (nil for all objects). The center does not
 * retain the observers or the objects.
 */
#import "NSPrivate.h"
#import <foundation/NSNotification.h>

#include <stdlib.h>

@interface _NSNotification : NSNotification {
    NSString *name;
    id object;
}
- initWithName:(NSString *)aName object:anObject;
@end

@implementation NSNotification

/* Return a new instance of the concrete notification class. */
+ allocWithZone:(NSZone *)zone
{
    if (self == [NSNotification class])
        return (id)NSAllocateObject([_NSNotification class], 0, zone);
    return (id)NSAllocateObject(self, 0, zone);
}

/* Return an autoreleased notification. The name is copied and the
 * object is retained. */
+ (NSNotification *)notificationWithName:(NSString *)name object:object
{
    return [[[_NSNotification alloc] initWithName:name object:object] autorelease];
}

/* Return the name. Subclasses override this. */
- (NSString *)notificationName
{
    _NSRaise(NSInvalidArgumentException, "%s must implement notificationName", isa->name);
}

/* Return the object. Subclasses override this. */
- notificationObject
{
    _NSRaise(NSInvalidArgumentException, "%s must implement notificationObject", isa->name);
}

/* Notifications do not change: return the notification retained. */
- copyWithZone:(NSZone *)zone
{
    return [self retain];
}

/* Return the public class NSNotification. */
- (Class)classForCoder
{
    return [NSNotification class];
}

/* Write the name and the object. */
- (void)encodeWithCoder:(NSCoder *)aCoder
{
    [aCoder encodeObject:[self notificationName]];
    [aCoder encodeObject:[self notificationObject]];
}

/* Read the name and the object. */
- initWithCoder:(NSCoder *)aDecoder
{
    NSString *n = [aDecoder decodeObject];
    id o = [aDecoder decodeObject];
    [self release];
    return [[_NSNotification alloc] initWithName:n object:o];
}

/* Return "<name> object: <description>". */
- (NSString *)description
{
    return [NSString
        stringWithFormat:@"%@ object: %@", [self notificationName], [self notificationObject]];
}

@end

@implementation _NSNotification

/* Initialize the notification with a copy of aName and anObject
 * (retained). */
- initWithName:(NSString *)aName object:anObject
{
    name = [aName copyWithZone:NULL];
    object = [anObject retain];
    return self;
}

/* Release the name and the object. */
- (void)dealloc
{
    [name release];
    [object release];
    [super dealloc];
}

/* Return the name. */
- (NSString *)notificationName
{
    return name;
}

/* Return the object. */
- notificationObject
{
    return object;
}

@end

/* One observation. */
struct observation {
    unsigned serial;
    id observer;
    SEL selector;
    NSString *name;
    id object;
};

/* The list of observations of a center. */
@interface _NSObservationList : NSObject {
  @public
    struct observation *items;
    unsigned count;
    unsigned cap;
    unsigned serial;
}
@end

@implementation _NSObservationList

/* Free the list and release the names. */
- (void)dealloc
{
    unsigned i;
    for (i = 0; i < count; i++)
        [items[i].name release];
    free(items);
    [super dealloc];
}

@end

/* Return YES if the observation with the serial number s is in the
 * list. */
static BOOL
has_serial(_NSObservationList *l, unsigned s)
{
    unsigned i;
    for (i = 0; i < l->count; i++)
        if (l->items[i].serial == s)
            return YES;
    return NO;
}

@implementation NSNotificationCenter

/* Return the observation list of the center, made the first time. */
static _NSObservationList *
list_of(NSNotificationCenter *c)
{
    if (!c->_noNotificationNameRegistry)
        c->_noNotificationNameRegistry = [[_NSObservationList alloc] init];
    return c->_noNotificationNameRegistry;
}

/* Return the notification center of the program. */
+ (NSNotificationCenter *)defaultCenter
{
    static NSNotificationCenter *center;
    if (!center)
        center = [[NSNotificationCenter alloc] init];
    return center;
}

/* Release the observation list. */
- (void)dealloc
{
    [_noNotificationNameRegistry release];
    [super dealloc];
}

/* Register observer to get selector (with the notification as argument)
 * for each notification with the name (nil for all names) from the
 * object (nil for all objects). */
- (void)addObserver:observer
            selector:(SEL)selector
    notificationName:(NSString *)notificationName
              object:object
{
    _NSObservationList *l = list_of(self);
    struct observation *o;
    if (l->count == l->cap) {
        l->cap = l->cap ? l->cap * 2 : 16;
        l->items = realloc(l->items, l->cap * sizeof(*l->items));
    }
    o = &l->items[l->count++];
    o->serial = ++l->serial;
    o->observer = observer;
    o->selector = selector;
    o->name = [notificationName copyWithZone:NULL];
    o->object = object;
}

/* Remove the observations of observer with the name and the object. A
 * nil name or object matches only nil. */
- (void)removeObserver:observer notificationName:(NSString *)notificationName object:object
{
    _NSObservationList *l = list_of(self);
    unsigned i, k = 0;
    for (i = 0; i < l->count; i++) {
        struct observation *o = &l->items[i];
        BOOL same_name = o->name == notificationName ||
                         (o->name && notificationName && [o->name isEqual:notificationName]);
        if (o->observer == observer && same_name && o->object == object) {
            [o->name release];
            continue;
        }
        l->items[k++] = *o;
    }
    l->count = k;
}

/* Remove all the observations of observer. */
- (void)removeObserver:observer
{
    _NSObservationList *l = list_of(self);
    unsigned i, k = 0;
    for (i = 0; i < l->count; i++) {
        if (l->items[i].observer == observer) {
            [l->items[i].name release];
            continue;
        }
        l->items[k++] = l->items[i];
    }
    l->count = k;
}

/* Send the notification to each observer that registered for its name
 * and its object. An observation that an observer removes during the
 * post gets no message. */
- (void)postNotification:(NSNotification *)notification
{
    _NSObservationList *l = list_of(self);
    NSString *name = [notification notificationName];
    id object = [notification notificationObject];
    unsigned i, n = 0;
    struct observation *snap;

    [notification retain];
    snap = malloc((l->count ? l->count : 1) * sizeof(*snap));
    for (i = 0; i < l->count; i++) {
        struct observation *o = &l->items[i];
        if (o->name && !(name && [o->name isEqual:name]))
            continue;
        if (o->object && o->object != object)
            continue;
        snap[n++] = *o;
    }
    for (i = 0; i < n; i++)
        if (has_serial(l, snap[i].serial))
            objc_msgSend(snap[i].observer, snap[i].selector, notification);
    free(snap);
    [notification release];
}

/* Make a notification with the name and the object, and post it. */
- (void)postNotificationName:(NSString *)notificationName object:object
{
    [self postNotification:[NSNotification notificationWithName:notificationName object:object]];
}

@end
