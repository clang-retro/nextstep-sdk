/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * foundationtest: test the Foundation library (libFoundation.a). Build
 * it with -fno-constant-cfstrings -fconstant-string-class=NXConstantString
 * and -lFoundation.
 */
#import <foundation/NSArchiver.h>
#import <foundation/NSArray.h>
#import <foundation/NSAutoreleasePool.h>
#import <foundation/NSBundle.h>
#import <foundation/NSCharacterSet.h>
#import <foundation/NSData.h>
#import <foundation/NSDate.h>
#import <foundation/NSDictionary.h>
#import <foundation/NSException.h>
#import <foundation/NSNotification.h>
#import <foundation/NSObjCRuntime.h>
#import <foundation/NSPathUtilities.h>
#import <foundation/NSScanner.h>
#import <foundation/NSString.h>
#import <foundation/NSUtilities.h>
#import <foundation/NSValue.h>
#include <stdio.h>
#include <streams/streams.h>
#include <string.h>
#include <unistd.h>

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

/* Put the big-endian 32-bit value v at b. */
static void
put_be32(unsigned char *b, long v)
{
    b[0] = (unsigned char)(v >> 24);
    b[1] = (unsigned char)(v >> 16);
    b[2] = (unsigned char)(v >> 8);
    b[3] = (unsigned char)v;
}

/* Write a tzfile(5) file for US Eastern time in 2026 (EDT from 8 March
 * to 1 November) and return its full path. */
static NSString *
write_zone_file(void)
{
    unsigned char b[44 + 2 * 4 + 2 + 2 * 6 + 8];
    char dir[512];
    FILE *f;
    memset(b, 0, sizeof(b));
    memcpy(b, "TZif", 4);
    put_be32(b + 32, 2); /* transitions */
    put_be32(b + 36, 2); /* types */
    put_be32(b + 40, 8); /* abbreviation characters */
    put_be32(b + 44, 1772953200L);
    put_be32(b + 48, 1793512800L);
    b[52] = 1;
    b[53] = 0;
    put_be32(b + 54, -18000L); /* EST */
    b[58] = 0;
    b[59] = 0;
    put_be32(b + 60, -14400L); /* EDT */
    b[64] = 1;
    b[65] = 4;
    memcpy(b + 66, "EST\0EDT\0", 8);
    f = fopen("foundationtest.tz", "wb");
    if (!f)
        return nil;
    fwrite(b, 1, sizeof(b), f);
    fclose(f);
    if (!getcwd(dir, sizeof(dir)))
        return nil;
    return [NSString stringWithFormat:@"%s/foundationtest.tz", dir];
}

