/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * NSCoder, NSArchiver and NSUnarchiver.
 *
 * The archive format is the SDK's own format. It is not the format of
 * NeXT's NSArchiver. All numbers are big-endian.
 *
 *   archive  = "NSArc" version(1 byte, 1) system-version(4) value...
 *   object   = 0 (nil) | 1 class value... 3 (new) | 2 number(4) (again)
 *   class    = 0 (Nil) | 1 name version(4) class (new; the class
 *              is the superclass) | 2 number(4) (again)
 *   string   = 0 (NULL) | 1 length(4) bytes
 *
 * Objects and classes get numbers from 1 in the order of their first
 * write. A C value has the size of its type: 1, 2, 4 or 8 bytes. A
 * float and a double are the IEEE bits.
 */
#import "NSPrivate.h"
#import <foundation/NSArchiver.h>

#include <stdlib.h>
#include <string.h>

/* The largest alignment of a member of a structure. */
#if defined(__m68k__)
#define MAX_ALIGN 2
#else
#define MAX_ALIGN 4
#endif

#define SYSTEM_VERSION 1000

/* A table from pointers to numbers (open addressing). */
struct ptab {
    const void **keys;
    unsigned *vals;
    unsigned size;
    unsigned count;
};

/* Return the slot of key in t. */
static unsigned
ptab_slot(struct ptab *t, const void *key)
{
    unsigned i = (unsigned)(((unsigned long)key >> 2) * 2654435761UL) & (t->size - 1);
    while (t->keys[i] && t->keys[i] != key)
        i = (i + 1) & (t->size - 1);
    return i;
}

/* Return the number of key, or 0. */
static unsigned
ptab_get(struct ptab *t, const void *key)
{
    unsigned i;
    if (!t->size)
        return 0;
    i = ptab_slot(t, key);
    return t->keys[i] ? t->vals[i] : 0;
}

/* Set the number of key. */
static void
ptab_put(struct ptab *t, const void *key, unsigned val)
{
    unsigned i;
    if ((t->count + 1) * 2 > t->size) {
        struct ptab old = *t;
        t->size = old.size ? old.size * 2 : 64;
        t->keys = calloc(t->size, sizeof(void *));
        t->vals = calloc(t->size, sizeof(unsigned));
        t->count = 0;
        for (i = 0; i < old.size; i++)
            if (old.keys[i])
                ptab_put(t, old.keys[i], old.vals[i]);
        free(old.keys);
        free(old.vals);
    }
    i = ptab_slot(t, key);
    if (!t->keys[i])
        t->count++;
    t->keys[i] = key;
    t->vals[i] = val;
}

/* Free the table. */
static void
ptab_free(struct ptab *t)
{
    free(t->keys);
    free(t->vals);
    memset(t, 0, sizeof(*t));
}

/* A list of the objects and classes that the unarchiver read, by
 * number. */
struct olist {
    id *items;
    unsigned count;
    unsigned cap;
};

/* Add obj to the list and return its number (from 1). */
static unsigned
olist_add(struct olist *l, id obj)
{
    if (l->count == l->cap) {
        l->cap = l->cap ? l->cap * 2 : 64;
        l->items = realloc(l->items, l->cap * sizeof(id));
    }
    l->items[l->count++] = obj;
    return l->count;
}

/* Move *t past the type qualifiers. */
static void
skip_qualifiers(const char **t)
{
    while (**t && strchr("rnNoORV", **t))
        (*t)++;
}

@implementation NSCoder

/* Write the C value of the type at addr. Subclasses override this. */
- (void)encodeValueOfObjCType:(const char *)type at:(const void *)addr
{
    _NSRaise(NSInvalidArgumentException, "%s must implement encodeValueOfObjCType:at:", isa->name);
}

/* Write a data object. Subclasses override this. */
- (void)encodeDataObject:(NSData *)aData
{
    _NSRaise(NSInvalidArgumentException, "%s must implement encodeDataObject:", isa->name);
}

/* Read a C value of the type into addr. Subclasses override this. */
- (void)decodeValueOfObjCType:(const char *)type at:(void *)addr
{
    _NSRaise(NSInvalidArgumentException, "%s must implement decodeValueOfObjCType:at:", isa->name);
}

