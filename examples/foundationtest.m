/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * foundationtest: test the Foundation library (libFoundation.a). Build
 * it with -fno-constant-cfstrings -fconstant-string-class=NXConstantString
 * and -lFoundation.
 */
#import <foundation/NSArray.h>
#import <foundation/NSAutoreleasePool.h>
#import <foundation/NSCharacterSet.h>
#import <foundation/NSData.h>
#import <foundation/NSDictionary.h>
#import <foundation/NSException.h>
#import <foundation/NSObjCRuntime.h>
#import <foundation/NSPathUtilities.h>
#import <foundation/NSScanner.h>
#import <foundation/NSString.h>
#import <foundation/NSUtilities.h>
#import <foundation/NSValue.h>
#include <stdio.h>
#include <string.h>

static int checks, failures;

/* Return the range {location, length}. NEXTSTEP 3.3 has no NSMakeRange. */
static NSRange
NSMakeRangeT(unsigned location, unsigned length)
{
    NSRange r;
    r.location = location;
    r.length = length;
    return r;
}

/* Count a check and print the line of a check that fails. */
#define CHECK(e)                                                                                   \
    do {                                                                                           \
        checks++;                                                                                  \
        if (!(e)) {                                                                                \
            failures++;                                                                            \
            printf("FAIL line %d: %s\n", __LINE__, #e);                                            \
        }                                                                                          \
    } while (0)

/* Return YES if s has the C string c. */
static BOOL
is(NSString *s, const char *c)
{
    return s != nil && strcmp([s cString], c) == 0;
}

/* A class that counts its deallocations. */
@interface Counted : NSObject
@end

static int deallocs;

@implementation Counted
/* Count the deallocation. */
- (void)dealloc
{
    deallocs++;
    [super dealloc];
}
@end

/* Test retain counts and autorelease pools. */
static void
check_objects(void)
{
    NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
    Counted *c = [[Counted alloc] init];
    CHECK([c retainCount] == 1);
    [c retain];
    CHECK([c retainCount] == 2);
    [c release];
    [c autorelease];
    CHECK(deallocs == 0);
    [pool release];
    CHECK(deallocs == 1);
    CHECK(NSClassFromString(@"Counted") == [Counted class]);
    CHECK(is(NSStringFromClass([Counted class]), "Counted"));
    CHECK(NSSelectorFromString(@"retain") == @selector(retain));
    CHECK(is(NSStringFromSelector(@selector(release)), "release"));
    CHECK([@"abc" retainCount] == (unsigned)-1);
}

/* Test strings and formats. */
static void
check_strings(void)
{
    NSString *s = @"Hello, World";
    NSMutableString *m;
    NSArray *parts;
    CHECK([s length] == 12);
    CHECK([s characterAtIndex:7] == 'W');
    CHECK(is([s substringFromIndex:7], "World"));
    CHECK(is([s substringToIndex:5], "Hello"));
    CHECK([s rangeOfString:@"World"].location == 7);
    CHECK([s rangeOfString:@"world" options:NSCaseInsensitiveSearch].length == 5);
    CHECK([s rangeOfString:@"xyz"].length == 0);
    CHECK([s hasPrefix:@"Hell"] && [s hasSuffix:@"rld"]);
    CHECK([s isEqualToString:[NSString stringWithCString:"Hello, World"]]);
    CHECK([s hash] == [[NSString stringWithCString:"Hello, World"] hash]);
    CHECK([@"abc" compare:@"abd"] == NSOrderedAscending);
    CHECK([@"ABC" compare:@"abc" options:NSCaseInsensitiveSearch] == NSOrderedSame);
    CHECK(is([s uppercaseString], "HELLO, WORLD"));
    CHECK(is([s lowercaseString], "hello, world"));
    CHECK(is([@"hello world" capitalizedString], "Hello World"));
    CHECK(is([NSString stringWithFormat:@"%d-%s-%@-%5.2f-%x", 42, "c", @"obj", 3.14159, 255],
             "42-c-obj- 3.14-ff"));
    CHECK(is([NSString stringWithFormat:@"%-4d|%04d|%lld", 7, 7, 1234567890123LL],
             "7   |0007|1234567890123"));
    CHECK([@"42" intValue] == 42);
    CHECK([@" 2.5" floatValue] == 2.5f);
    parts = [@"a,b,,c" componentsSeparatedByString:@","];
    CHECK([parts count] == 4);
    CHECK(is([parts objectAtIndex:3], "c"));
    CHECK(is([parts componentsJoinedByString:@"+"], "a+b++c"));
    m = [NSMutableString stringWithCString:"abc"];
    [m appendString:@"def"];
    [m appendFormat:@"%d", 1];
    [m insertString:@"X" atIndex:0];
    [m deleteCharactersInRange:NSMakeRangeT(1, 2)];
    CHECK(is(m, "Xcdef1"));
    [m replaceCharactersInRange:NSMakeRangeT(0, 1) withString:@"YY"];
    CHECK(is(m, "YYcdef1"));
    CHECK(is([s stringByAppendingString:@"!"], "Hello, World!"));
    CHECK(is([@"abcdef" commonPrefixWithString:@"abcxyz" options:0], "abc"));
    CHECK([[s dataUsingEncoding:NSUTFStringEncoding] length] == 12);
}

/* Test arrays. */
static void
check_arrays(void)
{
    NSMutableArray *a = [NSMutableArray array];
    NSArray *b;
    NSEnumerator *e;
    id o;
    int n = 0;
    [a addObject:@"c"];
    [a addObject:@"a"];
    [a addObject:@"b"];
    CHECK([a count] == 3);
    CHECK([a indexOfObject:@"b"] == 2);
    CHECK([a containsObject:@"a"]);
    b = [a sortedArrayUsingSelector:@selector(compare:)];
    CHECK(is([b componentsJoinedByString:@""], "abc"));
    [a insertObject:@"z" atIndex:0];
    [a removeObjectAtIndex:1];
    CHECK(is([a componentsJoinedByString:@""], "zab"));
    CHECK(is([a lastObject], "b"));
    e = [a reverseObjectEnumerator];
    while ((o = [e nextObject]) != nil)
        n++;
    CHECK(n == 3);
    CHECK(([[NSArray arrayWithObjects:@"z", @"a", @"b", nil] isEqualToArray:a]));
    CHECK([[a subarrayWithRange:NSMakeRangeT(1, 2)] count] == 2);
    [a removeAllObjects];
    CHECK([a count] == 0);
}

/* Test dictionaries. */
static void
check_dictionaries(void)
{
    NSMutableDictionary *d = [NSMutableDictionary dictionary];
    NSDictionary *f;
    [d setObject:@"one" forKey:@"1"];
    [d setObject:@"two" forKey:@"2"];
    [d setObject:@"zwei" forKey:@"2"];
    CHECK([d count] == 2);
    CHECK(is([d objectForKey:@"2"], "zwei"));
    CHECK([d objectForKey:@"3"] == nil);
    [d removeObjectForKey:@"1"];
    CHECK([d count] == 1);
    CHECK([[d allKeys] count] == 1);
    f = [NSDictionary dictionaryWithObjects:[NSArray arrayWithObjects:@"x", @"y", nil]
                                    forKeys:[NSArray arrayWithObjects:@"a", @"b", nil]];
    CHECK(is([f objectForKey:@"b"], "y"));
    CHECK([f isEqualToDictionary:[[f mutableCopy] autorelease]]);
}

/* Test data, numbers and values. */
static void
check_values(void)
{
    NSMutableData *d = [NSMutableData dataWithCapacity:4];
    NSNumber *n = [NSNumber numberWithInt:7];
    NSRange r = {3, 4};
    NSValue *v = [NSValue value:&r withObjCType:@encode(NSRange)];
    NSRange r2;
    [d appendBytes:"abc" length:3];
    [d setLength:5];
    CHECK([d length] == 5);
    CHECK(((const char *)[d bytes])[1] == 'b' && ((const char *)[d bytes])[4] == 0);
    CHECK([[NSData dataWithBytes:"abc"
                          length:3] isEqualToData:[d subdataWithRange:NSMakeRangeT(0, 3)]]);
    CHECK(is([[NSData dataWithBytes:"\x01\xab" length:2] description], "<01ab>"));
    CHECK([n intValue] == 7 && [n doubleValue] == 7.0);
    CHECK(is([n stringValue], "7"));
    CHECK([n isEqual:[NSNumber numberWithInt:7]]);
    CHECK([[NSNumber numberWithDouble:2.5] compare:n] == NSOrderedAscending);
    CHECK(strcmp([v objCType], @encode(NSRange)) == 0);
    [v getValue:&r2];
    CHECK(r2.location == 3 && r2.length == 4);
    CHECK(
        is(NSStringFromRange(NSUnionRange(r, NSMakeRangeT(10, 2))), "{location = 3; length = 9}"));
    CHECK(NSIntersectionRange(r, NSMakeRangeT(5, 10)).length == 2);
}

/* Test character sets and the scanner. */
static void
check_scanner(void)
{
    NSCharacterSet *digits = [NSCharacterSet decimalDigitCharacterSet];
    NSScanner *sc = [NSScanner scannerWithString:@"  width = 42 , 3.5e1 name:Bob"];
    NSString *word = nil;
    int i = 0;
    double dv = 0;
    CHECK([digits characterIsMember:'5'] && ![digits characterIsMember:'x']);
    CHECK([[digits invertedSet] characterIsMember:'x']);
    CHECK([[NSCharacterSet characterSetWithCharactersInString:@"xyz"] characterIsMember:'y']);
    CHECK([sc scanCharactersFromSet:[NSCharacterSet letterCharacterSet] intoString:&word]);
    CHECK(is(word, "width"));
    CHECK([sc scanString:@"=" intoString:NULL]);
    CHECK([sc scanInt:&i] && i == 42);
    CHECK(![sc scanInt:&i]);
    CHECK([sc scanString:@"," intoString:NULL]);
    CHECK([sc scanDouble:&dv] && dv == 35.0);
    CHECK([sc scanUpToString:@":" intoString:&word] && is(word, "name"));
    CHECK([sc scanString:@":" intoString:NULL]);
    CHECK(![sc isAtEnd]);
    CHECK([sc scanUpToCharactersFromSet:digits intoString:&word] && is(word, "Bob"));
    CHECK([sc isAtEnd]);
}

/* Test exceptions. */
static void
check_exceptions(void)
{
    volatile int caught = 0;
    NS_DURING
    [NSException raise:NSRangeException format:@"index %d", 5];
    NS_HANDLER
    caught = [[exception exceptionName] isEqualToString:NSRangeException] &&
             is([exception exceptionReason], "index 5");
    NS_ENDHANDLER
    CHECK(caught);
    caught = 0;
    NS_DURING
    [[NSArray array] objectAtIndex:3];
    NS_HANDLER
    caught = [[exception exceptionName] isEqualToString:NSRangeException];
    NS_ENDHANDLER
    CHECK(caught);
    caught = 0;
    NS_DURING
    NS_DURING
    [NSException raise:@"Inner" format:@"x"];
    NS_HANDLER
    [exception raise];
    NS_ENDHANDLER
    NS_HANDLER
    caught = is([exception exceptionName], "Inner");
    NS_ENDHANDLER
    CHECK(caught);
}

/* Test property lists. */
static void
check_plists(void)
{
    id pl = [@"{ name = \"A b\"; list = (1, two, <00ff>); /* c */ sub = {k = v;}; }" propertyList];
    NSString *text;
    id again;
    NSDictionary *strings;
    volatile int caught = 0;
    CHECK([pl isKindOfClass:[NSDictionary class]]);
    CHECK(is([pl objectForKey:@"name"], "A b"));
    CHECK([[pl objectForKey:@"list"] count] == 3);
    CHECK([[[pl objectForKey:@"list"] objectAtIndex:2] length] == 2);
    CHECK(is([[pl objectForKey:@"sub"] objectForKey:@"k"], "v"));
    text = [pl description];
    again = [text propertyList];
    CHECK([again isEqual:pl]);
    strings = [@"\"Open\" = \"Ouvrir\";\nQuit = Quitter;\nSame;" propertyListFromStringsFileFormat];
    CHECK(is([strings objectForKey:@"Open"], "Ouvrir"));
    CHECK(is([strings objectForKey:@"Same"], "Same"));
    CHECK([[[strings descriptionInStringsFileFormat] propertyListFromStringsFileFormat]
        isEqual:strings]);
    NS_DURING
    [@"(a, b" propertyList];
    NS_HANDLER
    caught = [[exception exceptionName] isEqualToString:NSParseErrorException];
    NS_ENDHANDLER
    CHECK(caught);
}

/* Test the path methods. */
static void
check_paths(void)
{
    CHECK(is([@"/usr/lib/libc.a" lastPathComponent], "libc.a"));
    CHECK(is([@"/usr/lib/libc.a" pathExtension], "a"));
    CHECK(is([@"/usr/lib/libc.a" stringByDeletingPathExtension], "/usr/lib/libc"));
    CHECK(is([@"/usr/lib/" stringByDeletingLastPathComponent], "/usr"));
    CHECK(is([@"/usr" stringByDeletingLastPathComponent], "/"));
    CHECK(is([@"/usr" stringByAppendingPathComponent:@"lib"], "/usr/lib"));
    CHECK(is([@"/" stringByAppendingPathComponent:@"tmp"], "/tmp"));
    CHECK(is([@"file" stringByAppendingPathExtension:@"txt"], "file.txt"));
    CHECK(is([@"/a/./b//c/../d" stringByStandardizingPath], "/a/b/d"));
    CHECK(is([@".profile" pathExtension], ""));
    CHECK([[@"~" stringByExpandingTildeInPath] isEqualToString:NSHomeDirectory()]);
    CHECK([NSUserName() length] > 0);
}

/* Run the tests and print the result. */
int
main(void)
{
    NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
    check_objects();
    check_strings();
    check_arrays();
    check_dictionaries();
    check_values();
    check_scanner();
    check_exceptions();
    check_plists();
    check_paths();
    NSLog(@"foundationtest: NSLog writes %@", @"this line");
    [pool release];
    printf("foundationtest: %d of %d checks passed\n", checks - failures, checks);
    return failures != 0;
}