/* Test dates, calendar dates and time zones. */
static void
check_dates(void)
{
    NSTimeZone *gmt = [NSTimeZone timeZoneWithName:@"GMT"];
    NSTimeZone *plus9 = [NSTimeZone timeZoneForSecondsFromGMT:9 * 3600];
    NSDate *ref = [NSDate dateWithTimeIntervalSinceReferenceDate:0];
    NSDate *later = [ref addTimeInterval:90];
    NSCalendarDate *c, *d;
    NSString *path;
    NSTimeZone *ny;

    CHECK([later timeIntervalSinceDate:ref] == 90);
    CHECK([ref compare:later] == NSOrderedAscending);
    CHECK([ref earlierDate:later] == ref && [ref laterDate:later] == later);
    CHECK([[NSDate date] timeIntervalSinceReferenceDate] > 8e8);
    CHECK([[NSDate distantFuture] compare:[NSDate date]] == NSOrderedDescending);
    CHECK(is([ref descriptionWithCalendarFormat:nil timeZone:gmt], "2001-01-01 00:00:00 +0000"));
    CHECK(is([ref descriptionWithCalendarFormat:@"%a %d %b %Y %H:%M %z" timeZone:plus9],
             "Mon 01 Jan 2001 09:00 +0900"));
    c = [NSCalendarDate dateWithYear:2000 month:2 day:29 hour:13 minute:5 second:7 timeZone:gmt];
    CHECK([c yearOfCommonEra] == 2000 && [c monthOfYear] == 2 && [c dayOfMonth] == 29);
    CHECK([c hourOfDay] == 13 && [c minuteOfHour] == 5 && [c secondOfMinute] == 7);
    CHECK([c dayOfWeek] == 2 && [c dayOfYear] == 60);
    CHECK([c timeIntervalSinceReferenceDate] == -26477693.0);
    CHECK(is([c description], "2000-02-29 13:05:07 +0000"));
    CHECK(is([c descriptionWithCalendarFormat:@"%B %j %I %p %y %%"], "February 060 01 PM 00 %"));
    d = [c addYear:0 month:12 day:1 hour:0 minute:0 second:0];
    CHECK(is([d description], "2001-03-02 13:05:07 +0000"));
    d = [NSCalendarDate dateWithString:@"Tue, 4 Jul 1995 18:30"
                        calendarFormat:@"%a, %d %b %Y %H:%M"];
    CHECK(d != nil && [d monthOfYear] == 7 && [d dayOfMonth] == 4 && [d hourOfDay] == 18);
    CHECK([NSCalendarDate dateWithString:@"nonsense" calendarFormat:@"%Y-%m-%d"] == nil);
    d = [[[NSCalendarDate alloc] initWithString:@"1999-12-31 23:59:59 -0500"] autorelease];
    CHECK(is([d descriptionWithCalendarFormat:nil timeZone:gmt], "2000-01-01 04:59:59 +0000"));
    CHECK([[[[NSDate alloc] initWithString:@"2001-01-01 00:00:10 +0000"] autorelease]
              timeIntervalSinceReferenceDate] == 10);
    CHECK([[[NSTimeZone timeZoneWithAbbreviation:@"JST"] timeZoneDetailForDate:ref]
              timeZoneSecondsFromGMT] == 32400);
    CHECK(is([[NSTimeZone abbreviationDictionary] objectForKey:@"PST"], "US/Pacific"));
    CHECK([[NSTimeZone timeZoneArray] count] > 3);

    path = write_zone_file();
    ny = path ? [NSTimeZone timeZoneWithName:path] : nil;
    CHECK(ny != nil && [[ny timeZoneDetailArray] count] == 2);
    d = [NSCalendarDate dateWithYear:2026 month:7 day:4 hour:12 minute:0 second:0 timeZone:ny];
    CHECK(is([d description], "2026-07-04 12:00:00 -0400"));
    CHECK([[d timeZoneDetail] isDaylightSavingTimeZone]);
    CHECK(is([[d timeZoneDetail] timeZoneAbbreviation], "EDT"));
    d = [NSCalendarDate dateWithYear:2026 month:12 day:4 hour:12 minute:0 second:0 timeZone:ny];
    CHECK(is([d descriptionWithCalendarFormat:@"%H:%M %Z"], "12:00 EST"));
    [NSTimeZone setDefaultTimeZone:gmt];
    CHECK(is([[NSTimeZone localTimeZone] timeZoneName], "GMT"));
    unlink("foundationtest.tz");
}

/* A class that archives a name and a back pointer. */
@interface Node : NSObject {
  @public
    NSString *name;
    Node *parent;
    NSMutableArray *children;
}
@end

@implementation Node
/* Initialize the node with the name. */
- initWithName:(NSString *)n
{
    name = [n copy];
    children = [[NSMutableArray alloc] init];
    return self;
}

/* Release the name and the children. */
- (void)dealloc
{
    [name release];
    [children release];
    [super dealloc];
}

/* Write the name, the parent (only if it is in the archive) and the
 * children. */
- (void)encodeWithCoder:(NSCoder *)c
{
    [c encodeObject:name];
    [c encodeConditionalObject:parent];
    [c encodeObject:children];
}

/* Read the name, the parent and the children. */
- initWithCoder:(NSCoder *)c
{
    name = [[c decodeObject] retain];
    parent = [c decodeObject];
    children = [[c decodeObject] retain];
    return self;
}
@end