/* Read a data object. Subclasses override this. */
- (NSData *)decodeDataObject
{
    _NSRaise(NSInvalidArgumentException, "%s must implement decodeDataObject", isa->name);
}

/* Return the version of the class in the archive. Subclasses override
 * this. */
- (unsigned)versionForClassName:(NSString *)className
{
    _NSRaise(NSInvalidArgumentException, "%s must implement versionForClassName:", isa->name);
}

/* Write the object (nil is permitted). */
- (void)encodeObject:object
{
    [self encodeValueOfObjCType:@encode(id) at:&object];
}

/* Write the property list as the text of its description. */
- (void)encodePropertyList:plist
{
    NSData *d = plist ? [[plist description] dataUsingEncoding:NSUTFStringEncoding] : [NSData data];
    [self encodeDataObject:d];
}

/* Write the object. */
- (void)encodeRootObject:rootObject
{
    [self encodeObject:rootObject];
}

/* Write the object. */
- (void)encodeBycopyObject:anObject
{
    [self encodeObject:anObject];
}

/* Write the object. */
- (void)encodeConditionalObject:object
{
    [self encodeObject:object];
}

/* Write the values. Each type in types has an address argument. */
- (void)encodeValuesOfObjCTypes:(const char *)types, ...
{
    va_list ap;
    va_start(ap, types);
    while (*types) {
        const char *start = types;
        unsigned a;
        char one[256];
        if (!_NSTypeSize(&types, &a) || (unsigned)(types - start) >= sizeof(one))
            break;
        memcpy(one, start, types - start);
        one[types - start] = 0;
        [self encodeValueOfObjCType:one at:va_arg(ap, void *)];
    }
    va_end(ap);
}

/* Write count values of the type from array. */
- (void)encodeArrayOfObjCType:(const char *)type count:(unsigned)count at:(const void *)array
{
    const char *t = type;
    unsigned a, size = _NSTypeSize(&t, &a), i;
    for (i = 0; i < count; i++)
        [self encodeValueOfObjCType:type at:(const char *)array + i * size];
}

/* Read an object and return it autoreleased. */
- decodeObject
{
    id obj = nil;
    [self decodeValueOfObjCType:@encode(id) at:&obj];
    return [obj autorelease];
}

/* Read a property list that encodePropertyList: wrote. */
- decodePropertyList
{
    NSData *d = [self decodeDataObject];
    NSString *s;
    if ([d length] == 0)
        return nil;
    s = [[[NSString alloc] initWithData:d encoding:NSUTFStringEncoding] autorelease];
    return [s propertyList];
}

/* Read the values. Each type in types has an address argument. */
- (void)decodeValuesOfObjCTypes:(const char *)types, ...
{
    va_list ap;
    va_start(ap, types);
    while (*types) {
        const char *start = types;
        unsigned a;
        char one[256];
        if (!_NSTypeSize(&types, &a) || (unsigned)(types - start) >= sizeof(one))
            break;
        memcpy(one, start, types - start);
        one[types - start] = 0;
        [self decodeValueOfObjCType:one at:va_arg(ap, void *)];
    }
    va_end(ap);
}

/* Read count values of the type into array. */
- (void)decodeArrayOfObjCType:(const char *)itemType count:(unsigned)count at:(void *)array
{
    const char *t = itemType;
    unsigned a, size = _NSTypeSize(&t, &a), i;
    for (i = 0; i < count; i++)
        [self decodeValueOfObjCType:itemType at:(char *)array + i * size];
}

/* NSCoder ignores the zone. */
- (void)setObjectZone:(NSZone *)zone
{
}

/* Return the default zone. */
- (NSZone *)objectZone
{
    return NSDefaultMallocZone();
}

/* Return the version of the system that wrote the archive. */
- (unsigned)systemVersion
{
    return SYSTEM_VERSION;
}

/* Write an old object (a subclass of Object) as a typed stream
 * buffer. */
- (void)encodeNXObject:(Object *)object
{
    int len = 0;
    char *buf = NXWriteRootObjectToBuffer(object, &len);
    [self encodeDataObject:[NSData dataWithBytes:buf length:len]];
    NXFreeObjectBuffer(buf, len);
}

