# Application Kit

This document tells you about `libappkit.a`, the Application Kit of the
SDK. It is a new implementation of a part of the `appkit` API of
NEXTSTEP 3.3. It does not contain code from NeXT.

The library has the C functions and the core classes: `Responder`,
`View`, `Window`, `Panel`, `Application`, `Pasteboard` and `NXCursor`.
It does not have the other classes yet (for example the controls, the
text, the menus and the images). The C functions that need one of these
classes (for example `NXGetAlertPanel`) come with the class.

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
| `color.h` | `NXColor`, the color conversions, the component functions, `NXSetColor`, `NXFindColorNamed`, the typed stream functions for colors and the pasteboard functions for colors |
| `chunk.h` | `NXChunk` and the chunk functions |
| `NXCType.h` | The character types and the case conversion of the NeXTSTEP character set, and `NXToAscii` |
| `errors.h` | The Application Kit error codes, the top-level error handler and the error reporters |
| `nextstd.h` | `MAX`, `MIN`, `ABS`, the `NX_MALLOC` macros, `NX_ASSERT` and `NXLogError` |
| `timer.h` | `NXBeginTimer` and `NXEndTimer` |
| `publicWraps.h` | `NXBeep`, `NXCountWindows`, `NXWindowList`, `NXSetGState`, `NXCopyCurrentGState` and the window number functions |
| `Responder.h` | The `Responder` class |
| `screens.h` | `NXScreen` |
| `Window.h` | The `Window` class |
| `NXCursor.h` | The `NXCursor` class, `NXArrow` and `NXIBeam` |
| `Application.h` | The `Application` class, `NXApp`, `NXProcessID`, the named objects, `NXUserAborted`, `NXHomeDirectory`, `NXUserName`, `NXGetWindowServerMemory` and `NXGetOrPeekEvent` |
| `Pasteboard.h` | The `Pasteboard` class, the pasteboard types, the pasteboard names, and the file type functions |
| `workspaceRequest.h` | The file types of the Workspace Manager |
| `NXSelection.h`, `NXDataLink.h` | `NXSelectionPboardType`, `NXDataLinkPboardType` and `NXDataLinkFilenameExtension` |
| `NXDataLinkManager.h` | `NXFrameLinkRect` and `NXLinkFrameThickness` |
| `View.h` | The `View` class, `NXDrawingStatus` and `NXScreenDump` |
| `SavePanel.h` | `NXCompleteFilename` and `NXExpandFilename` |
| `PageLayout.h` | `NXFindPaperSize` |
| `Panel.h` | The `Panel` class, `NXRunAlertPanel` and `NXRunLocalizedAlertPanel` |
| `Listener.h` | The remote message format, `NXPortFromName`, `NXPortNameLookup`, `NXCopyInputData`, `NXCopyOutputData`, `NXRemoteMethodFromSel`, `NXResponsibleDelegate` and the Services menu functions |
| `Text.h` | `NXFSM`, the word tables, `NXReadWordTable`, `NXWriteWordTable`, `NXFieldFilter`, `NXEditorFilter`, `NXOrderStrings` and `NXDefaultStringOrderTable` |
| `tiff.h` | `NXGetTIFFInfo`, `NXReadTIFF` and `NXWriteTIFF` |

The other class headers (for example `Text.h`) have only the C part
now. Their classes come in a later release.

## Core classes

There is no window server. The classes do these things in its place:

- The windows are in the memory of the program. A window number is a
  counter that starts at 1. The application keeps a list of the windows,
  from front to back. There is one screen of 1120 by 832 points, with
  the depth `NX_TwoBitGrayDepth`.
- The drawing goes to the current Display PostScript context. If there
  is no current context, a view does not draw. To examine the drawing,
  use a stream context (`DPSCreateStreamContext`) and make it the
  current context before you send `new` to `Application`.
- The window base coordinates are the content rectangle of the window.
  `lockFocus` sends `gsave`, a `rectclip` of the frame and a `concat` of
  the transform of the view. `unlockFocus` sends `grestore`.
- `display` of a window fills the content rectangle with the background
  color, draws the views and flushes the context. A window draws when
  it first comes on the screen.
- The events come from the event queue of the client library. Use
  `DPSPostEvent` to put an event in the queue. Set the `ctxt` field of
  the event to the context of the application.

The application object works as in NEXTSTEP:

- `run` sends `appWillInit:` and `appDidInit:` to the delegate one time.
  Then it gets the events and sends them with `sendEvent:` until
  `stop:`.
- `sendEvent:` sends the key events to the key window. A Command key
  event goes first to `commandKey:` of the key window, then to the main
  menu. Command-period sets the abort flag (`NXUserAborted`) and aborts
  a modal loop. The other window events go to the window that has the
  window number of the event.
