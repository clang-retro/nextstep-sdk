/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Dates, time zones and calendar dates.
 *
 * A date holds a double: the seconds from the reference date (1 January
 * 2001 GMT). The calendar functions use only 32-bit integers for days,
 * and doubles for seconds.
 *
 * A time zone is one of these:
 *   - a detail (NSTimeZoneDetail): a fixed offset from GMT with an
 *     abbreviation, for example GMT or PST;
 *   - a zone from a tzfile(5) file: a list of details and the times
 *     when the detail changes;
 *   - the local time zone: it sends each message to the default time
 *     zone.
 */
#import "NSPrivate.h"
#import <foundation/NSDate.h>

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>

/* The seconds from 1 January 1970 to the reference date. */
#define REF_1970 978307200.0
/* The calendar format that description uses. */
#define DEFAULT_FORMAT @"%Y-%m-%d %H:%M:%S %z"

static const char *const month_names[12] = {"January",   "February", "March",    "April",
                                            "May",       "June",     "July",     "August",
                                            "September", "October",  "November", "December"};
static const char *const day_names[7] = {"Sunday",   "Monday", "Tuesday", "Wednesday",
                                         "Thursday", "Friday", "Saturday"};

/* Return the number of days from 1 January 1970 to the date y-m-d. The
 * day d can be larger than the length of the month. */
