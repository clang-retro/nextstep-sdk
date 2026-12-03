# Application Kit functions

This document tells you about `libappkit.a`, the C functions of the
Application Kit of the SDK. It is a new implementation of a part of the
`appkit` API of NEXTSTEP 3.3. It does not contain code from NeXT.

The library does not have the Application Kit classes yet.

## Compile and link

The headers are in `appkit/`, as in NEXTSTEP 3.3. The drawing functions
use the Display PostScript client library, thus link with
`-lappkit -ldpsclient`:

    #include <appkit/graphics.h>

    clang --target=m68k-next-nextstep3 prog.c -lappkit -ldpsclient -o prog

## Contents

| Header | Contents |
|---|---|
| `graphics.h` | `NXRect`, the rectangle functions, the drawing functions, the bitmap functions, the window depths and the typed stream functions for points, sizes and rectangles |
| `color.h` | `NXColor`, the color conversions, the component functions, `NXSetColor`, `NXFindColorNamed` and the typed stream functions for colors |
| `chunk.h` | `NXChunk` and the chunk functions |
| `NXCType.h` | The character types and the case conversion of the NeXTSTEP character set, and `NXToAscii` |
| `errors.h` | The Application Kit error codes, the top-level error handler and the error reporters |
| `nextstd.h` | `MAX`, `MIN`, `ABS`, the `NX_MALLOC` macros, `NX_ASSERT` and `NXLogError` |
| `timer.h` | `NXBeginTimer` and `NXEndTimer` |
| `publicWraps.h` | `NXBeep`, `NXCountWindows`, `NXWindowList`, `NXSetGState`, `NXCopyCurrentGState` and the window number functions |

## Rectangles

A rectangle has an origin (the corner with the smallest coordinates)
and a size. A rectangle with a width or a height of 0 or less is empty.

- `NXPointInRect` includes the left and the lower edge. `NXMouseInRect`
  includes the upper edge (the largest y) when the view is not
  flipped.
- `NXIntersectionRect` and `NXUnionRect` put the result in the second
  rectangle. `NXIntersectionRect` returns `NULL` if the rectangles have
  no common area.
- `NXDivideRect` cuts a slice from one edge (`NX_XMIN`, `NX_YMIN`,
  `NX_XMAX` or `NX_YMAX`). The second rectangle gets the slice, and the
  first rectangle keeps the remainder.
- `NXContainRect` makes the first rectangle larger so that it contains
  the second one. It returns 1 if the first rectangle changes.

## Drawing

The drawing functions send PostScript language to the current context
(`DPSSetContext`). With a stream context, you get the PostScript
language as text. For example, `NXRectFill` sends
`X Y W H rectfill`, and `NXEraseRect` sends the same in `gsave`,
`1.0 setgray` and `grestore`.

- `NXDrawTiledRects` cuts a slice of the width 1.0 from each side in the
  list, and fills it with its gray. It fills only the part of the slice
  that is in the clip rectangle. It returns the remainder.
- `NXDrawButton`, `NXDrawWhiteBezel`, `NXDrawGrayBezel` and
  `NXDrawGroove` use `NXDrawTiledRects`. A button has white upper and
  left edges and black and dark gray lower and right edges. A bezel has
  dark gray and black upper and left edges and white lower and right
  edges. The interior is white (`NXDrawWhiteBezel`) or light gray.
- `NXDrawBitmap` sends `image` (one sample without alpha),
  `colorimage` or `alphaimage`, with the data as hexadecimal strings.
- `NXCopyBits` and `NXCopyBitmapFromGState` send `composite` with
  `NX_COPY`. `NXCopyBitmapFromGState` does not scale the image.
- `NXSetGState` and `NXCopyCurrentGState` use the user object of the
  graphics state.

There is no window server. Thus `NXReadPixel` returns black,
`NXSizeBitmap` gives zeros, `NXReadBitmap` sets the data to zero, and
`NXCountWindows` gives 0. `NXBeep` writes the bell character if the
standard error is a terminal.

## Window depths

A window depth is the color space times 256, plus the bits per sample.
`NX_DefaultDepth` is the same as `NX_TwoBitGrayDepth`.
`NXGetBestDepth` selects the smallest depth that has the components and
the bits per sample. It returns `NO` if no depth is sufficient.

## Colors

An `NXColor` holds a color in one model (gray, RGB, CMYK or HSB), with
an optional alpha value. The components have 16 bits. The functions
round the components to four decimal places.

- The conversion functions change between the models. The gray value
  of an RGB color is 0.3 R + 0.59 G + 0.11 B.
- A color without alpha (`NX_NOALPHA`) is opaque: `NXAlphaComponent`
  returns 1.0.
- `NXSetColor` sends `setgray`, `setrgbcolor`, `setcmykcolor` or
  `sethsbcolor`, then `setalpha`.
- `NXWriteColor` writes the six fields as an array of shorts. The
  format is not the same as NeXT's format.
- `NXFindColorNamed` knows only the color list `NeXT` (or a `NULL` list
  name), with these colors: `black`, `white`, `gray`, `lightGray`,
  `darkGray`, `red`, `green`, `blue`, `cyan`, `yellow`, `magenta`,
  `orange`, `purple`, `brown` and `clear`.
- `NXReadColorFromPasteboard` and `NXWriteColorToPasteboard` need the
  `Pasteboard` class. The library does not have them yet.

## Chunks

A chunk is a block of memory that starts with an `NXChunk`. The counts
`allocated` and `used` are in bytes and include the `NXChunk`.
`NXChunkGrow` makes the chunk larger when necessary and returns its new
address. `NXChunkCopy` copies the used bytes and keeps the `growby`
value of the destination.

## Character types

The `NX` character functions use the NeXTSTEP character set. The
characters 128 to 253 are accented letters and symbols. For example,
`NXIsUpper(0x81)` (A grave) is true, and `NXToLower(0x81)` is 0xd5
(a grave). `NXToAscii` returns ASCII text, for example `AE` for the AE
ligature and `(C)` for the copyright sign.

The tool `tools/gen-nxctype.py` makes the tables in
`libsys/lib/appkit/nxctypetab.c` from the Unicode character database of
Python. CI runs it with `--check`.

## Errors

- `NXRegisterErrorReporter` registers a procedure for a range of error
  codes. `NXReportError` calls the last registered procedure for the
  code. If there is no procedure, it writes the name of an Application
  Kit error, or the code, with `NXLogError`.
- `NXDefaultTopLevelErrorHandler` reports the error. It does not report
  `NX_abortModal` and `NX_abortPrinting`.
- `NXLogError` writes the program name, a colon and the message to the
  standard error.

## Timers

`NXBeginTimer` adds a timed entry. The entry puts an `NX_TIMER` event in
the event queue after `delay` seconds, then each `period` seconds. The
events come from `DPSGetEvent` and `DPSPeekEvent`. `NXEndTimer` removes
the entry.

## Test

`examples/appkittest.c` tests the rectangles, the colors, the typed
stream functions, the chunks, the character types, the errors, the
drawing functions and the timers. `tests/run-tests.sh` runs it on the
68k and the i386.