/* Test the archiver and the unarchiver. */
static void
check_archives(void)
{
    NSMutableDictionary *d = [NSMutableDictionary dictionary];
    NSData *data;
    id back;
    Node *root = [[[Node alloc] initWithName:@"root"] autorelease];
    Node *kid = [[[Node alloc] initWithName:@"kid"] autorelease];
    Node *r2, *k2;
    NSRange range = {4, 5};
    NXStream *m;
    NXTypedStream *ts;

    [d setObject:@"text" forKey:@"string"];
    [d setObject:[NSNumber numberWithDouble:2.5] forKey:@"double"];
    [d setObject:[NSNumber numberWithInt:-7] forKey:@"int"];
    [d setObject:[NSArray arrayWithObjects:@"a", [NSData dataWithBytes:"\0\1" length:2], nil]
          forKey:@"array"];
    [d setObject:[NSValue value:&range withObjCType:@encode(NSRange)] forKey:@"range"];
    [d setObject:[NSDate dateWithTimeIntervalSinceReferenceDate:1234.5] forKey:@"date"];
    [d setObject:[NSMutableString stringWithCString:"mutable"] forKey:@"mutable"];
    data = [NSArchiver archivedDataWithRootObject:d];
    CHECK(data != nil && [data length] > 10);
    back = [NSUnarchiver unarchiveObjectWithData:data];
    CHECK([back isEqual:d]);
    CHECK([[back objectForKey:@"mutable"] isKindOfClass:[NSMutableString class]]);
    CHECK(![[back objectForKey:@"string"] isKindOfClass:[NSMutableString class]]);
    CHECK([[back objectForKey:@"int"] intValue] == -7);
    CHECK(strcmp([[back objectForKey:@"range"] objCType], @encode(NSRange)) == 0);

    /* A shared object stays shared, and a conditional object that is not
     * in the archive becomes nil. */
    kid->parent = root;
    [root->children addObject:kid];
    [root->children addObject:kid];
    r2 = [NSUnarchiver unarchiveObjectWithData:[NSArchiver archivedDataWithRootObject:root]];
    CHECK(is(r2->name, "root") && [r2->children count] == 2);
    k2 = [r2->children objectAtIndex:0];
    CHECK(k2 == [r2->children objectAtIndex:1] && k2->parent == r2);
    k2 = [NSUnarchiver unarchiveObjectWithData:[NSArchiver archivedDataWithRootObject:kid]];
    CHECK(is(k2->name, "kid") && k2->parent == nil);

    /* NXWriteNSObject and NXReadNSObject in a typed stream. */
    m = NXOpenMemory(NULL, 0, NX_READWRITE);
    ts = NXOpenTypedStream(m, NX_WRITEONLY);
    NXWriteNSObject(ts, [NSArray arrayWithObjects:@"x", @"y", nil]);
    NXCloseTypedStream(ts);
    NXSeek(m, 0, NX_FROMSTART);
    ts = NXOpenTypedStream(m, NX_READONLY);
    back = NXReadNSObject(ts);
    NXCloseTypedStream(ts);
    NXCloseMemory(m, NX_FREEBUFFER);
    CHECK(is([back componentsJoinedByString:@","], "x,y"));
}

/* An observer that counts its notifications. */
@interface Watcher : NSObject {
  @public
    int count;
    id last;
}
@end

@implementation Watcher
/* Count the notification. */
- (void)note:(NSNotification *)n
{
    count++;
    last = [n notificationObject];
}
@end

/* Test notifications and bundles. */
static void
check_notifications(void)
{
    NSNotificationCenter *nc = [NSNotificationCenter defaultCenter];
    Watcher *all = [[Watcher alloc] init], *one = [[Watcher alloc] init];
    id sender = @"sender";
    NSBundle *b = [NSBundle mainBundle];

    [nc addObserver:all selector:@selector(note:) notificationName:nil object:nil];
    [nc addObserver:one selector:@selector(note:) notificationName:@"Ping" object:sender];
    [nc postNotificationName:@"Ping" object:sender];
    [nc postNotificationName:@"Ping" object:nil];
    [nc postNotificationName:@"Pong" object:sender];
    CHECK(all->count == 3 && one->count == 1 && one->last == sender);
    [nc removeObserver:one notificationName:@"Ping" object:sender];
    [nc postNotificationName:@"Ping" object:sender];
    CHECK(one->count == 1 && all->count == 4);
    [nc removeObserver:all];
    [nc postNotificationName:@"Ping" object:sender];
    CHECK(all->count == 4);
    CHECK(is([[NSNotification notificationWithName:@"N" object:nil] notificationName], "N"));
    [all release];
    [one release];

    CHECK(b != nil && [[b bundlePath] length] > 0);
    CHECK([b pathForResource:@"no-such-file" ofType:@"txt"] == nil);
    CHECK(is([b localizedStringForKey:@"Key" value:@"Value" comment:nil], "Value"));
    CHECK(is([b localizedStringForKey:@"Key" value:nil comment:nil], "Key"));
    CHECK([b classNamed:@"Watcher"] == [Watcher class]);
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
    check_dates();
    check_archives();
    check_notifications();
    NSLog(@"foundationtest: NSLog writes %@", @"this line");
    [pool release];
    printf("foundationtest: %d of %d checks passed\n", checks - failures, checks);
    return failures != 0;
}