static int
days_from_civil(int y, int m, int d)
{
    int era, yoe, doy, doe;
    y -= m <= 2;
    era = (y >= 0 ? y : y - 399) / 400;
    yoe = y - era * 400;
    doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

/* Put the date of day z (days from 1 January 1970) in *y, *m and *d. */
static void
civil_from_days(int z, int *y, int *m, int *d)
{
    int era, doe, yoe, doy, mp;
    z += 719468;
    era = (z >= 0 ? z : z - 146096) / 146097;
    doe = z - era * 146097;
    yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    mp = (5 * doy + 2) / 153;
    *d = doy - (153 * mp + 2) / 5 + 1;
    *m = mp + (mp < 10 ? 3 : -9);
    *y = yoe + era * 400 + (*m <= 2);
}

/* The fields of a date in a time zone. */
struct fields {
    int year, month, day, hour, minute, second, weekday, yday;
};

/* Fill f from the seconds local (from 1 January 1970, local time). */
static void
split_local(double local, struct fields *f)
{
    double dd = floor(local / 86400.0);
    int days = (int)dd;
    int secs = (int)floor(local - dd * 86400.0);
    if (secs >= 86400)
        secs = 86399;
    civil_from_days(days, &f->year, &f->month, &f->day);
    f->hour = secs / 3600;
    f->minute = secs / 60 % 60;
    f->second = secs % 60;
    f->weekday = ((days + 4) % 7 + 7) % 7;
    f->yday = days - days_from_civil(f->year, 1, 1) + 1;
}

/* Return the seconds from 1 January 1970 (local time) of the fields. */
static double
join_local(int y, int mo, int d, int h, int mi, int s)
{
    return (double)days_from_civil(y, mo, d) * 86400.0 + (double)h * 3600.0 + (double)mi * 60.0 +
           (double)s;
}

@interface _NSDate : NSDate {
    NSTimeInterval interval;
}
@end

@interface _NSTZDetail : NSTimeZoneDetail {
  @public
    NSString *name;
    NSString *abbreviation;
    int offset;
    BOOL dst;
}
@end

@interface _NSTZFile : NSTimeZone {
    NSString *name;
    unsigned ntrans;
    double *times;
    unsigned char *types;
    NSArray *details;
    unsigned standard;
}
- initWithName:(NSString *)aName contents:(NSData *)data;
@end

@interface _NSLocalTZ : NSTimeZone
@end

/* Return the detail of zone at t (seconds from the reference date). */
static NSTimeZoneDetail *
detail_at(NSTimeZone *zone, NSTimeInterval t)
{
    NSDate *d = [[NSDate alloc] initWithTimeIntervalSinceReferenceDate:t];
    NSTimeZoneDetail *r = [zone timeZoneDetailForDate:d];
    [d release];
    return r;
}

/* Return the offset from GMT in seconds of zone at t (seconds from the
 * reference date). */
static int
offset_at(NSTimeZone *zone, NSTimeInterval t)
{
    return [detail_at(zone, t) timeZoneSecondsFromGMT];
}

/* Return the reference date time of the local time local (seconds from
 * 1 January 1970) in zone. */
static NSTimeInterval
local_to_ref(double local, NSTimeZone *zone)
{
    NSTimeInterval t = local - REF_1970;
    int off1 = offset_at(zone, t);
    int off2 = offset_at(zone, t - off1);
    return t - off2;
}

@implementation NSDate

/* Return a new instance of the concrete date class. */
+ allocWithZone:(NSZone *)zone
{
    if (self == [NSDate class])
        return (id)NSAllocateObject([_NSDate class], 0, zone);
    return (id)NSAllocateObject(self, 0, zone);
}

/* Return the current time in seconds from the reference date. */
+ (NSTimeInterval)timeIntervalSinceReferenceDate
{
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (double)tv.tv_sec - REF_1970 + (double)tv.tv_usec / 1e6;
}

/* Return an autoreleased date for now. */
+ (NSDate *)date
{
    return [[[self alloc] init] autorelease];
}

/* Return an autoreleased date secs seconds from now. */
+ (NSDate *)dateWithTimeIntervalSinceNow:(NSTimeInterval)secs
{
    return [[[self alloc] initWithTimeIntervalSinceNow:secs] autorelease];
}

/* Return an autoreleased date secs seconds from the reference date. */
+ (NSDate *)dateWithTimeIntervalSinceReferenceDate:(NSTimeInterval)secs
{
    return [[[self alloc] initWithTimeIntervalSinceReferenceDate:secs] autorelease];
}

/* Return a date about 2000 years in the future. */
+ (NSDate *)distantFuture
{
    static NSDate *d;
    if (!d)
        d = [[_NSDate alloc] initWithTimeIntervalSinceReferenceDate:63113904000.0];
    return d;
}

/* Return a date about 2000 years in the past. */
+ (NSDate *)distantPast
{
    static NSDate *d;
    if (!d)
        d = [[_NSDate alloc] initWithTimeIntervalSinceReferenceDate:-63114076800.0];
    return d;
}

/* Return the seconds from the reference date. Subclasses override
 * this. */
- (NSTimeInterval)timeIntervalSinceReferenceDate
{
    _NSRaise(NSInvalidArgumentException, "%s must implement timeIntervalSinceReferenceDate",
             isa->name);
}

/* Initialize the date. Subclasses override this. */
- initWithTimeIntervalSinceReferenceDate:(NSTimeInterval)secs
{
    return [super init];
}

/* Initialize the date to now. */
- init
{
    return [self initWithTimeIntervalSinceReferenceDate:[NSDate timeIntervalSinceReferenceDate]];
}

/* Initialize the date secs seconds after anotherDate. */
- (NSDate *)initWithTimeInterval:(NSTimeInterval)secs sinceDate:(NSDate *)anotherDate
{
    return [self
        initWithTimeIntervalSinceReferenceDate:[anotherDate timeIntervalSinceReferenceDate] + secs];
}

/* Initialize the date secs seconds after now. */
- (NSDate *)initWithTimeIntervalSinceNow:(NSTimeInterval)secs
{
    return [self
        initWithTimeIntervalSinceReferenceDate:[NSDate timeIntervalSinceReferenceDate] + secs];
}

/* Return the seconds from anotherDate to the date. */
- (NSTimeInterval)timeIntervalSinceDate:(NSDate *)anotherDate
{
    return [self timeIntervalSinceReferenceDate] - [anotherDate timeIntervalSinceReferenceDate];
}

/* Return the seconds from now to the date. */
- (NSTimeInterval)timeIntervalSinceNow
{
    return [self timeIntervalSinceReferenceDate] - [NSDate timeIntervalSinceReferenceDate];
}

/* Return an autoreleased date seconds after the date. */
- (NSDate *)addTimeInterval:(NSTimeInterval)seconds
{
    return [[[[self class] alloc]
        initWithTimeIntervalSinceReferenceDate:[self timeIntervalSinceReferenceDate] + seconds]
        autorelease];
}

/* Return the earlier of the date and anotherDate. */
- (NSDate *)earlierDate:(NSDate *)anotherDate
{
    return [self compare:anotherDate] == NSOrderedDescending ? anotherDate : self;
}

/* Return the later of the date and anotherDate. */
- (NSDate *)laterDate:(NSDate *)anotherDate
{
    return [self compare:anotherDate] == NSOrderedAscending ? anotherDate : self;
}

/* Compare the date with other. */
- (NSComparisonResult)compare:(NSDate *)other
{
    NSTimeInterval a = [self timeIntervalSinceReferenceDate];
    NSTimeInterval b = [other timeIntervalSinceReferenceDate];
    return a < b ? NSOrderedAscending : a > b ? NSOrderedDescending : NSOrderedSame;
}

/* Return YES if other is a date at the same time. */
- (BOOL)isEqual:other
{
    if (other == self)
        return YES;
    return [other isKindOfClass:[NSDate class]] &&
           [self timeIntervalSinceReferenceDate] == [other timeIntervalSinceReferenceDate];
}

/* Return a hash of the time in whole seconds. */
- (unsigned)hash
{
    return (unsigned)(long)[self timeIntervalSinceReferenceDate];
}

/* Dates do not change: return the date retained. */
- copyWithZone:(NSZone *)zone
{
    if (NSShouldRetainWithZone(self, zone))
        return [self retain];
    return [[[self class] allocWithZone:zone]
        initWithTimeIntervalSinceReferenceDate:[self timeIntervalSinceReferenceDate]];
}

@end

@implementation _NSDate

/* Initialize the date secs seconds after the reference date. */
- initWithTimeIntervalSinceReferenceDate:(NSTimeInterval)secs
{
    interval = secs;
    return self;
}

/* Return the seconds from the reference date. */
- (NSTimeInterval)timeIntervalSinceReferenceDate
{
    return interval;
}

@end

/* Append the number n with width digits (0 for no padding) to s. */
static void
put_num(NSMutableString *s, long n, int width)
{
    [s appendFormat:@"%0*ld", width, n];
}

/* Return the text of the date t (seconds from the reference date) in
 * zone, with the calendar format. */
static NSString *
format_date(NSString *format, NSTimeInterval t, NSTimeZone *zone)
{
    NSTimeZoneDetail *detail = detail_at(zone, t);
    int off = [detail timeZoneSecondsFromGMT];
    struct fields f;
    NSMutableString *s = [NSMutableString stringWithCapacity:32];
    unsigned i, n = [format length];

    split_local(t + REF_1970 + off, &f);
    for (i = 0; i < n; i++) {
        unichar c = [format characterAtIndex:i];
        if (c != '%' || i + 1 >= n) {
            [s appendString:_NSStringWithChars(&c, 1)];
            continue;
        }
        c = [format characterAtIndex:++i];
        switch (c) {
        case '%':
            [s appendString:@"%"];
            break;
        case 'a':
            [s appendFormat:@"%.3s", day_names[f.weekday]];
            break;
        case 'A':
            [s appendFormat:@"%s", day_names[f.weekday]];
            break;
        case 'b':
            [s appendFormat:@"%.3s", month_names[f.month - 1]];
            break;
        case 'B':
            [s appendFormat:@"%s", month_names[f.month - 1]];
            break;
        case 'c':
            [s appendString:format_date(@"%X %x", t, zone)];
            break;
        case 'd':
            put_num(s, f.day, 2);
            break;
        case 'H':
            put_num(s, f.hour, 2);
            break;
        case 'I':
            put_num(s, f.hour % 12 ? f.hour % 12 : 12, 2);
            break;
        case 'j':
            put_num(s, f.yday, 3);
            break;
        case 'm':
            put_num(s, f.month, 2);
            break;
        case 'M':
            put_num(s, f.minute, 2);
            break;
        case 'p':
            [s appendString:f.hour < 12 ? @"AM" : @"PM"];
            break;
        case 'S':
            put_num(s, f.second, 2);
            break;
        case 'w':
            put_num(s, f.weekday, 1);
            break;
        case 'x':
            [s appendString:format_date(@"%m/%d/%y", t, zone)];
            break;
        case 'X':
            [s appendString:format_date(@"%H:%M:%S", t, zone)];
            break;
        case 'y':
            put_num(s, ((f.year % 100) + 100) % 100, 2);
            break;
        case 'Y':
            put_num(s, f.year, 0);
            break;
        case 'Z':
            [s appendString:[detail timeZoneAbbreviation]];
            break;
        case 'z': {
            int a = off < 0 ? -off : off;
            [s appendFormat:@"%c%02d%02d", off < 0 ? '-' : '+', a / 3600, a / 60 % 60];
            break;
        }
        default:
            [s appendString:@"%"];
            [s appendString:_NSStringWithChars(&c, 1)];
            break;
        }
    }
    return s;
}

/* The state of the date parser. */
struct dparse {
    NSString *s;
    unsigned p;
    unsigned n;
};

/* Read up to max decimal digits (and a sign if sign is set) into *v. */
static BOOL
dp_num(struct dparse *d, int max, BOOL sign, int *v)
{
    int neg = 0, k = 0, r = 0;
    if (sign && d->p < d->n &&
        ([d->s characterAtIndex:d->p] == '-' || [d->s characterAtIndex:d->p] == '+'))
        neg = [d->s characterAtIndex:d->p++] == '-';
    while (k < max && d->p < d->n) {
        unichar c = [d->s characterAtIndex:d->p];
        if (c < '0' || c > '9')
            break;
        r = r * 10 + (c - '0');
        d->p++;
        k++;
    }
    *v = neg ? -r : r;
    return k > 0;
}

/* Read one of the names (full, or the first 3 letters) and put its index
 * in *v. */
static BOOL
dp_name(struct dparse *d, const char *const *names, int count, int *v)
{
    int i;
    for (i = 0; i < count; i++) {
        unsigned len = strlen(names[i]), k;
        unsigned m;
        for (m = 0; m < 2; m++) {
            unsigned want = m == 0 ? len : 3;
            if (d->p + want > d->n)
                continue;
            for (k = 0; k < want; k++) {
                unichar c = [d->s characterAtIndex:d->p + k];
                if (c >= 'A' && c <= 'Z')
                    c += 'a' - 'A';
                if (c != (unichar)(names[i][k] | 0x20))
                    break;
            }
            if (k == want) {
                d->p += want;
                *v = i;
                return YES;
            }
        }
    }
    return NO;
}

/* Parse text with the calendar format. Put the time in *t and the zone
 * in *zone. Return NO if the text does not match the format. */
static BOOL
parse_date(NSString *text, NSString *format, NSTimeInterval *t, NSTimeZone **zone)
{
    struct dparse d;
    int year = 2001, month = 1, day = 1, hour = 0, minute = 0, second = 0, yday = 0;
    int pm = -1, v;
    unsigned i, n = [format length];
    NSTimeZone *z = nil;

    d.s = text;
    d.p = 0;
    d.n = [text length];
    for (i = 0; i < n; i++) {
        unichar c = [format characterAtIndex:i];
        if (c == ' ' || c == '\t' || c == '\n') {
            while (d.p < d.n &&
                   ([text characterAtIndex:d.p] == ' ' || [text characterAtIndex:d.p] == '\t' ||
                    [text characterAtIndex:d.p] == '\n'))
                d.p++;
            continue;
        }
        if (c != '%' || i + 1 >= n) {
            if (d.p >= d.n || [text characterAtIndex:d.p] != c)
                return NO;
            d.p++;
            continue;
        }
        c = [format characterAtIndex:++i];
        switch (c) {
        case '%':
            if (d.p >= d.n || [text characterAtIndex:d.p] != '%')
                return NO;
            d.p++;
            break;
        case 'a':
        case 'A':
            if (!dp_name(&d, day_names, 7, &v))
                return NO;
            break;
        case 'b':
        case 'B':
            if (!dp_name(&d, month_names, 12, &v))
                return NO;
            month = v + 1;
            break;
        case 'c':
        case 'x':
        case 'X': {
            NSString *sub = c == 'c' ? @"%X %x" : c == 'x' ? @"%m/%d/%y" : @"%H:%M:%S";
            NSString *rest = [format substringFromIndex:i + 1];
            NSString *f2 = [sub stringByAppendingString:rest];
            NSString *t2 = [text substringFromIndex:d.p];
            NSTimeInterval tt;
            NSTimeZone *zz;
            if (!parse_date(t2, f2, &tt, &zz))
                return NO;
            /* The rest of the format is done: combine the fields. */
            {
                struct fields f;
                split_local(tt + REF_1970 + offset_at(zz, tt), &f);
                if (c != 'X') {
                    year = f.year;
                    month = f.month;
                    day = f.day;
                }
                if (c != 'x') {
                    hour = f.hour;
                    minute = f.minute;
                    second = f.second;
                }
                z = zz;
            }
            i = n;
            d.p = d.n;
            pm = -1;
            break;
        }
        case 'd':
            if (!dp_num(&d, 2, NO, &day))
                return NO;
            break;
        case 'H':
        case 'I':
            if (!dp_num(&d, 2, NO, &hour))
                return NO;
            break;
        case 'j':
            if (!dp_num(&d, 3, NO, &yday))
                return NO;
            break;
        case 'm':
            if (!dp_num(&d, 2, NO, &month))
                return NO;
            break;
        case 'M':
            if (!dp_num(&d, 2, NO, &minute))
                return NO;
            break;
        case 'S':
            if (!dp_num(&d, 2, NO, &second))
                return NO;
            break;
        case 'w':
            if (!dp_num(&d, 1, NO, &v))
                return NO;
            break;
        case 'y':
            if (!dp_num(&d, 2, NO, &year))
                return NO;
            year += year < 70 ? 2000 : 1900;
            break;
        case 'Y':
            if (!dp_num(&d, 6, YES, &year))
                return NO;
            break;
        case 'p':
            if (d.p + 2 > d.n)
                return NO;
            v = [text characterAtIndex:d.p] | 0x20;
            if ((v != 'a' && v != 'p') || ([text characterAtIndex:d.p + 1] | 0x20) != 'm')
                return NO;
            pm = v == 'p';
            d.p += 2;
            break;
        case 'z': {
            int sign = 1, hhmm;
            if (d.p < d.n && [text characterAtIndex:d.p] == '-')
                sign = -1;
            if (d.p < d.n &&
                ([text characterAtIndex:d.p] == '-' || [text characterAtIndex:d.p] == '+'))
                d.p++;
            if (!dp_num(&d, 4, NO, &hhmm))
                return NO;
            z = [NSTimeZone timeZoneForSecondsFromGMT:sign * (hhmm / 100 * 3600 + hhmm % 100 * 60)];
            break;
        }
        case 'Z': {
            unsigned start = d.p;
            NSString *abbr;
            while (d.p < d.n) {
                unichar ch = [text characterAtIndex:d.p];
                if (!((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') || ch == '/' ||
                      ch == '_'))
                    break;
                d.p++;
            }
            if (d.p == start)
                return NO;
            abbr = [text substringFromRange:NSMakeRangeLocal(start, d.p - start)];
            z = [NSTimeZone timeZoneWithAbbreviation:abbr];
            if (!z)
                z = [NSTimeZone timeZoneWithName:abbr];
            if (!z)
                return NO;
            break;
        }
        default:
            return NO;
        }
    }
    if (pm == 1 && hour < 12)
        hour += 12;
    else if (pm == 0 && hour == 12)
        hour = 0;
    if (yday > 0) {
        month = 1;
        day = yday;
    }
    if (!z)
        z = [NSTimeZone defaultTimeZone];
    *zone = z;
    *t = local_to_ref(join_local(year, month, day, hour, minute, second), z);
    return YES;
}

@implementation NSDate (NSCalendarDateExtras)

/* Initialize the date from text in the format of description:
 * "2001-01-01 00:00:00 +0000". Return nil if the text is not correct. */
- initWithString:(NSString *)description
{
    NSTimeInterval t;
    NSTimeZone *z;
    if (!parse_date(description, DEFAULT_FORMAT, &t, &z)) {
        [self release];
        return nil;
    }
    return [self initWithTimeIntervalSinceReferenceDate:t];
}

/* Return an autoreleased calendar date for the date, with the format and
 * the time zone (nil for the defaults). */
- (NSCalendarDate *)dateWithCalendarFormat:(NSString *)format timeZone:(NSTimeZone *)aTimeZone
{
    NSCalendarDate *d = [[[NSCalendarDate alloc]
        initWithTimeIntervalSinceReferenceDate:[self timeIntervalSinceReferenceDate]] autorelease];
    if (format)
        [d setCalendarFormat:format];
    if (aTimeZone)
        [d setTimeZone:aTimeZone];
    return d;
}

/* Return the date as "YYYY-MM-DD HH:MM:SS +HHMM" in the default time
 * zone. */
- (NSString *)description
{
    return [self descriptionWithCalendarFormat:nil timeZone:nil];
}

/* Return the date with the format and the time zone (nil for the
 * defaults). */
- (NSString *)descriptionWithCalendarFormat:(NSString *)format timeZone:(NSTimeZone *)aTimeZone
{
    return format_date(format ? format : DEFAULT_FORMAT, [self timeIntervalSinceReferenceDate],
                       aTimeZone ? aTimeZone : (NSTimeZone *)[NSTimeZone defaultTimeZone]);
}

@end

@implementation NSCalendarDate

/* Return an autoreleased calendar date for the fields in aTimeZone. */
+ (NSCalendarDate *)dateWithYear:(int)year
                           month:(unsigned)month
                             day:(unsigned)day
                            hour:(unsigned)hour
                          minute:(unsigned)minute
                          second:(unsigned)second
                        timeZone:(NSTimeZone *)aTimeZone
{
    return [[[self alloc] initWithYear:year
                                 month:month
                                   day:day
                                  hour:hour
                                minute:minute
                                second:second
                              timeZone:aTimeZone] autorelease];
}

/* Return an autoreleased calendar date from text in the format, or
 * nil. */
+ (NSCalendarDate *)dateWithString:(NSString *)description calendarFormat:(NSString *)format
{
    return [[[self alloc] initWithString:description calendarFormat:format] autorelease];
}

/* Initialize the date secs seconds after the reference date, in the
 * default time zone. */
- initWithTimeIntervalSinceReferenceDate:(NSTimeInterval)secs
{
    _timeIntervalSinceReferenceDate = secs;
    _timeZone = [[NSTimeZone defaultTimeZone] retain];
    _formatString = [DEFAULT_FORMAT retain];
    return self;
}

/* Initialize the date from the fields in aTimeZone (nil for the default
 * time zone). */
- initWithYear:(int)year
         month:(unsigned)month
           day:(unsigned)day
          hour:(unsigned)hour
        minute:(unsigned)minute
        second:(unsigned)second
      timeZone:(NSTimeZone *)aTimeZone
{
    NSTimeZone *z = aTimeZone ? aTimeZone : (NSTimeZone *)[NSTimeZone defaultTimeZone];
    self = [self
        initWithTimeIntervalSinceReferenceDate:local_to_ref(join_local(year, (int)month, (int)day,
                                                                       (int)hour, (int)minute,
                                                                       (int)second),
                                                            z)];
    [self setTimeZone:z];
    return self;
}

/* Initialize the date from text in the default format. */
- initWithString:(NSString *)description
{
    return [self initWithString:description calendarFormat:DEFAULT_FORMAT];
}

/* Initialize the date from text in the format. Return nil if the text
 * does not match. */
- initWithString:(NSString *)description calendarFormat:(NSString *)format
{
    NSTimeInterval t;
    NSTimeZone *z;
    if (!parse_date(description, format, &t, &z)) {
        [self release];
        return nil;
    }
    self = [self initWithTimeIntervalSinceReferenceDate:t];
    [self setTimeZone:z];
    [self setCalendarFormat:format];
    return self;
}

/* Release the time zone and the format. */
- (void)dealloc
{
    [_timeZone release];
    [_formatString release];
    [super dealloc];
}

/* Return the seconds from the reference date. */
- (NSTimeInterval)timeIntervalSinceReferenceDate
{
    return _timeIntervalSinceReferenceDate;
}

/* Return the time zone detail at the date. */
- (NSTimeZoneDetail *)timeZoneDetail
{
    return [(NSTimeZone *)_timeZone timeZoneDetailForDate:self];
}

/* Set the time zone (nil for the default time zone). */
- (void)setTimeZone:(NSTimeZone *)aTimeZone
{
    NSTimeZone *z = aTimeZone ? aTimeZone : (NSTimeZone *)[NSTimeZone defaultTimeZone];
    [z retain];
    [_timeZone release];
    _timeZone = (NSTimeZoneDetail *)z;
}

/* Return the calendar format of description. */
- (NSString *)calendarFormat
{
    return _formatString;
}

/* Set the calendar format of description. */
- (void)setCalendarFormat:(NSString *)format
{
    NSString *f = [(format ? format : DEFAULT_FORMAT) copyWithZone:NULL];
    [_formatString release];
    _formatString = f;
}

/* Fill f with the fields of the date in its time zone. */
static void
cal_fields(NSCalendarDate *self, struct fields *f)
{
    NSTimeInterval t = self->_timeIntervalSinceReferenceDate;
    split_local(t + REF_1970 + offset_at((NSTimeZone *)self->_timeZone, t), f);
}

/* Return the year (1 is the first year of the common era). */
- (int)yearOfCommonEra
{
    struct fields f;
    cal_fields(self, &f);
    return f.year;
}

/* Return the month, 1 to 12. */
- (int)monthOfYear
{
    struct fields f;
    cal_fields(self, &f);
    return f.month;
}

/* Return the day of the month, 1 to 31. */
- (int)dayOfMonth
{
    struct fields f;
    cal_fields(self, &f);
    return f.day;
}

/* Return the day of the week, 0 (Sunday) to 6. */
- (int)dayOfWeek
{
    struct fields f;
    cal_fields(self, &f);
    return f.weekday;
}

/* Return the day of the year, 1 to 366. */
- (int)dayOfYear
{
    struct fields f;
    cal_fields(self, &f);
    return f.yday;
}

/* Return the hour, 0 to 23. */
- (int)hourOfDay
{
    struct fields f;
    cal_fields(self, &f);
    return f.hour;
}

/* Return the minute, 0 to 59. */
- (int)minuteOfHour
{
    struct fields f;
    cal_fields(self, &f);
    return f.minute;
}

/* Return the second, 0 to 59. */
- (int)secondOfMinute
{
    struct fields f;
    cal_fields(self, &f);
    return f.second;
}

/* Return an autoreleased calendar date with the values added to the
 * fields. A month after the end of the year goes into the next year. */
- (NSCalendarDate *)addYear:(int)year
                      month:(int)month
                        day:(int)day
                       hour:(int)hour
                     minute:(int)minute
                     second:(int)second
{
    struct fields f;
    int m, y;
    NSCalendarDate *r;
    cal_fields(self, &f);
    m = f.month - 1 + month;
    y = f.year + year + (m >= 0 ? m / 12 : (m - 11) / 12);
    m = ((m % 12) + 12) % 12 + 1;
    r = [[[[self class] alloc]
        initWithTimeIntervalSinceReferenceDate:local_to_ref(
                                                   join_local(y, m, f.day + day, f.hour + hour,
                                                              f.minute + minute, f.second + second),
                                                   (NSTimeZone *)_timeZone)] autorelease];
    [r setTimeZone:(NSTimeZone *)_timeZone];
    [r setCalendarFormat:_formatString];
    return r;
}

/* Return the date in its calendar format and time zone. */
- (NSString *)description
{
    return format_date(_formatString, _timeIntervalSinceReferenceDate, (NSTimeZone *)_timeZone);
}

/* Return the date in the format and its time zone. */
- (NSString *)descriptionWithCalendarFormat:(NSString *)format
{
    return format_date(format, _timeIntervalSinceReferenceDate, (NSTimeZone *)_timeZone);
}

/* Return the date in the format and the time zone (nil for the time zone
 * of the date). */
- (NSString *)descriptionWithCalendarFormat:(NSString *)format timeZone:(NSTimeZone *)aTimeZone
{
    return format_date(format ? format : _formatString, _timeIntervalSinceReferenceDate,
                       aTimeZone ? aTimeZone : (NSTimeZone *)_timeZone);
}

@end

/* The time zones of the abbreviation dictionary: abbreviation, region
 * name, offset from GMT and daylight saving time. */
static const struct {
    const char *abbr;
    const char *region;
    int offset;
    BOOL dst;
} known_zones[] = {
    {"GMT", "GMT", 0, NO},
    {"UTC", "GMT", 0, NO},
    {"BST", "Europe/London", 3600, YES},
    {"CET", "Europe/Berlin", 3600, NO},
    {"CEST", "Europe/Berlin", 7200, YES},
    {"MET", "MET", 3600, NO},
    {"EET", "Europe/Helsinki", 7200, NO},
    {"EEST", "Europe/Helsinki", 10800, YES},
    {"JST", "Japan", 32400, NO},
    {"AST", "Canada/Atlantic", -14400, NO},
    {"ADT", "Canada/Atlantic", -10800, YES},
    {"EST", "US/Eastern", -18000, NO},
    {"EDT", "US/Eastern", -14400, YES},
    {"CST", "US/Central", -21600, NO},
    {"CDT", "US/Central", -18000, YES},
    {"MST", "US/Mountain", -25200, NO},
    {"MDT", "US/Mountain", -21600, YES},
    {"PST", "US/Pacific", -28800, NO},
    {"PDT", "US/Pacific", -25200, YES},
    {"HST", "US/Hawaii", -36000, NO},
};
#define N_KNOWN_ZONES (sizeof(known_zones) / sizeof(known_zones[0]))

static NSTimeZone *default_zone;

/* Return a new detail. */
static _NSTZDetail *
new_detail(NSString *name, NSString *abbr, int offset, BOOL dst)
{
    _NSTZDetail *d = [[_NSTZDetail alloc] init];
    d->name = [name copyWithZone:NULL];
    d->abbreviation = [abbr copyWithZone:NULL];
    d->offset = offset;
    d->dst = dst;
    return d;
}

/* Return the text "+HHMM" or "-HHMM" for an offset in seconds. */
static NSString *
offset_name(int seconds)
{
    int a = seconds < 0 ? -seconds : seconds;
    return
        [NSString stringWithFormat:@"%c%02d%02d", seconds < 0 ? '-' : '+', a / 3600, a / 60 % 60];
}

/* Read the file at path into an NSData, or return nil. */
static NSData *
read_zone_file(NSString *path)
{
    return [NSData dataWithContentsOfFile:path];
}

@implementation NSTimeZone

/* Set the default time zone. */
+ (void)setDefaultTimeZone:(NSTimeZone *)aTimeZone
{
    [aTimeZone retain];
    [default_zone release];
    default_zone = aTimeZone;
}

/* Return the default time zone. The first time, read the file that
 * $TZFILE names, or the zone that $TZ names, or
 * /etc/zoneinfo/localtime. If there is no file, use GMT. */
+ (NSTimeZoneDetail *)defaultTimeZone
{
    if (!default_zone) {
        const char *e = getenv("TZFILE");
        NSData *data = nil;
        if (e && *e)
            data = read_zone_file([NSString stringWithCString:e]);
        if (!data && (e = getenv("TZ")) != NULL && *e)
            default_zone = [[NSTimeZone timeZoneWithName:[NSString stringWithCString:e]] retain];
        if (!data && !default_zone)
            data = read_zone_file(@"/etc/zoneinfo/localtime");
        if (!default_zone && data)
            default_zone = [[_NSTZFile alloc] initWithName:@"localtime" contents:data];
        if (!default_zone)
            default_zone = new_detail(@"GMT", @"GMT", 0, NO);
    }
    return (NSTimeZoneDetail *)default_zone;
}

/* Return the local time zone: an object that uses the current default
 * time zone for each message. */
+ (NSTimeZone *)localTimeZone
{
    static NSTimeZone *local;
    if (!local)
        local = [[_NSLocalTZ alloc] init];
    return local;
}

/* Return a dictionary from the known abbreviations to region names. */
+ (NSDictionary *)abbreviationDictionary
{
    static NSMutableDictionary *dict;
    unsigned i;
    if (!dict) {
        dict = [[NSMutableDictionary alloc] init];
        for (i = 0; i < N_KNOWN_ZONES; i++)
            [dict setObject:[NSString stringWithCString:known_zones[i].region]
                     forKey:[NSString stringWithCString:known_zones[i].abbr]];
    }
    return dict;
}

/* Return the known region names, in arrays of names with the same
 * standard offset from GMT. */
+ (NSArray *)timeZoneArray
{
    NSMutableArray *groups = [NSMutableArray array];
    NSMutableArray *offsets = [NSMutableArray array];
    unsigned i;
    for (i = 0; i < N_KNOWN_ZONES; i++) {
        NSNumber *off;
        NSString *region = [NSString stringWithCString:known_zones[i].region];
        unsigned k;
        if (known_zones[i].dst)
            continue;
        off = [NSNumber numberWithInt:known_zones[i].offset];
        k = [offsets indexOfObject:off];
        if (k == NSNotFound) {
            [offsets addObject:off];
            [groups addObject:[NSMutableArray array]];
            k = [groups count] - 1;
        }
        if (![[groups objectAtIndex:k] containsObject:region])
            [[groups objectAtIndex:k] addObject:region];
    }
    return groups;
}

/* Return the time zone from the tzfile(5) file aTimeZoneName (in
 * /etc/zoneinfo, or a full path). Return nil if there is no file. "GMT"
 * and "UTC" always give GMT. */
+ (NSTimeZone *)timeZoneWithName:(NSString *)aTimeZoneName
{
    NSData *data = nil;
    if ([aTimeZoneName hasPrefix:@"/"]) {
        data = read_zone_file(aTimeZoneName);
    } else {
        data = read_zone_file([@"/etc/zoneinfo/" stringByAppendingString:aTimeZoneName]);
        if (!data)
            data = read_zone_file([@"/usr/share/zoneinfo/" stringByAppendingString:aTimeZoneName]);
    }
    if (data)
        return [[[_NSTZFile alloc] initWithName:aTimeZoneName contents:data] autorelease];
    if ([aTimeZoneName isEqualToString:@"GMT"] || [aTimeZoneName isEqualToString:@"UTC"])
        return [new_detail(@"GMT", @"GMT", 0, NO) autorelease];
    return nil;
}

/* Return the time zone of the abbreviation. Use the file of its region
 * if there is one; otherwise use a fixed offset. Return nil if the
 * abbreviation is not known. */
+ (NSTimeZone *)timeZoneWithAbbreviation:(NSString *)abbreviation
{
    unsigned i;
    for (i = 0; i < N_KNOWN_ZONES; i++) {
        NSString *a = [NSString stringWithCString:known_zones[i].abbr];
        NSString *region;
        NSTimeZone *z;
        if (![a isEqualToString:abbreviation])
            continue;
        region = [NSString stringWithCString:known_zones[i].region];
        z = [NSTimeZone timeZoneWithName:region];
        if (z && [z isKindOfClass:[_NSTZFile class]])
            return z;
        return [new_detail(region, a, known_zones[i].offset, known_zones[i].dst) autorelease];
    }
    return nil;
}

/* Return a time zone with a fixed offset from GMT and no name. */
+ (NSTimeZone *)timeZoneForSecondsFromGMT:(int)seconds
{
    NSString *n = seconds == 0 ? @"GMT" : offset_name(seconds);
    return [new_detail(nil, n, seconds, NO) autorelease];
}

/* Return the name of the time zone. Subclasses override this. */
- (NSString *)timeZoneName
{
    _NSRaise(NSInvalidArgumentException, "%s must implement timeZoneName", isa->name);
}

/* Return the details of the time zone. Subclasses override this. */
- (NSArray *)timeZoneDetailArray
{
    _NSRaise(NSInvalidArgumentException, "%s must implement timeZoneDetailArray", isa->name);
}

/* Return the detail at date. Subclasses override this. */
- (NSTimeZoneDetail *)timeZoneDetailForDate:(NSDate *)date
{
    _NSRaise(NSInvalidArgumentException, "%s must implement timeZoneDetailForDate:", isa->name);
}

/* Return the offset from GMT now. */
- (int)timeZoneSecondsFromGMT
{
    return [[self timeZoneDetailForDate:[NSDate date]] timeZoneSecondsFromGMT];
}

/* Return the abbreviation now. */
- (NSString *)timeZoneAbbreviation
{
    return [[self timeZoneDetailForDate:[NSDate date]] timeZoneAbbreviation];
}

/* Return YES if daylight saving time is in effect now. */
- (BOOL)isDaylightSavingTimeZone
{
    return [[self timeZoneDetailForDate:[NSDate date]] isDaylightSavingTimeZone];
}

/* Time zones do not change: return the time zone retained. */
- copyWithZone:(NSZone *)zone
{
    return [self retain];
}

/* Return the name of the time zone. */
- (NSString *)description
{
    return [self timeZoneName];
}

@end

@implementation NSTimeZoneDetail

/* Return the offset from GMT. Subclasses override this. */
- (int)timeZoneSecondsFromGMT
{
    _NSRaise(NSInvalidArgumentException, "%s must implement timeZoneSecondsFromGMT", isa->name);
}

/* Return the abbreviation. Subclasses override this. */
- (NSString *)timeZoneAbbreviation
{
    _NSRaise(NSInvalidArgumentException, "%s must implement timeZoneAbbreviation", isa->name);
}

/* Return YES for daylight saving time. Subclasses override this. */
- (BOOL)isDaylightSavingTimeZone
{
    return NO;
}

/* A detail is its own detail at all dates. */
- (NSTimeZoneDetail *)timeZoneDetailForDate:(NSDate *)date
{
    return self;
}

/* Return an array with only the detail. */
- (NSArray *)timeZoneDetailArray
{
    return [NSArray arrayWithObject:self];
}

/* Return the abbreviation. */
- (NSString *)timeZoneName
{
    return [self timeZoneAbbreviation];
}

@end

@implementation _NSTZDetail

/* Release the name and the abbreviation. */
- (void)dealloc
{
    [name release];
    [abbreviation release];
    [super dealloc];
}

/* Return the region name, or the abbreviation if there is no name. */
- (NSString *)timeZoneName
{
    return name ? name : abbreviation;
}

/* Return the offset from GMT in seconds. */
- (int)timeZoneSecondsFromGMT
{
    return offset;
}

/* Return the abbreviation. */
- (NSString *)timeZoneAbbreviation
{
    return abbreviation;
}

/* Return YES for daylight saving time. */
- (BOOL)isDaylightSavingTimeZone
{
    return dst;
}

/* Return YES if other is a detail with the same values. */
- (BOOL)isEqual:other
{
    if (other == self)
        return YES;
    return [other isKindOfClass:[NSTimeZoneDetail class]] &&
           [other timeZoneSecondsFromGMT] == offset &&
           [[other timeZoneAbbreviation] isEqual:abbreviation] &&
           [other isDaylightSavingTimeZone] == dst;
}

/* Return a hash of the offset. */
- (unsigned)hash
{
    return (unsigned)offset;
}

@end

/* Return the big-endian 32-bit integer at b. */
static long
be32(const unsigned char *b)
{
    unsigned long v = ((unsigned long)b[0] << 24) | ((unsigned long)b[1] << 16) |
                      ((unsigned long)b[2] << 8) | b[3];
    return (long)(v & 0x80000000UL ? -(long)(~v & 0xffffffffUL) - 1 : (long)v);
}

@implementation _NSTZFile

/* Initialize the time zone from the tzfile(5) data (the 32-bit part).
 * Return nil if the data is not correct. */
- initWithName:(NSString *)aName contents:(NSData *)data
{
    const unsigned char *b = [data bytes];
    unsigned len = [data length], i;
    long timecnt, typecnt, charcnt;
    const unsigned char *tt, *ti, *ty, *ch;
    NSMutableArray *list;

    self = [super init];
    if (len < 44 || memcmp(b, "TZif", 4) != 0) {
        [self release];
        return nil;
    }
    timecnt = be32(b + 32);
    typecnt = be32(b + 36);
    charcnt = be32(b + 40);
    if (timecnt < 0 || typecnt <= 0 || typecnt > 256 || charcnt < 0 ||
        44 + timecnt * 5 + typecnt * 6 + charcnt > (long)len) {
        [self release];
        return nil;
    }
    tt = b + 44;
    ti = tt + timecnt * 4;
    ty = ti + timecnt;
    ch = ty + typecnt * 6;
    name = [aName copyWithZone:NULL];
    ntrans = (unsigned)timecnt;
    times = malloc((ntrans ? ntrans : 1) * sizeof(double));
    types = malloc(ntrans ? ntrans : 1);
    for (i = 0; i < ntrans; i++) {
        times[i] = (double)be32(tt + 4 * i);
        types[i] = ti[i] < typecnt ? ti[i] : 0;
    }
    list = [NSMutableArray array];
    standard = 0;
    for (i = 0; i < (unsigned)typecnt; i++) {
        const unsigned char *t = ty + 6 * i;
        unsigned ai = t[5];
        const char *abbr = ai < (unsigned)charcnt ? (const char *)ch + ai : "";
        char buf[16];
        unsigned k;
        _NSTZDetail *d;
        for (k = 0; k < sizeof(buf) - 1 && ai + k < (unsigned)charcnt && abbr[k]; k++)
            buf[k] = abbr[k];
        buf[k] = 0;
        d = new_detail(name, [NSString stringWithCString:buf], (int)be32(t), t[4] != 0);
        [list addObject:d];
        [d release];
        /* The first detail without daylight saving time is the standard
         * detail. */
        if (t[4] == 0 && ty[6 * standard + 4] != 0)
            standard = i;
    }
    details = [list copyWithZone:NULL];
    return self;
}

/* Free the tables. */
- (void)dealloc
{
    [name release];
    [details release];
    free(times);
    free(types);
    [super dealloc];
}

/* Return the name of the time zone. */
- (NSString *)timeZoneName
{
    return name;
}

/* Return the details of the time zone. */
- (NSArray *)timeZoneDetailArray
{
    return details;
}

/* Return the detail at date: the detail of the last change at or before
 * the date. Before the first change, use the first standard detail. */
- (NSTimeZoneDetail *)timeZoneDetailForDate:(NSDate *)date
{
    double t = [date timeIntervalSinceReferenceDate] + REF_1970;
    unsigned lo = 0, hi = ntrans;
    if (ntrans == 0 || t < times[0])
        return [details objectAtIndex:standard];
    while (hi - lo > 1) {
        unsigned mid = (lo + hi) / 2;
        if (times[mid] <= t)
            lo = mid;
        else
            hi = mid;
    }
    return [details objectAtIndex:types[lo]];
}

@end

@implementation _NSLocalTZ

/* Return the name of the default time zone. */
- (NSString *)timeZoneName
{
    return [[NSTimeZone defaultTimeZone] timeZoneName];
}

/* Return the details of the default time zone. */
- (NSArray *)timeZoneDetailArray
{
    return [[NSTimeZone defaultTimeZone] timeZoneDetailArray];
}

/* Return the detail of the default time zone at date. */
- (NSTimeZoneDetail *)timeZoneDetailForDate:(NSDate *)date
{
    return [[NSTimeZone defaultTimeZone] timeZoneDetailForDate:date];
}

/* The local time zone is never released. */
- (oneway void)release
{
}

@end
