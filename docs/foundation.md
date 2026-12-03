# Foundation

This document tells you about `libFoundation.a`, the Foundation library
of the SDK. It is a new implementation of the Foundation API of
NEXTSTEP 3.3. It does not contain code from NeXT.

## Compile and link

Foundation uses NeXT constant strings. A constant string (`@"text"`)
must be an object of the class `NXConstantString`. Give these options
to clang:

    clang --target=m68k-next-nextstep3 -fobjc-runtime=macosx-fragile-10.0 \
        -fno-constant-cfstrings -fconstant-string-class=NXConstantString \
        prog.m -lFoundation -o prog

The headers are in `foundation/` (lowercase), as in NEXTSTEP 3.3:

    #import <foundation/NSString.h>

## Contents

| Header | Contents |
|---|---|
| `NSZone.h` | `NSZone` (the same as `NXZone`), `NSCreateZone`, `NSDefaultMallocZone`, `NSZoneMalloc` and the other zone functions |
| `NSObject.h` | `NSObject`, the `NSObject`, `NSCopying` and `NSMutableCopying` protocols, `NSAllocateObject`, `NSDeallocateObject`, `NSCopyObject` and the reference count functions |
| `NSObjCRuntime.h` | `NSStringFromSelector`, `NSSelectorFromString`, `NSStringFromClass`, `NSClassFromString` |
| `NSAutoreleasePool.h` | `NSAutoreleasePool` |
| `NSException.h` | `NSException`, `NSAssertionHandler`, `NS_DURING`, `NS_HANDLER`, `NS_ENDHANDLER`, the assertion macros and the exception names |
| `NSString.h` | `NSString`, `NSMutableString`, `NSSimpleCString`, `NXConstantString` |
| `NSArray.h` | `NSArray`, `NSMutableArray` |
| `NSDictionary.h` | `NSDictionary`, `NSMutableDictionary` |
| `NSData.h` | `NSData`, `NSMutableData` |
| `NSValue.h` | `NSValue`, `NSNumber` |
| `NSCharacterSet.h` | `NSCharacterSet`, `NSMutableCharacterSet` |
| `NSScanner.h` | `NSScanner` |
| `NSRange.h` | `NSRange`, `NSMaxRange`, `NSLocationInRange`, `NSUnionRange`, `NSIntersectionRange`, `NSStringFromRange` |
| `NSUtilities.h` | `NSLog`, `NSLogv`, `NSEnumerator`, the property list parser and the `Object` compatibility methods |
| `NSPathUtilities.h` | The path methods of `NSString`, `NSHomeDirectory`, `NSHomeDirectoryForUser`, `NSUserName` |
| `NSDate.h` | `NSDate`, `NSCalendarDate`, `NSTimeZone`, `NSTimeZoneDetail` |
| `NSCoder.h` | `NSCoder` |
| `NSArchiver.h` | `NSArchiver`, `NSUnarchiver`, `NXWriteNSObject`, `NXReadNSObject` |
| `NSNotification.h` | `NSNotification`, `NSNotificationCenter` |
| `NSBundle.h` | `NSBundle` |

The library supplies all the classes and functions of the NEXTSTEP 3.3
Foundation.

`libFoundation.a` is a static library. The linker adds an object file
only when the program uses a symbol in it. Some files contain only
categories (for example the `NSCoding` methods and the path methods).
`NSObject` refers to these files, thus each program that uses
Foundation gets all the methods.

## How constant strings work

clang puts each constant string in the section `__OBJC,__cstring_object`.
Each string has three words: the class, the address of the characters
and the length. The class word is the address of
`_NXConstantStringClassReference`, which libsys defines.

When the run time loads the program, it finds the class
`NXConstantString` in `libFoundation.a`. Then it writes the address of
this class into the class word of each constant string. If the program
does not link `libFoundation.a`, a message to a constant string stops
the program with the message "the program has no class
NXConstantString".

A constant string does not use reference counts. `retain`, `release`
and `autorelease` do nothing.