/* Read an old object that encodeNXObject: wrote. */
- (Object *)decodeNXObject
{
    NSData *d = [self decodeDataObject];
    return NXReadObjectFromBuffer([d bytes], (int)[d length]);
}

@end

/* The state of the archiver: the ivars pointerTable and stringTable
 * point to these. */
struct arch_state {
    struct ptab numbers; /* object or class -> number */
    unsigned next;       /* the last number */
};

@implementation NSArchiver

/* Return the state of the archiver. */
static struct arch_state *
arch(NSArchiver *self)
{
    return (struct arch_state *)self->pointerTable;
}

/* Initialize the archiver to write to mdata (retained). Write the archive
 * header. */
- initForWritingWithMutableData:(NSMutableData *)m
{
    unsigned char head[10] = {
        'N', 'S', 'A', 'r', 'c', 1, 0, 0, SYSTEM_VERSION >> 8, SYSTEM_VERSION & 0xff};
    self = [super init];
    mdata = [m retain];
    pointerTable = calloc(1, sizeof(struct arch_state));
    [mdata appendBytes:head length:sizeof(head)];
    return self;
}

/* Initialize the archiver with a new data object. */
- init
{
    return [self initForWritingWithMutableData:[NSMutableData dataWithCapacity:0]];
}

/* Release the data and free the tables. */
- (void)dealloc
{
    [mdata release];
    if (pointerTable) {
        ptab_free(&arch(self)->numbers);
        free(pointerTable);
    }
    if (ids)
        NXFreeHashTable(ids);
    [super dealloc];
}

/* Return the data that the archiver writes to. */
- (NSMutableData *)archiverData
{
    return mdata;
}

/* Write n bytes, except in the first pass of encodeRootObject:. */
static void
put(NSArchiver *self, const void *b, unsigned n)
{
    if (!self->noteConditionals)
        [self->mdata appendBytes:b length:n];
}

/* Write one byte. */
static void
put8(NSArchiver *self, unsigned v)
{
    unsigned char b = (unsigned char)v;
    put(self, &b, 1);
}

/* Write a 32-bit number. */
static void
put32(NSArchiver *self, unsigned long v)
{
    unsigned char b[4];
    b[0] = (unsigned char)(v >> 24);
    b[1] = (unsigned char)(v >> 16);
    b[2] = (unsigned char)(v >> 8);
    b[3] = (unsigned char)v;
    put(self, b, 4);
}

/* Write a C string, or NULL. */
static void
put_cstring(NSArchiver *self, const char *s)
{
    if (!s) {
        put8(self, 0);
        return;
    }
    put8(self, 1);
    put32(self, strlen(s));
    put(self, s, strlen(s));
}

/* Write a class and its superclasses. */
static void
put_class(NSArchiver *self, Class cls)
{
    struct arch_state *st = arch(self);
    unsigned n;
    if (!cls) {
        put8(self, 0);
        return;
    }
    if (self->noteConditionals)
        return;
    n = ptab_get(&st->numbers, cls);
    if (n) {
        put8(self, 2);
        put32(self, n);
        return;
    }
    ptab_put(&st->numbers, cls, ++st->next);
    put8(self, 1);
    put_cstring(self,
                [[NSArchiver classNameEncodedForTrueClassName:NSStringFromClass(cls)] cString]);
    put32(self, (unsigned long)[cls version]);
    put_class(self, cls->super_class);
}

/* Write an object: nil, a number for an object that is in the archive,
 * or the class and the contents. */
static void
put_object(NSArchiver *self, id obj)
{
    struct arch_state *st = arch(self);
    unsigned n;
    if (obj)
        obj = [obj replacementObjectForArchiver:self];
    if (!obj) {
        put8(self, 0);
        return;
    }
    if (self->noteConditionals) {
        /* The first pass: note each object that is written without
         * a condition. */
        if (NXHashMember(self->ids, obj))
            return;
        NXHashInsert(self->ids, obj);
        [obj encodeWithCoder:self];
        return;
    }
    n = ptab_get(&st->numbers, obj);
    if (n) {
        put8(self, 2);
        put32(self, n);
        return;
    }
    ptab_put(&st->numbers, obj, ++st->next);
    put8(self, 1);
    put_class(self, [obj classForArchiver]);
    [obj encodeWithCoder:self];
    put8(self, 3);
}

