/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Ranges of items in strings, arrays and data. */
#ifndef _FOUNDATION_NSRANGE_H_
#define _FOUNDATION_NSRANGE_H_

#import <foundation/NSObject.h>

@class NSString;

typedef struct _NSRange {
    unsigned int location;
    unsigned int length;
} NSRange;

/* Return the index after the last item of range. */
static inline unsigned
NSMaxRange(NSRange range)
{
    return range.location + range.length;
}

/* Return YES if location is in range. */
static inline BOOL
NSLocationInRange(unsigned location, NSRange range)
{
    return location >= range.location && location < NSMaxRange(range);
}

#ifdef __cplusplus
extern "C" {
#endif
NSRange NSUnionRange(NSRange range1, NSRange range2);
NSRange NSIntersectionRange(NSRange range1, NSRange range2);
NSString *NSStringFromRange(NSRange range);
#ifdef __cplusplus
}
#endif

#endif /* _FOUNDATION_NSRANGE_H_ */
