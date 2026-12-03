/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Dates, time zones and calendar dates. A date is a count of seconds
 * from the reference date, 1 January 2001 00:00:00 GMT. The reference
 * date is 978307200 seconds after 1 January 1970 00:00:00 GMT.
 */
#ifndef _FOUNDATION_NSDATE_H_
#define _FOUNDATION_NSDATE_H_

#import <foundation/NSObject.h>

@class NSString, NSArray, NSDictionary;

typedef double NSTimeInterval;

@interface NSDate : NSObject <NSCopying>
- (NSTimeInterval)timeIntervalSinceReferenceDate;
@end

@interface NSDate (NSExtendedDate)
- (NSTimeInterval)timeIntervalSinceDate:(NSDate *)anotherDate;
- (NSTimeInterval)timeIntervalSinceNow;
- (NSDate *)addTimeInterval:(NSTimeInterval)seconds;
- (NSDate *)earlierDate:(NSDate *)anotherDate;
- (NSDate *)laterDate:(NSDate *)anotherDate;
- (NSComparisonResult)compare:(NSDate *)other;
- (BOOL)isEqual:other;
+ (NSTimeInterval)timeIntervalSinceReferenceDate;
@end

@interface NSDate (NSDateCreation)
+ allocWithZone:(NSZone *)zone;
+ (NSDate *)date;
+ (NSDate *)dateWithTimeIntervalSinceNow:(NSTimeInterval)secs;
+ (NSDate *)dateWithTimeIntervalSinceReferenceDate:(NSTimeInterval)secs;
+ (NSDate *)distantFuture;
+ (NSDate *)distantPast;
- initWithTimeIntervalSinceReferenceDate:(NSTimeInterval)secsToBeAdded;
- init;
- (NSDate *)initWithTimeInterval:(NSTimeInterval)secsToBeAdded sinceDate:(NSDate *)anotherDate;
- (NSDate *)initWithTimeIntervalSinceNow:(NSTimeInterval)secsToBeAddedToNow;
@end

@class NSTimeZoneDetail;

@interface NSTimeZone : NSObject <NSCopying>
+ (void)setDefaultTimeZone:(NSTimeZone *)aTimeZone;
+ (NSTimeZoneDetail *)defaultTimeZone;
+ (NSTimeZone *)localTimeZone;
+ (NSDictionary *)abbreviationDictionary;
+ (NSArray *)timeZoneArray;
+ (NSTimeZone *)timeZoneWithName:(NSString *)aTimeZoneName;
+ (NSTimeZone *)timeZoneWithAbbreviation:(NSString *)abbreviation;
+ (NSTimeZone *)timeZoneForSecondsFromGMT:(int)seconds;
- (NSString *)timeZoneName;
- (NSArray *)timeZoneDetailArray;
- (NSTimeZoneDetail *)timeZoneDetailForDate:(NSDate *)date;
@end

@interface NSTimeZoneDetail : NSTimeZone
- (int)timeZoneSecondsFromGMT;
- (NSString *)timeZoneAbbreviation;
- (BOOL)isDaylightSavingTimeZone;
@end

@interface NSCalendarDate : NSDate {
    NSTimeInterval _timeIntervalSinceReferenceDate;
    NSTimeZoneDetail *_timeZone;
    NSString *_formatString;
}
+ (NSCalendarDate *)dateWithYear:(int)year
                           month:(unsigned)month
                             day:(unsigned)day
                            hour:(unsigned)hour
                          minute:(unsigned)minute
                          second:(unsigned)second
                        timeZone:(NSTimeZone *)aTimeZone;
+ (NSCalendarDate *)dateWithString:(NSString *)description calendarFormat:(NSString *)format;
- initWithYear:(int)year
         month:(unsigned)month
           day:(unsigned)day
          hour:(unsigned)hour
        minute:(unsigned)minute
        second:(unsigned)second
      timeZone:(NSTimeZone *)aTimeZone;
- initWithString:(NSString *)description;
- initWithString:(NSString *)description calendarFormat:(NSString *)format;
- (NSTimeZoneDetail *)timeZoneDetail;
- (void)setTimeZone:(NSTimeZone *)aTimeZone;
- (NSString *)calendarFormat;
- (void)setCalendarFormat:(NSString *)format;
- (int)yearOfCommonEra;
- (int)monthOfYear;
- (int)dayOfMonth;
- (int)dayOfWeek;
- (int)dayOfYear;
- (int)hourOfDay;
- (int)minuteOfHour;
- (int)secondOfMinute;
- (NSCalendarDate *)addYear:(int)year
                      month:(int)month
                        day:(int)day
                       hour:(int)hour
                     minute:(int)minute
                     second:(int)second;
- (NSString *)description;
- (NSString *)descriptionWithCalendarFormat:(NSString *)format;
- (NSString *)descriptionWithCalendarFormat:(NSString *)format timeZone:(NSTimeZone *)timeZone;
@end

@interface NSDate (NSCalendarDateExtras)
- initWithString:(NSString *)description;
- (NSCalendarDate *)dateWithCalendarFormat:(NSString *)format timeZone:(NSTimeZone *)aTimeZone;
- (NSString *)description;
- (NSString *)descriptionWithCalendarFormat:(NSString *)format timeZone:(NSTimeZone *)aTimeZone;
@end

#endif /* _FOUNDATION_NSDATE_H_ */