## Class clusters

`NSString`, `NSArray`, `NSDictionary`, `NSData`, `NSValue`,
`NSCharacterSet` and `NSScanner` are abstract classes. `+allocWithZone:`
of the abstract class makes an object of a private concrete class. A
subclass of the abstract class gets its own class, as in NEXTSTEP. A
subclass must then implement the primitive methods, for example
`length` and `characterAtIndex:` for `NSString`.

## Reference counts

`NSObject` keeps the reference count outside the object, in a hash
table. An object that has a count of one is not in the table.
`NSIncrementExtraRefCount` and `NSDecrementExtraRefCountWasZero` change
the count in the table.

An autorelease pool adds itself to the top of the pool stack when you
make it. When you release a pool, it releases the pools above it, then
it sends `release` to each of its objects one time for each
`autorelease`.

## Exceptions

`NSException` uses the exception handlers of libsys (`NX_DURING`). An
`NSException` raises the error code `NSExceptionBase`, with the
exception object in `data1`. Thus you can put `NS_DURING` blocks and
`NX_DURING` blocks in the same program. In the `NS_HANDLER` block, the
variable `exception` is the exception. For an `NX_RAISE` error that
is not an `NSException`, `exception` is `nil`.

If no handler catches an exception, Foundation calls the handler that
you set with `NSSetUncaughtExceptionHandler`. If you did not set a
handler, Foundation writes the name and the reason of the exception to
the standard error, and stops the program with the exit status 1.

## Strings

A string contains `unichar` characters (16 bits). The default C string
encoding is ISO Latin-1, because the SDK has no NEXTSTEP encoding table.
`cString` raises `NSGenericException` for a character above 255. These
encodings are available:

| Encoding | Conversion |
|---|---|
| `NSASCIIStringEncoding`, `NSNEXTSTEPStringEncoding`, `NSISOLatin1StringEncoding` | One byte for each character (ISO Latin-1) |
| `NSUnicodeStringEncoding` | Two bytes for each character, big-endian, with a byte order mark first |
| `NSUTFStringEncoding` | UTF-8 |
| `NSNonLossyASCIIStringEncoding` | ASCII, with `\uXXXX` for the other characters |

`stringWithFormat:` and `NSLog` use the `printf` conversions. `%@`
writes the `description` of an object.

The case methods and the character sets know the Latin-1 letters. For
other characters, they use approximate Unicode ranges.

## Property lists

`propertyList` reads the ASCII property list format of NEXTSTEP:

    {
        name = "A b";
        list = (1, two, <00ff>);
        sub = {k = v; };
    }

A word without quotes can contain letters, digits and the characters
`_$+/:.-`. A quoted string can contain the escapes `\n`, `\t`, `\"`,
`\\`, three octal digits and `\U` with four hexadecimal digits. The
parser ignores comments (`/* */` and `//`). If the text is not correct,
the parser raises `NSParseErrorException` with the line number.

`description` of an array or a dictionary makes text in the same format.
`propertyListFromStringsFileFormat` and
`descriptionInStringsFileFormat` use the format of `.strings` files:
`key = value;` lines without the braces.

## Paths

The path methods of `NSString` change only the text of a path. Only
`stringByResolvingSymlinksInPath` and
`completePathIntoString:caseSensitive:matchesIntoArray:filterTypes:`
read the file system. `NSHomeDirectory` uses `$HOME` first, then the
password file.

## NSLog

`NSLog` writes the date, the program name, the process ID and the
message to the standard error. It adds a new line if the message does
not end with one. It writes `?` for a character above 255.

## Dates and time zones

A date is a `double`: the number of seconds from the reference date, 1
January 2001 00:00:00 GMT. The calendar calculations use the
proleptic Gregorian calendar.

`NSCalendarDate` uses these conversions in `descriptionWithCalendarFormat:`
and in `dateWithString:calendarFormat:`:

| Conversion | Value |
|---|---|
| `%a`, `%A` | The name of the day of the week (3 letters, or full) |
| `%b`, `%B` | The name of the month (3 letters, or full) |
| `%c` | The same as `%X %x` |
| `%d`, `%m`, `%y`, `%Y` | The day (01-31), the month (01-12), the year in 2 digits, the full year |
| `%H`, `%I`, `%p` | The hour (00-23), the hour (01-12), `AM` or `PM` |
| `%M`, `%S` | The minute and the second (00-59) |
| `%j`, `%w` | The day of the year (001-366), the day of the week (0-6, Sunday is 0) |
| `%x`, `%X` | The same as `%m/%d/%y`, the same as `%H:%M:%S` |
| `%z`, `%Z` | The offset from GMT (`+HHMM`), the abbreviation of the time zone |
| `%%` | The character `%` |

The default format is `%Y-%m-%d %H:%M:%S %z`. When the parser reads
`%y`, the values 70 to 99 are the years 1970 to 1999, and the values 00
to 69 are the years 2000 to 2069. A space in the format agrees with
zero or more spaces in the text.

A time zone is one of these:

- A fixed offset from GMT (`timeZoneForSecondsFromGMT:`). It is also an
  `NSTimeZoneDetail`.
- A time zone from a file in tzfile(5) format. `timeZoneWithName:` reads
  the file `/etc/zoneinfo/NAME`, then `/usr/share/zoneinfo/NAME`. A
  name that starts with `/` is a full path. The SDK reads only the
  32-bit part of the file. After the last change in the file, the last
  detail stays in effect.
- The local time zone (`localTimeZone`). It sends each message to the
  current default time zone.

The first call of `defaultTimeZone` reads the file in `$TZFILE`, or the
zone that `$TZ` names, or `/etc/zoneinfo/localtime`. If there is no
file, the default time zone is GMT.

`abbreviationDictionary` has a small table of known abbreviations (for
example `GMT`, `CET`, `JST`, `EST` and `PST`).
`timeZoneWithAbbreviation:` uses the file of the region if the system
has it. Otherwise, it gives a fixed offset.

## Archives

`NSArchiver` writes a graph of objects to an `NSMutableData`.
`NSUnarchiver` reads it again. The archive format is the SDK's own
format. It is not compatible with the archives of NeXT's Foundation.
Refer to the comment at the start of `NSArchiver.m` for the format.

- An object that the graph contains two times is written one time. The
  second write is a reference.
- `encodeRootObject:` writes the graph in two passes. An object that
  only `encodeConditionalObject:` writes becomes `nil`. Outside
  `encodeRootObject:`, `encodeConditionalObject:` writes the object.
- A class cluster writes its public class. For example, an `NSString`
  is read as an `NSString` and an `NSMutableArray` as an
  `NSMutableArray`.
- `encodePropertyList:` writes the text of the property list.
- `NXWriteNSObject` writes the archive into a typed stream as a length
  and an array of bytes. `NXReadNSObject` reads it.
- `encodeNXObject:` and `decodeNXObject` write and read an object of the
  class `Object` with the typed stream functions.

## Notifications

`NSNotificationCenter` keeps a list of observations. It does not retain
the observers or the objects. You must remove an observer before you
release it. `postNotification:` sends the message to the observers in
the order in which they registered. If an observer removes an
observation while the center posts a notification, that observation
does not get the notification.

## Bundles

`NSBundle` uses `NXBundle` from libsys. It does not load code, because
the SDK makes only static programs. `bundleForClass:` returns the main
bundle. `localizedStringForKey:value:comment:table:` reads the table
`TABLE.strings` in the bundle (the language directories first) with
`propertyListFromStringsFileFormat`.

## Test

`examples/foundationtest.m` tests the objects, the pools, the strings,
the arrays, the dictionaries, the data, the numbers, the character
sets, the scanner, the exceptions, the property lists, the paths, the
dates, the time zones, the archives, the notifications and the bundles.
`tests/run-tests.sh` builds it and runs it on the 68k and on the i386.
