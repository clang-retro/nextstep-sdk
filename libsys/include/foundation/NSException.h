/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Exceptions and assertions. The handlers are the NXHandler chain of
 * objc/error.h: NS_DURING and NX_DURING can be mixed. An NSException
 * raises the code NSExceptionBase with the exception in data1.
 */
#ifndef _FOUNDATION_NSEXCEPTION_H_
#define _FOUNDATION_NSEXCEPTION_H_

#import <foundation/NSDictionary.h>
#import <foundation/NSString.h>
#include <setjmp.h>

extern NSString *NSGenericException;
extern NSString *NSRangeException;
extern NSString *NSInvalidArgumentException;
extern NSString *NSParseErrorException;
extern NSString *NSInternalInconsistencyException;
extern NSString *NSObjCInadequateRuntimeInformation;
extern NSString *NSCodingException;
extern NSString *NSObjectInaccessibleException;
extern NSString *NSObjectNotAvailableException;
extern NSString *NSDestinationInvalidException;
extern NSString *NSOwnershipTransferException;
extern NSString *NSPortTimoutException;
extern NSString *NSInvalidSendPort;
extern NSString *NSInvalidReceivePort;
extern NSString *NSPortSendError;
extern NSString *NSPortReceiveError;
extern NSString *NSPortNameRegistrationError;
extern NSString *NSArchiverArchiveInconsistency;
extern NSString *NSArchiverClassError;
extern NSString *NSArchiverDescriptorError;
extern NSString *NSArchiverWriteReferenceError;
extern NSString *NSDateMissingTimeZone;

@interface NSException : NSObject <NSCopying> {
    NSString *name;
    NSString *reason;
    NSDictionary *userInfo;
}
+ (NSException *)exceptionWithName:(NSString *)name
                            reason:(NSString *)reason
                          userInfo:(NSDictionary *)userInfo;
- (NSString *)exceptionName;
- (NSString *)exceptionReason;
- (NSDictionary *)exceptionUserInfo;
- (void)raise __attribute__((noreturn));
- initWithName:(NSString *)name reason:(NSString *)reason userInfo:(NSDictionary *)userInfo;
@end

@interface NSException (NSExceptionRaisingConveniences)
+ (void)raise:(NSString *)name format:(NSString *)format, ... __attribute__((noreturn));
+ (void)raise:(NSString *)name
       format:(NSString *)format
    arguments:(va_list)argList __attribute__((noreturn));
@end

#define NSExceptionBase 100000
#define NSLastException 100999

typedef struct _NSHandler {
    jmp_buf jumpState;
    struct _NSHandler *next;
    int code;
    const void *data1;
    const void *data2;
} NSHandler;

#ifdef __cplusplus
extern "C" {
#endif
void _NSAddHandler(NSHandler *handler);
void _NSRemoveHandler(NSHandler *handler);
#ifdef __cplusplus
}
#endif

#define NS_DURING                                                                                  \
    {                                                                                              \
        NSHandler _localHandler;                                                                   \
        _NSAddHandler(&_localHandler);                                                             \
        if (!setjmp(_localHandler.jumpState)) {
#define NS_HANDLER                                                                                 \
    _NSRemoveHandler(&_localHandler);                                                              \
    }                                                                                              \
    else                                                                                           \
    {                                                                                              \
        NSException *exception =                                                                   \
            (_localHandler.code >= NSExceptionBase && _localHandler.code <= NSLastException)       \
                ? (NSException *)_localHandler.data1                                               \
                : nil;
#define NS_ENDHANDLER                                                                              \
    (void)exception;                                                                               \
    }                                                                                              \
    }
#define NS_VALRETURN(val)                                                                          \
    do {                                                                                           \
        __typeof__(val) _ns_temp = (val);                                                          \
        _NSRemoveHandler(&_localHandler);                                                          \
        return _ns_temp;                                                                           \
    } while (0)
