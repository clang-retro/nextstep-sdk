/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * NSArchiver writes a graph of objects to an NSMutableData.
 * NSUnarchiver reads the graph again. NXWriteNSObject and
 * NXReadNSObject put an archive in a typed stream.
 */
#ifndef _FOUNDATION_NSARCHIVER_H_
#define _FOUNDATION_NSARCHIVER_H_

#import <foundation/NSCoder.h>
#import <foundation/NSData.h>
#import <foundation/NSDictionary.h>
#import <objc/hashtable.h>

@interface NSArchiver : NSCoder {
  @private
    NSMutableData *mdata;
    void *pointerTable;
    void *stringTable;
    BOOL noteConditionals;
    NXHashTable *ids;
}
- initForWritingWithMutableData:(NSMutableData *)mdata;
- (NSMutableData *)archiverData;
- (void)encodeRootObject:rootObject;
- (void)encodeConditionalObject:object;
- (void)encodeArrayOfObjCType:(const char *)type count:(unsigned)count at:(const void *)array;
+ (NSData *)archivedDataWithRootObject:rootObject;
+ (BOOL)archiveRootObject:rootObject toFile:(NSString *)path;
+ (NSString *)classNameEncodedForTrueClassName:(NSString *)trueName;
@end

@interface NSUnarchiver : NSCoder {
  @private
    id data;
    unsigned cursor;
    NSZone *objectZone;
    unsigned systemVersion;
    signed char streamerVersion;
    void *pointerTable;
    void *stringTable;
    void *classVersions;
    int lastLabel;
}
- initForReadingWithData:(NSData *)data;
- (void)setObjectZone:(NSZone *)zone;
- (NSZone *)objectZone;
- (BOOL)isAtEnd;
- (unsigned)systemVersion;
- (void)decodeArrayOfObjCType:(const char *)itemType count:(unsigned)count at:(void *)array;
+ unarchiveObjectWithData:(NSData *)data;
+ unarchiveObjectWithFile:(NSString *)path;
+ (void)decodeClassName:(NSString *)inArchiveName asClassName:(NSString *)trueName;
+ (NSString *)classNameDecodedForArchiveClassName:(NSString *)inArchiveName;
@end

@interface NSObject (NSArchiver)
- (Class)classForArchiver;
- replacementObjectForArchiver:(NSArchiver *)archiver;
@end

#import <objc/Object.h>
#import <objc/typedstream.h>

#ifdef __cplusplus
extern "C" {
#endif
void NXWriteNSObject(NXTypedStream *typedStream, NSObject *object);
NSObject *NXReadNSObject(NXTypedStream *typedStream);
#ifdef __cplusplus
}
#endif

@interface NSCoder (NSTypedstreamCompatibility)
- (void)encodeNXObject:(Object *)object;
- (Object *)decodeNXObject;
@end

#endif /* _FOUNDATION_NSARCHIVER_H_ */