/* Write the C value of the type at addr. */
static void
put_value(NSArchiver *self, const char *type, const void *addr)
{
    const unsigned char *p = addr;
    skip_qualifiers(&type);
    switch (*type) {
    case 'c':
    case 'C':
        put(self, p, 1);
        break;
    case 's':
    case 'S':
        put32(self, *(const unsigned short *)p);
        break;
    case 'i':
    case 'I':
    case 'l':
    case 'L':
    case 'f':
        put32(self, *(const unsigned long *)p);
        break;
    case 'q':
    case 'Q':
    case 'd': {
        unsigned long long v;
        memcpy(&v, p, 8);
        put32(self, (unsigned long)(v >> 32));
        put32(self, (unsigned long)(v & 0xffffffffUL));
        break;
    }
    case '*':
    case '%':
        put_cstring(self, *(const char *const *)p);
        break;
    case ':': {
        SEL s = *(const SEL *)p;
        put_cstring(self, s ? sel_getName(s) : NULL);
        break;
    }
    case '#':
        put_class(self, *(const Class *)p);
        break;
    case '@':
        put_object(self, *(const id *)p);
        break;
    case '^': {
        const void *q = *(const void *const *)p;
        put8(self, q != NULL);
        if (q)
            put_value(self, type + 1, q);
        break;
    }
    case '[': {
        const char *t = type + 1;
        unsigned n = (unsigned)strtoul(t, (char **)&t, 10), a, i;
        const char *et = t;
        unsigned es = _NSTypeSize(&t, &a);
        for (i = 0; i < n; i++)
            put_value(self, et, p + i * es);
        break;
    }
    case '{': {
        const char *t = type + 1;
        unsigned off = 0;
        while (*t && *t != '=' && *t != '}')
            t++;
        if (*t == '=')
            t++;
        while (*t && *t != '}') {
            const char *ft = t;
            unsigned a, fs = _NSTypeSize(&t, &a);
            if (!fs)
                break;
            if (a > MAX_ALIGN)
                a = MAX_ALIGN;
            off = (off + a - 1) / a * a;
            put_value(self, ft, p + off);
            off += fs;
        }
        break;
    }
    default:
        _NSRaise(NSInvalidArgumentException, "NSArchiver: cannot encode the type %s", type);
    }
}

/* Write the C value of the type at addr. */
- (void)encodeValueOfObjCType:(const char *)type at:(const void *)addr
{
    put_value(self, type, addr);
}

/* Write a data object: the length and the bytes. */
- (void)encodeDataObject:(NSData *)aData
{
    put32(self, [aData length]);
    put(self, [aData bytes], [aData length]);
}

/* Write the object graph. Objects that only encodeConditionalObject:
 * writes become nil. */
- (void)encodeRootObject:rootObject
{
    if (ids)
        _NSRaise(NSInvalidArgumentException, "encodeRootObject: cannot be called recursively");
    ids = NXCreateHashTable(NXPtrPrototype, 0, NULL);
    noteConditionals = YES;
    put_object(self, rootObject);
    noteConditionals = NO;
    put_object(self, rootObject);
    NXFreeHashTable(ids);
    ids = NULL;
}

/* Write the object if encodeRootObject: writes it without a condition.
 * Otherwise write nil. Outside encodeRootObject:, write the object. */
- (void)encodeConditionalObject:object
{
    if (noteConditionals)
        return;
    if (ids && object) {
        id r = [object replacementObjectForArchiver:self];
        if (r && !NXHashMember(ids, r)) {
            put8(self, 0);
            return;
        }
    }
    put_object(self, object);
}

/* Write count values of the type from array. */
- (void)encodeArrayOfObjCType:(const char *)type count:(unsigned)count at:(const void *)array
{
    [super encodeArrayOfObjCType:type count:count at:array];
}

/* Return the version of the class (the archiver writes the current
 * version). */