#define NS_VOIDRETURN                                                                              \
    do {                                                                                           \
        _NSRemoveHandler(&_localHandler);                                                          \
        return;                                                                                    \
    } while (0)

typedef void NSUncaughtExceptionHandler(NSException *exception);

#ifdef __cplusplus
extern "C" {
#endif
NSUncaughtExceptionHandler *NSGetUncaughtExceptionHandler(void);
void NSSetUncaughtExceptionHandler(NSUncaughtExceptionHandler *handler);
#ifdef __cplusplus
}
#endif

@class NSAssertionHandler;

#ifndef NS_BLOCK_ASSERTIONS
#define _NSAssertBody(condition, desc, ...)                                                        \
    do {                                                                                           \
        if (!(condition))                                                                          \
            [[NSAssertionHandler currentHandler]                                                   \
                handleFailureInMethod:_cmd                                                         \
                               object:self                                                         \
                                 file:[NSString stringWithCString:__FILE__]                        \
                           lineNumber:__LINE__                                                     \
                          description:(desc), __VA_ARGS__];                                        \
    } while (0)
#define _NSCAssertBody(condition, desc, ...)                                                       \
    do {                                                                                           \
        if (!(condition))                                                                          \
            [[NSAssertionHandler currentHandler]                                                   \
                handleFailureInFunction:[NSString stringWithCString:__func__]                      \
                                   file:[NSString stringWithCString:__FILE__]                      \
                             lineNumber:__LINE__                                                   \
                            description:(desc), __VA_ARGS__];                                      \
    } while (0)
#else
#define _NSAssertBody(condition, desc, ...)                                                        \
    do {                                                                                           \
    } while (0)
#define _NSCAssertBody(condition, desc, ...)                                                       \
    do {                                                                                           \
    } while (0)
#endif

#define NSAssert5(c, d, a1, a2, a3, a4, a5) _NSAssertBody((c), (d), (a1), (a2), (a3), (a4), (a5))
#define NSAssert4(c, d, a1, a2, a3, a4) _NSAssertBody((c), (d), (a1), (a2), (a3), (a4))
#define NSAssert3(c, d, a1, a2, a3) _NSAssertBody((c), (d), (a1), (a2), (a3))
#define NSAssert2(c, d, a1, a2) _NSAssertBody((c), (d), (a1), (a2))
#define NSAssert1(c, d, a1) _NSAssertBody((c), (d), (a1))
#define NSAssert(c, d) _NSAssertBody((c), (d), 0)
#define NSParameterAssert(c) _NSAssertBody((c), @"Invalid parameter not satisfying: %s", #c)
#define NSCAssert5(c, d, a1, a2, a3, a4, a5) _NSCAssertBody((c), (d), (a1), (a2), (a3), (a4), (a5))
#define NSCAssert4(c, d, a1, a2, a3, a4) _NSCAssertBody((c), (d), (a1), (a2), (a3), (a4))
#define NSCAssert3(c, d, a1, a2, a3) _NSCAssertBody((c), (d), (a1), (a2), (a3))
#define NSCAssert2(c, d, a1, a2) _NSCAssertBody((c), (d), (a1), (a2))
#define NSCAssert1(c, d, a1) _NSCAssertBody((c), (d), (a1))
#define NSCAssert(c, d) _NSCAssertBody((c), (d), 0)
#define NSCParameterAssert(c) _NSCAssertBody((c), @"Invalid parameter not satisfying: %s", #c)

@interface NSAssertionHandler : NSObject
+ (NSAssertionHandler *)currentHandler;
- (void)handleFailureInMethod:(SEL)selector
                       object:object
                         file:(NSString *)fileName
                   lineNumber:(int)line
                  description:(NSString *)format, ...;
- (void)handleFailureInFunction:(NSString *)functionName
                           file:(NSString *)fileName
                     lineNumber:(int)line
                    description:(NSString *)format, ...;
@end

#endif /* _FOUNDATION_NSEXCEPTION_H_ */
