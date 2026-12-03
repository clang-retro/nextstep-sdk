/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Blocks of bytes. */
#ifndef _FOUNDATION_NSDATA_H_
#define _FOUNDATION_NSDATA_H_

#import <foundation/NSObject.h>
#import <foundation/NSRange.h>

@interface NSData : NSObject <NSCopying, NSMutableCopying>
- (unsigned)length;
- (const void *)bytes;
@end

@interface NSData (NSExtendedData)
- (NSData *)subdataWithRange:(NSRange)range;
- (void)getBytes:(void *)buffer;
- (void)getBytes:(void *)buffer length:(unsigned)length;
- (void)getBytes:(void *)buffer range:(NSRange)range;
- (BOOL)writeToFile:(NSString *)path atomically:(BOOL)useAuxiliaryFile;
- (BOOL)isEqualToData:(NSData *)other;
- (NSString *)description;
@end

@interface NSMutableData : NSData
- (void *)mutableBytes;
- (void)setLength:(unsigned)length;
@end

@interface NSMutableData (NSExtendedMutableData)
- (void)replaceBytesInRange:(NSRange)range withBytes:(const void *)bytes;
- (void)resetBytesInRange:(NSRange)range;
- (void)appendBytes:(const void *)bytes length:(unsigned)length;
- (void)appendData:(NSData *)other;
- (void)increaseLengthBy:(unsigned)extraLength;
@end

@interface NSData (NSDataCreation)
+ allocWithZone:(NSZone *)zone;
+ data;
+ dataWithBytes:(const void *)bytes length:(unsigned)length;
+ dataWithBytesNoCopy:(void *)bytes length:(unsigned)length;
+ dataWithContentsOfFile:(NSString *)path;
+ dataWithContentsOfMappedFile:(NSString *)path;
- initWithBytesNoCopy:(void *)bytes length:(unsigned)length;
- initWithBytes:(const void *)bytes length:(unsigned)length;
- initWithData:(NSData *)data;
- initWithContentsOfFile:(NSString *)path;
- initWithContentsOfMappedFile:(NSString *)path;
@end

@interface NSMutableData (NSMutableDataCreation)
+ allocWithZone:(NSZone *)zone;
+ dataWithCapacity:(unsigned)aNumItems;
+ dataWithLength:(unsigned)length;
- initWithCapacity:(unsigned)capacity;
- initWithLength:(unsigned)length;
@end

#endif /* _FOUNDATION_NSDATA_H_ */