- (unsigned)versionForClassName:(NSString *)className
{
    Class c = NSClassFromString(className);
    return c ? (unsigned)[c version] : NSNotFound;
}

/* Return autoreleased data with the archive of the object graph. */
+ (NSData *)archivedDataWithRootObject:rootObject
{
    NSMutableData *m = [NSMutableData dataWithCapacity:256];
    NSArchiver *a = [[self alloc] initForWritingWithMutableData:m];
    [a encodeRootObject:rootObject];
    [a release];
    return m;
}

/* Write the archive of the object graph to the file. Return YES if the
 * write is successful. */
+ (BOOL)archiveRootObject:rootObject toFile:(NSString *)path
{
    return [[self archivedDataWithRootObject:rootObject] writeToFile:path atomically:YES];
}

/* Return the name that the archive uses for the class trueName. */
+ (NSString *)classNameEncodedForTrueClassName:(NSString *)trueName
{
    return trueName;
}

@end

/* The state of the unarchiver: the ivar pointerTable points to this. */
struct unarch_state {
    struct olist items; /* number - 1 -> object or class */
};

static NSMutableDictionary *class_renames;

@implementation NSUnarchiver

/* Return the state of the unarchiver. */
static struct unarch_state *
unarch(NSUnarchiver *self)
{
    return (struct unarch_state *)self->pointerTable;
}

/* Raise NSArchiverArchiveInconsistency. */
static void __attribute__((noreturn))
bad_archive(const char *what)
{
    _NSRaise(NSArchiverArchiveInconsistency, "NSUnarchiver: %s", what);
}

/* Return a pointer to the next n bytes, and move the cursor past them. */
static const unsigned char *
get(NSUnarchiver *self, unsigned n)
{
    const unsigned char *b = [self->data bytes];
    if (self->cursor + n > [self->data length] || self->cursor + n < self->cursor)
        bad_archive("the archive ends too soon");
    self->cursor += n;
    return b + self->cursor - n;
}

/* Read one byte. */
static unsigned
get8(NSUnarchiver *self)
{
    return *get(self, 1);
}

/* Read a 32-bit number. */
static unsigned long
get32(NSUnarchiver *self)
{
    const unsigned char *b = get(self, 4);
    return ((unsigned long)b[0] << 24) | ((unsigned long)b[1] << 16) | ((unsigned long)b[2] << 8) |
           b[3];
}

/* Read a C string into a new buffer (malloc), or return NULL. */
static char *
get_cstring(NSUnarchiver *self)
{
    unsigned long n;
    char *s;
    if (get8(self) == 0)
        return NULL;
    n = get32(self);
    s = malloc(n + 1);
    memcpy(s, get(self, n), n);
    s[n] = 0;
    return s;
}

/* Initialize the unarchiver to read the archive in d. */
- initForReadingWithData:(NSData *)d
{
    const unsigned char *h;
    self = [super init];
    data = [d retain];
    pointerTable = calloc(1, sizeof(struct unarch_state));
    classVersions = [[NSMutableDictionary alloc] init];
    objectZone = NSDefaultMallocZone();
    h = get(self, 10);
    if (memcmp(h, "NSArc", 5) != 0)
        bad_archive("the data is not an archive");
    streamerVersion = (signed char)h[5];
    systemVersion = ((unsigned)h[6] << 24) | ((unsigned)h[7] << 16) | ((unsigned)h[8] << 8) | h[9];
    return self;
}

/* Release the data and free the tables. */
- (void)dealloc
{
    [data release];
    [(id)classVersions release];
    if (pointerTable) {
        free(unarch(self)->items.items);
        free(pointerTable);
    }
    [super dealloc];
}

/* Set the zone for the objects that the unarchiver makes. */
- (void)setObjectZone:(NSZone *)zone
{
    objectZone = zone ? zone : NSDefaultMallocZone();
}

/* Return the zone for the objects that the unarchiver makes. */
- (NSZone *)objectZone
{
    return objectZone;
}

/* Return YES if no more data follows. */
- (BOOL)isAtEnd
{
    return cursor >= [data length];
}

