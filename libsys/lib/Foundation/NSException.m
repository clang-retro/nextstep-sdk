/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Exceptions and assertions. An NSException raises the NX error code
 * NSExceptionBase with the exception object in data1, so the handlers of
 * NS_DURING and NX_DURING are one chain.
 */
#import "NSPrivate.h"
#include <stdio.h>
#include <stdlib.h>

NSString *NSGenericException = @"NSGenericException";
NSString *NSRangeException = @"NSRangeException";
NSString *NSInvalidArgumentException = @"NSInvalidArgumentException";
NSString *NSParseErrorException = @"NSParseErrorException";
NSString *NSInternalInconsistencyException = @"NSInternalInconsistencyException";
NSString *NSObjCInadequateRuntimeInformation = @"NSObjCInadequateRuntimeInformation";
NSString *NSCodingException = @"NSCodingException";
NSString *NSObjectInaccessibleException = @"NSObjectInaccessibleException";
NSString *NSObjectNotAvailableException = @"NSObjectNotAvailableException";
NSString *NSDestinationInvalidException = @"NSDestinationInvalidException";
NSString *NSOwnershipTransferException = @"NSOwnershipTransferException";
NSString *NSPortTimoutException = @"NSPortTimoutException";
NSString *NSInvalidSendPort = @"NSInvalidSendPort";
NSString *NSInvalidReceivePort = @"NSInvalidReceivePort";
NSString *NSPortSendError = @"NSPortSendError";
NSString *NSPortReceiveError = @"NSPortReceiveError";
NSString *NSPortNameRegistrationError = @"NSPortNameRegistrationError";
NSString *NSArchiverArchiveInconsistency = @"NSArchiverArchiveInconsistency";
NSString *NSArchiverClassError = @"NSArchiverClassError";
NSString *NSArchiverDescriptorError = @"NSArchiverDescriptorError";
NSString *NSArchiverWriteReferenceError = @"NSArchiverWriteReferenceError";
NSString *NSDateMissingTimeZone = @"NSDateMissingTimeZone";

static NSUncaughtExceptionHandler *uncaught_handler;
static NXUncaughtExceptionHandler *nx_previous_handler;
static BOOL nx_handler_set;

/* Add handler at the top of the chain (NS_DURING). */
void
_NSAddHandler(NSHandler *handler)
{
    _NXAddHandler((NXHandler *)handler);
}

/* Remove handler from the chain (NS_HANDLER). */
void
_NSRemoveHandler(NSHandler *handler)
{
    _NXRemoveHandler((NXHandler *)handler);
}

/* Return the function for exceptions that no handler catches. */
NSUncaughtExceptionHandler *
NSGetUncaughtExceptionHandler(void)
{
    return uncaught_handler;
}

/* Set the function for exceptions that no handler catches. */
void
NSSetUncaughtExceptionHandler(NSUncaughtExceptionHandler *handler)
{
    uncaught_handler = handler;
}

/* The NX uncaught handler: give an NSException to the NS uncaught
 * handler, or write its name and reason and stop the program. */
static void
nx_uncaught(int code, const void *data1, const void *data2)
{
    if (code >= NSExceptionBase && code <= NSLastException && data1) {
        NSException *e = (NSException *)data1;
        if (uncaught_handler)
            uncaught_handler(e);
        fprintf(stderr, "Uncaught exception %s, reason: %s\n", [[e exceptionName] cString],
                [[e exceptionReason] cString]);
        exit(1);
    }
    if (nx_previous_handler)
        nx_previous_handler(code, data1, data2);
}

/* Raise name with the reason from a printf format. */
void
_NSRaise(NSString *name, const char *format, ...)
{
    va_list ap;
    char buf[512];
    va_start(ap, format);
    vsnprintf(buf, sizeof buf, format, ap);
    va_end(ap);
    [[NSException exceptionWithName:name reason:[NSString stringWithCString:buf]
                           userInfo:nil] raise];
    abort();
}

