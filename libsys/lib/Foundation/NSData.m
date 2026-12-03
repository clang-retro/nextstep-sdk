/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Blocks of bytes. NSData and NSMutableData are abstract. [NSData alloc]
 * makes a _NSData and [NSMutableData alloc] makes a _NSMutableData.
 * dataWithContentsOfMappedFile: reads the file: it does not map it.
 */
#import "NSPrivate.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

@interface _NSData : NSData {
    void *b;
    unsigned n;
}
@end

@interface _NSMutableData : NSMutableData {
    unsigned char *b;
    unsigned n, cap;
}
@end

/* Read the file at path into a new buffer. Put its size in *n. Return
 * NULL on an error. */
static void *
read_file(NSString *path, unsigned *n)
{
    int fd = open([path cString], O_RDONLY);
    struct stat st;
    unsigned char *buf;
    unsigned got = 0;
    if (fd < 0)
        return NULL;
    if (fstat(fd, &st) < 0) {
        close(fd);
        return NULL;
    }
    buf = malloc(st.st_size ? (size_t)st.st_size : 1);
    while (got < (unsigned)st.st_size) {
        int r = (int)read(fd, buf + got, (size_t)st.st_size - got);
        if (r <= 0)
            break;
        got += (unsigned)r;
    }
    close(fd);
    *n = got;
    return buf;
}

/* Raise NSRangeException if range is not in n bytes. */
static void
check_range(NSRange r, unsigned n, const char *where)
{
    if (r.location > n || r.length > n - r.location)
        _NSRaise(NSRangeException, "%s: range {%u, %u} beyond length %u", where, r.location,
                 r.length, n);
}

@implementation NSData

/* Allocate a _NSData for NSData. */
+ allocWithZone:(NSZone *)zone
{
    if (self == [NSData class])
        return (id)NSAllocateObject([_NSData class], 0, zone);
    return (id)NSAllocateObject(self, 0, zone);
}

/* Subclasses implement it. */
- (unsigned)length
{
    _NSRaise(NSInvalidArgumentException, "%s must implement length", isa->name);
}

/* Subclasses implement it. */
- (const void *)bytes
{
    _NSRaise(NSInvalidArgumentException, "%s must implement bytes", isa->name);
}

/* Return an immutable copy. */
- copyWithZone:(NSZone *)zone
{
    if ([self isMemberOfClass:[_NSData class]] && NSShouldRetainWithZone(self, zone))
        return [self retain];
    return [[NSData allocWithZone:zone] initWithData:self];
}

/* Return a mutable copy. */
- mutableCopyWithZone:(NSZone *)zone
{
    return [[NSMutableData allocWithZone:zone] initWithData:self];
}

/* Return YES if anObject is data with the same bytes. */
- (BOOL)isEqual:anObject
{
    if (anObject == self)
        return YES;
    return [anObject isKindOfClass:[NSData class]] && [self isEqualToData:anObject];
}

/* Return a hash of the first bytes. */
- (unsigned)hash
{
    const unsigned char *p = [self bytes];
    unsigned n = [self length], h = n, i;
    for (i = 0; i < n && i < 64; i++)
        h = h * 33 + p[i];
    return h;
}

@end

@implementation NSData (NSExtendedData)

/* Return a new data object with the bytes in range. */
- (NSData *)subdataWithRange:(NSRange)range
{
    check_range(range, [self length], "subdataWithRange:");
    return [NSData dataWithBytes:(const char *)[self bytes] + range.location length:range.length];
}

/* Copy all the bytes to buffer. */
- (void)getBytes:(void *)buffer
{
    memcpy(buffer, [self bytes], [self length]);
}

/* Copy at most length bytes to buffer. */
- (void)getBytes:(void *)buffer length:(unsigned)length
{
    unsigned n = [self length];
    memcpy(buffer, [self bytes], length < n ? length : n);
}

/* Copy the bytes in range to buffer. */
- (void)getBytes:(void *)buffer range:(NSRange)range
{
    check_range(range, [self length], "getBytes:range:");
    memcpy(buffer, (const char *)[self bytes] + range.location, range.length);
}

/* Write the bytes to the file at path. If useAuxiliaryFile, write a
 * temporary file and rename it. Return YES on success. */