/* Return the version of the system that wrote the archive. */
- (unsigned)systemVersion
{
    return systemVersion;
}

/* Return the version of the class in the archive, or NSNotFound. */
- (unsigned)versionForClassName:(NSString *)className
{
    NSNumber *v = [(NSDictionary *)classVersions objectForKey:className];
    return v ? [v unsignedIntValue] : NSNotFound;
}

/* Return the item (object or class) with the number n. */
static id
item(NSUnarchiver *self, unsigned long n)
{
    struct unarch_state *st = unarch(self);
    if (n == 0 || n > st->items.count)
        bad_archive("a reference to an object that is not in the archive");
    return st->items.items[n - 1];
}

/* Read a class and its superclasses. */
static Class
get_class(NSUnarchiver *self)
{
    unsigned tag = get8(self);
    unsigned n;
    char *name;
    NSString *s;
    unsigned long version;
    Class cls;
    if (tag == 0)
        return Nil;
    if (tag == 2)
        return (Class)item(self, get32(self));
    if (tag != 1)
        bad_archive("a class has a bad tag");
    n = olist_add(&unarch(self)->items, nil);
    name = get_cstring(self);
    if (!name)
        bad_archive("a class has no name");
    s = [NSString stringWithCString:name];
    free(name);
    version = get32(self);
    [(NSMutableDictionary *)self->classVersions setObject:[NSNumber numberWithUnsignedInt:version]
                                                   forKey:s];
    get_class(self);
    s = [NSUnarchiver classNameDecodedForArchiveClassName:s];
    cls = NSClassFromString(s);
    if (!cls)
        _NSRaise(NSArchiverClassError, "NSUnarchiver: the class %s is not in the program",
                 [s cString]);
    unarch(self)->items.items[n - 1] = (id)cls;
    return cls;
}

/* Read an object. Return it retained (owned by the caller). */
static id
get_object(NSUnarchiver *self)
{
    unsigned tag = get8(self), n;
    Class cls;
    id obj, r;
    if (tag == 0)
        return nil;
    if (tag == 2)
        return [item(self, get32(self)) retain];
    if (tag != 1)
        bad_archive("an object has a bad tag");
    n = olist_add(&unarch(self)->items, nil);
    cls = get_class(self);
    if (!cls)
        bad_archive("an object has no class");
    obj = [cls allocWithZone:self->objectZone];
    unarch(self)->items.items[n - 1] = obj;
    r = [obj initWithCoder:self];
    if (r != obj)
        unarch(self)->items.items[n - 1] = r;
    obj = r;
    r = [obj awakeAfterUsingCoder:self];
    if (r != obj)
        unarch(self)->items.items[n - 1] = r;
    if (get8(self) != 3)
        bad_archive("an object does not end correctly");
    return r;
}

/* Read the C value of the type into addr. */
static void
get_value(NSUnarchiver *self, const char *type, void *addr)
{
    unsigned char *p = addr;
    skip_qualifiers(&type);
    switch (*type) {
    case 'c':
    case 'C':
        *p = (unsigned char)get8(self);
        break;
    case 's':
    case 'S':
        *(unsigned short *)p = (unsigned short)get32(self);
        break;
    case 'i':
    case 'I':
    case 'l':
    case 'L':
    case 'f':
        *(unsigned long *)p = get32(self);
        break;
    case 'q':
    case 'Q':
    case 'd': {
        unsigned long long v = (unsigned long long)get32(self) << 32;
        v |= get32(self);
        memcpy(p, &v, 8);
        break;
    }
    case '*':
    case '%':
        *(char **)p = get_cstring(self);
        break;
    case ':': {
        char *s = get_cstring(self);
        *(SEL *)p = s ? sel_getUid(s) : (SEL)0;
        free(s);
        break;
    }
    case '#':
        *(Class *)p = get_class(self);
        break;
    case '@':
        *(id *)p = get_object(self);
        break;
    case '^': {
        if (get8(self)) {
            const char *t = type + 1;
            unsigned a, size = _NSTypeSize(&t, &a);
            void *q = malloc(size ? size : 1);
            get_value(self, type + 1, q);
            *(void **)p = q;
        } else {
            *(void **)p = NULL;
        }
        break;
    }
    case '[': {
        const char *t = type + 1;
        unsigned n = (unsigned)strtoul(t, (char **)&t, 10), a, i;
        const char *et = t;
        unsigned es = _NSTypeSize(&t, &a);
        for (i = 0; i < n; i++)
            get_value(self, et, p + i * es);
        break;
    }
    case '{': {
        const char *t = type + 1;
        unsigned off = 0;
        while (*t && *t != '=' && *t != '}')
            t++;
        if (*t == '=')
            t++;
        while (*t && *t != '}') {
            const char *ft = t;
            unsigned a, fs = _NSTypeSize(&t, &a);
            if (!fs)
                break;
            if (a > MAX_ALIGN)
                a = MAX_ALIGN;
            off = (off + a - 1) / a * a;
            get_value(self, ft, p + off);
            off += fs;
        }
        break;
    }
    default:
        _NSRaise(NSInvalidArgumentException, "NSUnarchiver: cannot decode the type %s", type);
    }
}

