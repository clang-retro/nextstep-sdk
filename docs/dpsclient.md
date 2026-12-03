# Display PostScript client library

This document tells you about `libdpsclient.a`, the Display PostScript
client library of the SDK. It is a new implementation of the
`dpsclient` API of NEXTSTEP 3.3. It does not contain code from NeXT or
Adobe.

## Compile and link

The headers are in `dpsclient/`, as in NEXTSTEP 3.3. Link with
`-ldpsclient`:

    #include <dpsclient/dpsclient.h>
    #include <dpsclient/wraps.h>

    clang --target=m68k-next-nextstep3 prog.c -ldpsclient -o prog

## Contents

| Header | Contents |
|---|---|
| `dpsfriends.h` | The context record, the procedure table, binary object sequences, result tables, `DPSSetContext`, `DPSGetCurrentContext`, `DPSMapNames`, `DPSNameFromIndex` |
| `dpsclient.h` | The error codes, the text and error procedures, `DPSPrintf`, the chains, `DPSSynchronizeContext` and the macros that call the procedures of a context |
| `dpsNeXT.h` | The contexts, the event loop (`DPSGetEvent`, `DPSPeekEvent`, `DPSPostEvent`), the timed entries, the file descriptors, the ports, the trace functions, the user objects and the user paths |
| `event.h` | `NXEvent`, `NXPoint`, `NXSize`, the event types, the event masks and the flags |
| `psops.h`, `dpsops.h` | The wraps of the PostScript operators: `PSmoveto` uses the current context, `DPSmoveto` has a context parameter |
| `wraps.h`, `dpswraps.h` | The wraps of the NeXT window server operators (windows, cursors, compositing and events) |

## Contexts

A context gets PostScript language. This SDK has one kind of context:
the stream context.

- `DPSCreateStreamContext` makes a context that writes to an
  `NXStream`. With `dps_ascii`, the context writes text. With
  `dps_binObjSeq`, it writes binary object sequences. The
  `dps_encodedTokens` encoding gives text.
- `DPSCreateContext`, `DPSCreateContextWithTimeoutFromZone` and
  `DPSCreateNonsecureContext` connect to a window server. The SDK has no
  window server connection. These functions give `dps_err_cantConnect`
  to the error procedure and return `NULL`. If the error procedure is
  `NULL`, the error backstop gets the error. The default backstop is
  `DPSDefaultErrorProc`, which raises the error as an exception.

Use `DPSSetContext` to set the current context. The `PS` wraps use the
current context. If there is no current context, a `PS` wrap does
nothing.

### Example

    NXStream *st = NXOpenFile(1, NX_WRITEONLY);
    DPSContext ctxt = DPSCreateStreamContext(st, 0, dps_ascii, dps_strings, NULL);

    DPSSetContext(ctxt);
    PSnewpath();
    PSmoveto(10, 10);
    PSlineto(100, 50);
    PSstroke();
    DPSDestroyContext(ctxt);
    NXFlush(st);

The output is:

    newpath
    10.0 10.0 moveto
    100.0 50.0 lineto
    stroke

## Wraps

Each wrap makes one binary object sequence and sends it with the
`BinObjSeqWrite` procedure of the context. The sequence contains the
operands, the operator and, for each result, `TAG printobject`. The
names in the sequence are strings.

The tool `tools/gen-dpsclient.py` makes the wraps from the operator list
`tools/dpsops.txt`. The list gives the C parameters of each operator and
the PostScript language that the wrap sends. Do not edit the files that
the tool makes. Edit the list and run the tool again:

    tools/gen-dpsclient.py

CI runs `tools/gen-dpsclient.py --check`. This command fails if a file
is not the same as the output of the tool.

### Results

A stream context has no interpreter, thus it cannot get results. Its
`AwaitReturnValues` procedure sets each result to zero. A string result
becomes an empty string.

## Text conversion

A text stream context changes each binary object sequence to text. It
writes the top-level objects on one line, with one space between two
objects.

| Object | Text |
|---|---|
| Integer | `12` |
| Real | `12.0`, `0.25`, `1e+10` |
| Boolean | `true`, `false` |
| Executable name | `moveto` |
| Literal name | `/Helvetica` |
| Immediately evaluated name | `//name` |
| String | `(text)`, with `\(`, `\)`, `\\`, `\n` and `\ooo` escapes |
| Literal array | `[ 1 2 ]` |
| Executable array | `{ 1 2 add }` |
| Mark, null | `mark`, `null` |