- (BOOL)writeToFile:(NSString *)path atomically:(BOOL)useAuxiliaryFile
{
    const char *p = [path cString];
    char tmp[1100];
    const char *target = p;
    int fd;
    unsigned n = [self length], done = 0;
    const char *b = [self bytes];
    if (useAuxiliaryFile) {
        snprintf(tmp, sizeof tmp, "%s~", p);
        target = tmp;
    }
    fd = open(target, O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (fd < 0)
        return NO;
    while (done < n) {
        int w = (int)write(fd, b + done, n - done);
        if (w <= 0) {
            close(fd);
            return NO;
        }
        done += (unsigned)w;
    }
    if (close(fd) < 0)
        return NO;
    if (useAuxiliaryFile && rename(tmp, p) < 0)
        return NO;
    return YES;
}

/* Return YES if other has the same bytes. */
- (BOOL)isEqualToData:(NSData *)other
{
    unsigned n = [self length];
    return other && [other length] == n && memcmp([self bytes], [other bytes], n) == 0;
}

/* Return the bytes in hexadecimal: <0123 4567>. */
- (NSString *)description
{
    const unsigned char *p = [self bytes];
    unsigned n = [self length], i, k = 0;
    char *s = malloc(n * 2 + n / 4 + 3);
    s[k++] = '<';
    for (i = 0; i < n; i++) {
        if (i && i % 4 == 0)
            s[k++] = ' ';
        k += (unsigned)sprintf(s + k, "%02x", p[i]);
    }
    s[k++] = '>';
    return [[[NSString alloc] initWithCStringNoCopy:s length:k freeWhenDone:YES] autorelease];
}

@end

@implementation NSData (NSDataCreation)

/* Return a new empty data object. */
+ data
{
    return [[[self alloc] initWithBytes:NULL length:0] autorelease];
}

/* Return a new data object with a copy of the bytes. */
+ dataWithBytes:(const void *)bytes length:(unsigned)length
{
    return [[[self alloc] initWithBytes:bytes length:length] autorelease];
}

/* Return a new data object that owns the bytes (from malloc). */
+ dataWithBytesNoCopy:(void *)bytes length:(unsigned)length
{
    return [[[self alloc] initWithBytesNoCopy:bytes length:length] autorelease];
}

/* Return a new data object with the contents of the file, or nil. */
+ dataWithContentsOfFile:(NSString *)path
{
    return [[[self alloc] initWithContentsOfFile:path] autorelease];
}

/* Return a new data object with the contents of the file, or nil. */
+ dataWithContentsOfMappedFile:(NSString *)path
{
    return [[[self alloc] initWithContentsOfMappedFile:path] autorelease];
}

/* Subclasses implement it. */
- initWithBytesNoCopy:(void *)bytes length:(unsigned)length
{
    (void)bytes;
    (void)length;
    _NSRaise(NSInvalidArgumentException,
             "%s must implement initWithBytesNoCopy:length:", isa->name);
}

/* Initialize with a copy of the bytes. */
- initWithBytes:(const void *)bytes length:(unsigned)length
{
    void *c = malloc(length ? length : 1);
    if (length)
        memcpy(c, bytes, length);
    return [self initWithBytesNoCopy:c length:length];
}

/* Initialize with a copy of the bytes of data. */
- initWithData:(NSData *)data
{
    return [self initWithBytes:[data bytes] length:[data length]];
}

/* Initialize with the contents of the file. Return nil on an error. */
- initWithContentsOfFile:(NSString *)path
{
    unsigned n;
    void *b = read_file(path, &n);
    if (!b) {
        [self release];
        return nil;
    }
    return [self initWithBytesNoCopy:b length:n];
}

/* Initialize with the contents of the file (it is read, not mapped). */
- initWithContentsOfMappedFile:(NSString *)path
{
    return [self initWithContentsOfFile:path];
}

@end

@implementation _NSData

/* Initialize with the bytes (from malloc); the object owns them. */
- initWithBytesNoCopy:(void *)bytes length:(unsigned)length
{
    b = bytes;
    n = length;
    return self;
}

/* Free the bytes. */
- (void)dealloc
{
    free(b);
    [super dealloc];
}

/* Return the number of bytes. */
- (unsigned)length
{
    return n;
}

/* Return the bytes. */
- (const void *)bytes
{
    return b;
}

@end

@implementation NSMutableData

/* Allocate a _NSMutableData for NSMutableData. */
+ allocWithZone:(NSZone *)zone
{
    if (self == [NSMutableData class])
        return (id)NSAllocateObject([_NSMutableData class], 0, zone);
    return (id)NSAllocateObject(self, 0, zone);
}

/* Subclasses implement it. */
- (void *)mutableBytes
{
    _NSRaise(NSInvalidArgumentException, "%s must implement mutableBytes", isa->name);
}

/* Subclasses implement it. */
- (void)setLength:(unsigned)length
{
    (void)length;
    _NSRaise(NSInvalidArgumentException, "%s must implement setLength:", isa->name);
}

@end

@implementation NSMutableData (NSExtendedMutableData)

/* Replace the bytes in range with range.length bytes from bytes. */
- (void)replaceBytesInRange:(NSRange)range withBytes:(const void *)bytes
{
    unsigned n = [self length];
    if (range.location > n)
        _NSRaise(NSRangeException, "replaceBytesInRange:withBytes: location %u beyond length %u",
                 range.location, n);
    if (NSMaxRange(range) > n)
        [self setLength:NSMaxRange(range)];
    memmove((char *)[self mutableBytes] + range.location, bytes, range.length);
}

/* Set the bytes in range to 0. */
- (void)resetBytesInRange:(NSRange)range
{
    unsigned n = [self length];
    if (range.location > n)
        _NSRaise(NSRangeException, "resetBytesInRange: location %u beyond length %u",
                 range.location, n);
    if (NSMaxRange(range) > n)
        [self setLength:NSMaxRange(range)];
    memset((char *)[self mutableBytes] + range.location, 0, range.length);
}

/* Add length bytes at the end. */
- (void)appendBytes:(const void *)bytes length:(unsigned)length
{
    unsigned n = [self length];
    [self setLength:n + length];
    memmove((char *)[self mutableBytes] + n, bytes, length);
}

/* Add the bytes of other at the end. */
- (void)appendData:(NSData *)other
{
    [self appendBytes:[other bytes] length:[other length]];
}

/* Add extraLength bytes of 0 at the end. */
- (void)increaseLengthBy:(unsigned)extraLength
{
    [self setLength:[self length] + extraLength];
}

@end

@implementation NSMutableData (NSMutableDataCreation)

/* Return a new empty mutable data object. */
+ dataWithCapacity:(unsigned)aNumItems
{
    return [[[self alloc] initWithCapacity:aNumItems] autorelease];
}

/* Return a new mutable data object with length bytes of 0. */
+ dataWithLength:(unsigned)length
{
    return [[[self alloc] initWithLength:length] autorelease];
}

/* Initialize an empty object. */
- initWithCapacity:(unsigned)capacity
{
    return [self initWithBytesNoCopy:malloc(capacity ? capacity : 1) length:0];
}

/* Initialize with length bytes of 0. */
- initWithLength:(unsigned)length
{
    return [self initWithBytesNoCopy:calloc(length ? length : 1, 1) length:length];
}

@end

@implementation _NSMutableData

/* Initialize with the bytes (from malloc); the object owns them. */
- initWithBytesNoCopy:(void *)bytes length:(unsigned)length
{
    b = bytes ? bytes : malloc(1);
    n = cap = length;
    return self;
}

/* Initialize with space for capacity bytes. */
- initWithCapacity:(unsigned)capacity
{
    cap = capacity ? capacity : 16;
    b = malloc(cap);
    n = 0;
    return self;
}

/* Free the bytes. */
- (void)dealloc
{
    free(b);
    [super dealloc];
}

/* Return the number of bytes. */
- (unsigned)length
{
    return n;
}

/* Return the bytes. */
- (const void *)bytes
{
    return b;
}

/* Return the bytes, which can be changed. */
- (void *)mutableBytes
{
    return b;
}

/* Change the number of bytes. New bytes are 0. */
- (void)setLength:(unsigned)length
{
    if (length > cap) {
        cap = length * 2 + 16;
        b = realloc(b, cap);
    }
    if (length > n)
        memset(b + n, 0, length - n);
    n = length;
}

@end