- `runModalFor:` sends the events only to the modal window and to the
  panels that have `worksWhenModal`. It returns the code of
  `stopModal:`, `NX_RUNSTOPPED` for `stopModal`, or `NX_RUNABORTED` for
  `abortModal`. A timed entry can stop a loop: `stop:` and `stopModal:`
  put a null event in the queue, so that the loop sees the stop.
- An action with a nil target goes to the first object that responds
  in this order: the responder chain of the key window, the key window,
  its delegate, the same for the main window, the application and its
  delegate.
- `perform:with:afterDelay:cancelPrevious:` uses a timed entry. The
  message goes when the event loop runs.
- `terminate:` calls `exit`, unless `appWillTerminate:` of the delegate
  returns nil.
- The SDK cannot read NeXT interface files. The `loadNibFile:` and
  `loadNibSection:` methods return nil.

A window is not freed when it closes. Use `setFreeWhenClosed:` to change
this. A panel hides when the application is not active. Escape and
Return click the views with the tags `NX_CANCELTAG` and `NX_OKTAG` (they
must respond to `performClick:`).

There is no pasteboard server. A pasteboard is shared only in the
program. Each name has one `Pasteboard` object, thus `free` does not
free it. Use `freeGlobally` to free a pasteboard and its data. The owner
can write the data of a type when the type is first read
(`pasteboard:provideData:`). `readType:data:length:` gives a copy of
the data. Release it with `deallocatePasteboardData:length:`. There are
no filters: `typesFilterableTo:` gives only the type itself.
`NXWriteColorToPasteboard` writes a typed stream with the color.

`NXCursor` keeps a stack of cursors. `set` records the current cursor,
and nothing shows on a screen. `NXArrow` and `NXIBeam` exist after the
first message to `NXCursor`. `Application` sends this message.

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

## Pasteboard types

The standard pasteboard types have the values of NEXTSTEP 3.3, for
example `NXAsciiPboardType` is `"NeXT plain ascii pasteboard type"`.
`NXCreateFilenamePboardType("tiff")` returns the unique string
`"NXTypedFilenamePboardType:tiff"`, and
`NXCreateFileContentsPboardType` uses the prefix
`"NXTypedFileContentsPboardType:"`. `NXGetFileType` removes the prefix.
`NXGetFileTypes` returns a list from `malloc` with no duplicates. Free
the list with `free`.

The file types of `workspaceRequest.h` are `""` (plain file), `"\"\""`
(directory), `"app"`, `"'/'"` (file system) and `"'SH'"` (shell command).

## Application functions

- `NXNameObject` gives a name to an object for an owner. A name can
  have one object for each owner. `NXGetNamedObject` with a `nil` owner
  finds the name for each owner. `NXNameObject` and `NXUnnameObject`
  return 0 on success and -1 on failure.
- `NXHomeDirectory` and `NXUserName` use the password file. If the
  password file does not have the user, they use `HOME` and `USER`.
- `NXUserAborted` returns the abort flag. The event loop of the
  `Application` class sets the flag (in a later release).
- `NXGetWindowServerMemory` returns -1 and sets the values to 0,
  because there is no window server.
- `NXGetOrPeekEvent` calls `DPSGetEvent` or `DPSPeekEvent`. It returns
  the event record, or `NULL` if there is no event. With a `NULL`
  record, it uses a static record.

## File names and paper

- `NXCompleteFilename` reads the directory of the path and finds the
  files that start with the last component. It returns the number of
  files. The path gets the longest common prefix. If one file matches
  and it is a directory, the path gets a `/` at the end. If the result
  is too long for the buffer, the path does not change.
- `NXExpandFilename` changes `~` to `HOME` (or the home directory in
  the password file) and `~user` to the home directory of the user.
- `NXFindPaperSize` knows `Letter`, `LetterSmall`, `Legal`, `Tabloid`,
  `Ledger`, `Statement`, `Executive`, `Folio`, `Quarto`, `10x14`, `A3`,
  `A4`, `A4Small`, `A5`, `B4`, `B5` and `Envelope`. The case of the name
  is not important.

## Alert panels

There is no window server, thus an alert panel uses the terminal.
`NXRunAlertPanel` writes the title and the message to the standard
error. If the standard input is a terminal and the panel has more than
one button, it shows the buttons with numbers. The user types a number,
or pushes Return for the default button. If the standard input is not a
terminal, the function returns `NX_ALERTDEFAULT`.
`NXRunLocalizedAlertPanel` first looks up each string in the string
table of the main bundle.

`NXGetAlertPanel` and `NXFreeAlertPanel` need the `Panel` class. The
library does not have them yet.

## Remote messages and services

- `NXPortFromName` asks the network name server
  (`netname_look_up` on `name_server_port`). `NXPortNameLookup` is the
  same, because the Workspace Manager cannot start a program here.
- `NXCopyInputData` and `NXCopyOutputData` copy a byte-array parameter
  of the current message of the `Listener` or `Speaker` class (in a
  later release). They return `NULL` now.
- `NXResponsibleDelegate` returns the delegate of the object if the
  delegate responds to the selector, then the object if it responds,
  else `nil`.