/* Read the C value of the type into addr. Objects are retained and C
 * strings are from malloc: the caller must release or free them. */
- (void)decodeValueOfObjCType:(const char *)type at:(void *)addr
{
    get_value(self, type, addr);
}

/* Read a data object and return it autoreleased. */
- (NSData *)decodeDataObject
{
    unsigned long n = get32(self);
    return [NSData dataWithBytes:get(self, n) length:n];
}

/* Read count values of the type into array. */
- (void)decodeArrayOfObjCType:(const char *)itemType count:(unsigned)count at:(void *)array
{
    [super decodeArrayOfObjCType:itemType count:count at:array];
}

/* Read the root object of the archive in d. Return it autoreleased. */
+ unarchiveObjectWithData:(NSData *)d
{
    NSUnarchiver *u = [[self alloc] initForReadingWithData:d];
    id obj = [u decodeObject];
    [u release];
    return obj;
}

/* Read the root object of the archive in the file. Return nil if the
 * file cannot be read. */
+ unarchiveObjectWithFile:(NSString *)path
{
    NSData *d = [NSData dataWithContentsOfFile:path];
    return d ? [self unarchiveObjectWithData:d] : nil;
}

/* Make objects of the archive class inArchiveName objects of the class
 * trueName when they are read. */
+ (void)decodeClassName:(NSString *)inArchiveName asClassName:(NSString *)trueName
{
    if (!class_renames)
        class_renames = [[NSMutableDictionary alloc] init];
    [class_renames setObject:trueName forKey:inArchiveName];
}

/* Return the class name that objects of the archive class inArchiveName
 * become. */
+ (NSString *)classNameDecodedForArchiveClassName:(NSString *)inArchiveName
{
    NSString *s = [class_renames objectForKey:inArchiveName];
    return s ? s : inArchiveName;
}

@end

@implementation NSObject (NSArchiver)

/* Return the class to write in an archive: classForCoder. */
- (Class)classForArchiver
{
    return [self classForCoder];
}

/* Return the object to write in an archive: replacementObjectForCoder:. */
- replacementObjectForArchiver:(NSArchiver *)archiver
{
    return [self replacementObjectForCoder:archiver];
}

@end

/* Write the archive of object to the typed stream: the length and the
 * bytes. */
void
NXWriteNSObject(NXTypedStream *typedStream, NSObject *object)
{
    NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
    NSData *d = [NSArchiver archivedDataWithRootObject:object];
    int len = (int)[d length];
    NXWriteType(typedStream, "i", &len);
    NXWriteArray(typedStream, "c", len, [d bytes]);
    [pool release];
}

/* Read an object that NXWriteNSObject wrote. Return it autoreleased. */
NSObject *
NXReadNSObject(NXTypedStream *typedStream)
{
    int len = 0;
    char *buf;
    NSData *d;
    NXReadType(typedStream, "i", &len);
    if (len < 0)
        return nil;
    buf = malloc(len ? len : 1);
    NXReadArray(typedStream, "c", len, buf);
    d = [NSData dataWithBytesNoCopy:buf length:len];
    return [NSUnarchiver unarchiveObjectWithData:d];
}