A sequence can arrive in more than one part. For example, code from
pswrap sends the header and the top-level objects with `DPSBinObjSeqWrite`,
then the array elements with `DPSWriteTypedObjectArray` and the
characters with `DPSWriteStringChars`. The context keeps the parts until
it has the full length that the header gives. Then it writes the text.

A name object with the length 0 has a user name index. The context
writes the name that `DPSMapNames` gave to the index. A name object with
the length `DPSSYSNAME` has a system name index. The library knows only
the system names of `DPSUserPathAction`: `def`, `put`, `uappend`,
`ufill`, `ueofill`, `ustroke`, `ustrokepath`, `inufill`, `inueofill` and
`inustroke`. A sequence with another system name index is not correct,
and the context gives `dps_err_resultTypeCheck` to the error procedure.

`DPSWriteNumString` writes an encoded number string. In text, it is a
hexadecimal string, for example `<95200002 0001ffff>` (without the
space).

## User names and user objects

- `DPSMapNames` gives an index to each new user name. The first index
  is 1. If the context uses `dps_indexed`, the function also sends
  `INDEX /NAME defineusername`.
- `DPSDefineUserObject(0)` selects the next free user object index. The
  function sends `INDEX exch defineuserobject` and returns the index.
- `DPSUndefineUserObject` sends `INDEX undefineuserobject`.

## User paths

`DPSDoUserPath` and `DPSDoUserPathWithMatrix` send a user path as an
executable array. Then they send the matrix, if there is one, and the
operator of the action. For example:

    { 0.0 0.0 10.0 20.0 setbbox 0.0 0.0 moveto 10.0 20.0 lineto } ustroke

- If the first operator is `dps_ucache`, `ucache` is first in the array.
- If the operators do not include `dps_setbbox`, the function puts the
  four numbers of `bbox` and `setbbox` before the path.
- Real numbers (`dps_float`) and fixed-point numbers with a fraction
  become reals. Integers (`dps_long` or `dps_short` with no fraction)
  stay integers.
- If the library does not know the system name of the action, it sends
  only the path and the matrix.

## Event loop

`DPSGetEvent` and `DPSPeekEvent` look for the first event in the queue
that agrees with the mask and the context. `DPS_ALLCONTEXTS` and `NULL`
agree with all contexts. `DPSPostEvent` puts an event in the queue. The
queue holds 128 events. If the queue is full, `DPSPostEvent` returns -1.

While the functions wait, they call:

- the timed entries (`DPSAddTimedEntry`) that are due,
- the procedures of the file descriptors (`DPSAddFD`) that have data,
- the procedures of the ports (`DPSAddPort`) and of the notify port
  (`DPSAddNotifyPortProc`) that have a message.

They call only the entries with a priority of the threshold or more.
The loop waits on the file descriptors with `select`. If ports are
registered, the loop examines the ports after each wait of a maximum of
10 milliseconds.

There is no window server, thus no events come from a context. The
event filter of `DPSSetEventFunc` is kept, but the library does not
call it.

## Other functions

- `DPSChainContext` puts a context and its chain after the parent
  context. Each context on the chain gets a copy of all the output of
  the parent.
- `DPSTraceContext` chains a text stream context that writes to the
  standard error. `DPSTraceEvents` writes each event that
  `DPSGetEvent` or `DPSPeekEvent` returns to the standard error.
- `DPSSynchronizeContext` makes each wrap call `DPSWaitContext`.
- `DPSAsynchronousWaitContext` waits for the context and then calls the
  procedure immediately.
- `DPSPrintError` and `DPSPrintErrorToStream` write an error sequence as
  `%%[ Error: NAME; OffendingCommand: COMMAND ]%%`.
- `DPSSendTaggedMsg` and `DPSSendPort` return -1. `DPSSendEOF` flushes
  the context.
- `DPSSetTracking`, `DPSSetDeadKeysEnabled` and
  `DPSStartWaitCursorTimer` keep their values but have no other effect.

## Test

`examples/dpstest.c` tests the wraps, the text conversion, the user
paths, the user names, the chains, the binary contexts, the errors and
the event loop. `tests/run-tests.sh` runs it on the 68k and the i386.