- `NXSetServicesMenuItemEnabled` and `NXIsServicesMenuItemEnabled` keep
  the disabled items in memory. `NXPerformService` returns `NO`,
  because there is no pasteboard server.
- The port names of the Workspace Manager (`NX_WORKSPACEREQUEST` and
  `NX_WORKSPACEREPLY`) are `"NXWorkspace"` and `"NXWorkspaceReply"`.

## Link outlines

`NXFrameLinkRect` draws a frame of the width `NXLinkFrameThickness()`
(2.0) immediately outside the rectangle. A destination link has a dark gray
solid frame. A source link has a black dashed frame.

## Character filters

`NXFieldFilter` changes Return to `NX_RETURN`, Tab to `NX_TAB`,
Shift-Tab to `NX_BACKTAB`, and the arrow keys (in the symbol character
set) to `NX_LEFT`, `NX_RIGHT`, `NX_UP` and `NX_DOWN`. It changes other
control characters and the keys with Command to 0. It keeps Backspace
and Delete. `NXEditorFilter` keeps Return, Tab and Shift-Tab.

## String order

An `NXStringOrderTable` gives a primary rank and a secondary rank to
each character, with case and with no case. `NXOrderStrings` first
compares the primary ranks. If they are the same, it compares the
secondary ranks. A shorter string comes first.

The default table puts control characters first, then spaces, symbols,
digits and letters. An accented letter has the primary rank of its
letter, and comes after it in the secondary rank. With case, an
uppercase letter comes before its lowercase letter.
`tools/gen-nxctype.py` makes the table.

## Word tables

A word table is a state machine (`NXFSM`). A state is an array of
transitions, one for each character category. A transition with a
`NULL` `next` ends the word: `delta` gives the characters to put back,
and `token` tells if the word is a newline (< 0), text (0) or spaces
(> 0).

| Table | Categories | Words |
|---|---|---|
| `NXEnglishBreakTable` | 6 | Text, spaces or a newline. A word ends after a hyphen or a dash. |
| `NXEnglishNoBreakTable` | 6 | The same, but a hyphen does not end a word. |
| `NXEnglishClickTable` | 6 | Letters and digits, with an apostrophe in the word (`don't`). Each symbol is a word. |
| `NXCBreakTable` | 4 | All the characters up to a space. |
| `NXCClickTable` | 4 | An identifier (letters, digits and `_`). Each symbol is a word. |

The English categories are 0 space, 1 newline, 2 letter or digit, 3
hyphen or dash, 4 other symbol and 5 apostrophe. The C categories are 0
space, 1 newline, 2 identifier character and 3 other symbol. The smart
tables are strings of the characters that are equal to a space for
smart cut and paste.

`NXWriteWordTable` writes the tables in this format (big-endian
numbers). The format is not the same as NeXT's format.

| Item | Size |
|---|---|
| `NXWT` | 4 bytes |
| Version (1), character wrap (0 or 1), two zero bytes | 4 bytes |
| Left smart table: length, then the characters | 4 bytes + length |
| Right smart table: length, then the characters | 4 bytes + length |
| Categories | 256 bytes |
| Break table: count, then for each entry the index of `next` (-1 for `NULL`), then `delta` and `token` | 4 + 8 x count bytes |
| Click table: the same | 4 + 8 x count bytes |

`NXReadWordTable` raises `NX_wordTablesRead` if the data is not
correct. `NXWriteWordTable` raises `NX_wordTablesWrite` if a table is
`NULL`.

## TIFF

`NXGetTIFFInfo` and `NXReadTIFF` read the stream from its current
position to the end. They know big-endian and little-endian files, 1,
2, 4 and 8 bits per sample, 1 to 5 samples per pixel, meshed and planar
data, and the compressions none, PackBits and LZW (with the horizontal
predictor for 8-bit samples). Other files give an error in
`info->error`. The photometric interpretation changes to
`photoInterp`:

| TIFF value | `photoInterp` |
|---|---|
| 0 (0 is white) | 0 |
| 1 (0 is black) | `NX_MONOTONICMASK` |
| 2 (RGB) | `NX_COLORMASK` + `NX_MONOTONICMASK` |
| 5 (CMYK) | `NX_COLORMASK` |

An image with extra samples, two samples of gray or four samples of RGB
also gets `NX_ALPHAMASK`. `NXReadTIFF` returns the pixels with each row
on a byte boundary. Planar data has one plane after the other.

`NXWriteTIFF` writes a big-endian file with no compression. It has one
strip for each plane.

## Test

`examples/appkittest.c` tests the rectangles, the colors, the typed
stream functions, the chunks, the character types, the errors, the
drawing functions and the timers. `examples/appservtest.m` tests the
functions of the other headers. `examples/appclasstest.m` tests the
core classes: the events, the modal loops, the actions, the drawing,
the pasteboards and the cursors. `tests/run-tests.sh` runs the three
tests on the 68k and the i386.