@implementation NSException

/* Return a new autoreleased exception. */
+ (NSException *)exceptionWithName:(NSString *)aName
                            reason:(NSString *)aReason
                          userInfo:(NSDictionary *)aUserInfo
{
    return [[[self alloc] initWithName:aName reason:aReason userInfo:aUserInfo] autorelease];
}

/* Initialize the exception. */
- initWithName:(NSString *)aName reason:(NSString *)aReason userInfo:(NSDictionary *)aUserInfo
{
    name = [aName copy];
    reason = [aReason copy];
    userInfo = [aUserInfo retain];
    return self;
}

/* Release the name, the reason and the user information. */
- (void)dealloc
{
    [name release];
    [reason release];
    [userInfo release];
    [super dealloc];
}

/* Return the name. */
- (NSString *)exceptionName
{
    return name;
}

/* Return the reason. */
- (NSString *)exceptionReason
{
    return reason;
}

/* Return the user information. */
- (NSDictionary *)exceptionUserInfo
{
    return userInfo;
}

/* Return the reason. */
- (NSString *)description
{
    return reason ? reason : name;
}

/* Return the exception: it is not changed. */
- copyWithZone:(NSZone *)zone
{
    (void)zone;
    return [self retain];
}

/* Raise the exception: jump to the most recent handler. */
- (void)raise
{
    if (!nx_handler_set) {
        nx_previous_handler = NXGetUncaughtExceptionHandler();
        NXSetUncaughtExceptionHandler(nx_uncaught);
        nx_handler_set = YES;
    }
    /* The handler can use the exception after the pools are released. */
    [self retain];
    _NXRaiseError(NSExceptionBase, self, NULL);
}

/* Make an exception with a reason from format, and raise it. */
+ (void)raise:(NSString *)aName format:(NSString *)format, ...
{
    va_list ap;
    va_start(ap, format);
    [self raise:aName format:format arguments:ap];
    abort();
}

/* Make an exception with a reason from format and argList, and raise
 * it. */
+ (void)raise:(NSString *)aName format:(NSString *)format arguments:(va_list)argList
{
    NSString *r = [[[NSString alloc] initWithFormat:format arguments:argList] autorelease];
    [[self exceptionWithName:aName reason:r userInfo:nil] raise];
    abort();
}

@end

@implementation NSAssertionHandler

/* Return the assertion handler (one for the program). */
+ (NSAssertionHandler *)currentHandler
{
    static NSAssertionHandler *handler;
    if (!handler)
        handler = [[NSAssertionHandler alloc] init];
    return handler;
}

/* Write the failure and raise NSInternalInconsistencyException. */
- (void)handleFailureInMethod:(SEL)selector
                       object:object
                         file:(NSString *)fileName
                   lineNumber:(int)line
                  description:(NSString *)format, ...
{
    va_list ap;
    NSString *msg;
    va_start(ap, format);
    msg = [[[NSString alloc] initWithFormat:format arguments:ap] autorelease];
    va_end(ap);
    NSLog(@"*** Assertion failure in %c[%s %s], %@:%d",
          object && ISMETA(((struct objc_object *)object)->isa) ? '+' : '-',
          object ? ((Class)[object class])->name : "nil", sel_getName(selector), fileName, line);
    [NSException raise:NSInternalInconsistencyException format:@"%@", msg];
}

/* Write the failure and raise NSInternalInconsistencyException. */
- (void)handleFailureInFunction:(NSString *)functionName
                           file:(NSString *)fileName
                     lineNumber:(int)line
                    description:(NSString *)format, ...
{
    va_list ap;
    NSString *msg;
    va_start(ap, format);
    msg = [[[NSString alloc] initWithFormat:format arguments:ap] autorelease];
    va_end(ap);
    NSLog(@"*** Assertion failure in %@, %@:%d", functionName, fileName, line);
    [NSException raise:NSInternalInconsistencyException format:@"%@", msg];
}

@end
