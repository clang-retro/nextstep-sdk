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

The SDK does not supply these parts of the NEXTSTEP 3.3 Foundation
yet: `NSDate`, `NSCalendarDate`, `NSTimeZone`, `NSTimeZoneDetail`,
`NSCoder`, `NSArchiver`, `NSUnarchiver`, `NSNotification`,
`NSNotificationCenter`, `NSBundle`, `NXReadNSObject` and
`NXWriteNSObject`.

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

## Test

`examples/foundationtest.m` tests the objects, the pools, the strings,
the arrays, the dictionaries, the data, the numbers, the character
sets, the scanner, the exceptions, the property lists and the paths.
`tests/run-tests.sh` builds it and runs it on the 68k and on the i386.
