/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Made by tools/gen-dpsclient.py from tools/dpsops.txt. Do not edit. */
/* The PS wraps for the current context. */
#ifndef PSOPS_H
#define PSOPS_H

#include <dpsclient/dpsclient.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Sends "colorimage". */
extern void PScolorimage(void);

/* Sends "currentblackgeneration". */
extern void PScurrentblackgeneration(void);

/* Sends "currentcmykcolor" and gets c, m, y and k. */
extern void PScurrentcmykcolor(float *c, float *m, float *y, float *k);

/* Sends "currentcolorscreen". */
extern void PScurrentcolorscreen(void);

/* Sends "currentcolortransfer". */
extern void PScurrentcolortransfer(void);

/* Sends "currentundercolorremoval". */
extern void PScurrentundercolorremoval(void);

/* Sends "setblackgeneration". */
extern void PSsetblackgeneration(void);

/* Sends "c m y k setcmykcolor". */
extern void PSsetcmykcolor(float c, float m, float y, float k);

/* Sends "setcolorscreen". */
extern void PSsetcolorscreen(void);

/* Sends "setcolortransfer". */
extern void PSsetcolortransfer(void);

/* Sends "setundercolorremoval". */
extern void PSsetundercolorremoval(void);

/* Sends "eq". */
extern void PSeq(void);

/* Sends "exit". */
extern void PSexit(void);

/* Sends "false". */
extern void PSfalse(void);

/* Sends "for". */
extern void PSfor(void);

/* Sends "forall". */
extern void PSforall(void);

/* Sends "ge". */
extern void PSge(void);

/* Sends "gt". */
extern void PSgt(void);

/* Sends "if". */
extern void PSif(void);

/* Sends "ifelse". */
extern void PSifelse(void);

/* Sends "le". */
extern void PSle(void);

/* Sends "loop". */
extern void PSloop(void);

/* Sends "lt". */
extern void PSlt(void);

/* Sends "ne". */
extern void PSne(void);

/* Sends "not". */
extern void PSnot(void);

/* Sends "or". */
extern void PSor(void);

/* Sends "repeat". */
extern void PSrepeat(void);

/* Sends "stop". */
extern void PSstop(void);

/* Sends "stopped". */
extern void PSstopped(void);

/* Sends "true". */
extern void PStrue(void);

/* Sends "condition". */
extern void PScondition(void);

/* Sends "currentcontext" and gets cid. */
extern void PScurrentcontext(int *cid);

/* Sends "currentobjectformat" and gets code. */
extern void PScurrentobjectformat(int *code);

/* Sends "i username defineusername". */
extern void PSdefineusername(int i, const char *username);

/* Sends "defineuserobject". */
extern void PSdefineuserobject(void);

/* Sends "detach". */
extern void PSdetach(void);

/* Sends "index execuserobject". */
extern void PSexecuserobject(int index);

/* Sends "fork". */
extern void PSfork(void);

/* Sends "join". */
extern void PSjoin(void);

/* Sends "lock". */
extern void PSlock(void);

/* Sends "monitor". */
extern void PSmonitor(void);

/* Sends "notify". */
extern void PSnotify(void);

/* Sends "code setobjectformat". */
extern void PSsetobjectformat(int code);

/* Sends "i setvmthreshold". */
extern void PSsetvmthreshold(int i);

/* Sends "index undefineuserobject". */
extern void PSundefineuserobject(int index);

/* Sends "userobject". */
extern void PSuserobject(void);

/* Sends "wait". */
extern void PSwait(void);

/* Sends "yield". */
extern void PSyield(void);

/* Sends "aload". */
extern void PSaload(void);

/* Sends "anchorsearch" and gets truth. */
extern void PSanchorsearch(int *truth);

/* Sends "len array". */
extern void PSarray(int len);

/* Sends "astore". */
extern void PSastore(void);

/* Sends "begin". */
extern void PSbegin(void);

/* Sends "clear". */
extern void PSclear(void);

/* Sends "cleartomark". */
extern void PScleartomark(void);

/* Sends "n copy". */
extern void PScopy(int n);

/* Sends "count" and gets n. */
extern void PScount(int *n);

/* Sends "counttomark" and gets n. */
extern void PScounttomark(int *n);

/* Sends "cvi". */
extern void PScvi(void);

/* Sends "cvlit". */
extern void PScvlit(void);

/* Sends "cvn". */
extern void PScvn(void);

/* Sends "cvr". */
extern void PScvr(void);

/* Sends "cvrs". */
extern void PScvrs(void);

/* Sends "cvs". */
extern void PScvs(void);

/* Sends "cvx". */
extern void PScvx(void);

/* Sends "def". */
extern void PSdef(void);

/* Sends "len dict". */
extern void PSdict(int len);

/* Sends "dictstack". */
extern void PSdictstack(void);

/* Sends "dup". */
extern void PSdup(void);

/* Sends "end". */
extern void PSend(void);

/* Sends "exch". */
extern void PSexch(void);

/* Sends "execstack". */
extern void PSexecstack(void);

/* Sends "executeonly". */
extern void PSexecuteonly(void);

/* Sends "get". */
extern void PSget(void);

/* Sends "getinterval". */
extern void PSgetinterval(void);

/* Sends "i index". */
extern void PSindex(int i);

/* Sends "known" and gets b. */
extern void PSknown(int *b);

/* Sends "length" and gets len. */
extern void PSlength(int *len);

/* Sends "load". */
extern void PSload(void);

/* Sends "mark". */
extern void PSmark(void);

/* Sends "matrix". */
extern void PSmatrix(void);

/* Sends "maxlength" and gets len. */
extern void PSmaxlength(int *len);

/* Sends "noaccess". */
extern void PSnoaccess(void);

/* Sends "null". */
extern void PSnull(void);

/* Sends "packedarray". */
extern void PSpackedarray(void);

/* Sends "pop". */
extern void PSpop(void);

/* Sends "put". */
extern void PSput(void);

/* Sends "putinterval". */
extern void PSputinterval(void);

/* Sends "rcheck" and gets b. */
extern void PSrcheck(int *b);

/* Sends "readonly". */
extern void PSreadonly(void);

/* Sends "n j roll". */
extern void PSroll(int n, int j);

/* Sends "scheck" and gets b. */
extern void PSscheck(int *b);

/* Sends "search" and gets b. */
extern void PSsearch(int *b);

/* Sends "shareddict". */
extern void PSshareddict(void);

/* Sends "statusdict". */
extern void PSstatusdict(void);

/* Sends "store". */
extern void PSstore(void);

/* Sends "len string". */
extern void PSstring(int len);

/* Sends "s stringwidth" and gets xp and yp. */
extern void PSstringwidth(const char *s, float *xp, float *yp);

/* Sends "systemdict". */
extern void PSsystemdict(void);

/* Sends "userdict". */
extern void PSuserdict(void);

/* Sends "wcheck" and gets b. */
extern void PSwcheck(int *b);

/* Sends "where" and gets b. */
extern void PSwhere(int *b);

/* Sends "xcheck" and gets b. */
extern void PSxcheck(int *b);

/* Sends "FontDirectory". */
extern void PSFontDirectory(void);

/* Sends "ISOLatin1Encoding". */
extern void PSISOLatin1Encoding(void);

/* Sends "SharedFontDirectory". */
extern void PSSharedFontDirectory(void);

/* Sends "StandardEncoding". */
extern void PSStandardEncoding(void);

/* Sends "cachestatus" and gets bsize, bmax and msize. */
extern void PScachestatus(int *bsize, int *bmax, int *msize);

/* Sends "currentcacheparams". */
extern void PScurrentcacheparams(void);

/* Sends "currentfont". */
extern void PScurrentfont(void);

/* Sends "definefont". */
extern void PSdefinefont(void);

/* Sends "name findfont". */
extern void PSfindfont(const char *name);

/* Sends "makefont". */
extern void PSmakefont(void);

/* Sends "size scalefont". */
extern void PSscalefont(float size);

/* Sends "name scale selectfont". */
extern void PSselectfont(const char *name, float scale);

/* Sends "wx wy llx lly urx ury setcachedevice". */
extern void PSsetcachedevice(float wx, float wy, float llx, float lly, float urx, float ury);

/* Sends "n setcachelimit". */
extern void PSsetcachelimit(float n);

/* Sends "setcacheparams". */
extern void PSsetcacheparams(void);

/* Sends "wx wy setcharwidth". */
extern void PSsetcharwidth(float wx, float wy);

/* Sends "f setfont". */
extern void PSsetfont(int f);

/* Sends "name undefinefont". */
extern void PSundefinefont(const char *name);

/* Sends "m concat". */
extern void PSconcat(const float m[]);

/* Sends "currentdash". */
extern void PScurrentdash(void);

/* Sends "currentflat" and gets flatness. */
extern void PScurrentflat(float *flatness);

/* Sends "currentgray" and gets gray. */
extern void PScurrentgray(float *gray);

/* Sends "gst currentgstate". */
extern void PScurrentgstate(int gst);

/* Sends "currenthalftone". */
extern void PScurrenthalftone(void);

/* Sends "currenthalftonephase" and gets x and y. */
extern void PScurrenthalftonephase(float *x, float *y);

/* Sends "currenthsbcolor" and gets h, s and b. */
extern void PScurrenthsbcolor(float *h, float *s, float *b);

/* Sends "currentlinecap" and gets linecap. */
extern void PScurrentlinecap(int *linecap);

/* Sends "currentlinejoin" and gets linejoin. */
extern void PScurrentlinejoin(int *linejoin);

/* Sends "currentlinewidth" and gets width. */
extern void PScurrentlinewidth(float *width);

/* Sends "currentmatrix". */
extern void PScurrentmatrix(void);

/* Sends "currentmiterlimit" and gets limit. */
extern void PScurrentmiterlimit(float *limit);

/* Sends "currentpoint" and gets x and y. */
extern void PScurrentpoint(float *x, float *y);

/* Sends "currentrgbcolor" and gets r, g and b. */
extern void PScurrentrgbcolor(float *r, float *g, float *b);

/* Sends "currentscreen". */
extern void PScurrentscreen(void);

/* Sends "currentstrokeadjust" and gets b. */
extern void PScurrentstrokeadjust(int *b);

/* Sends "currenttransfer". */
extern void PScurrenttransfer(void);

/* Sends "defaultmatrix". */
extern void PSdefaultmatrix(void);

/* Sends "grestore". */
extern void PSgrestore(void);

/* Sends "grestoreall". */
extern void PSgrestoreall(void);

/* Sends "gsave". */
extern void PSgsave(void);

/* Sends "gstate". */
extern void PSgstate(void);

/* Sends "initgraphics". */
extern void PSinitgraphics(void);

/* Sends "initmatrix". */
extern void PSinitmatrix(void);

/* Sends "angle rotate". */
extern void PSrotate(float angle);

/* Sends "x y scale". */
extern void PSscale(float x, float y);

/* Sends "pat offset setdash". */
extern void PSsetdash(const float pat[], int size, float offset);

/* Sends "flatness setflat". */
extern void PSsetflat(float flatness);

/* Sends "gray setgray". */
extern void PSsetgray(float gray);

/* Sends "gst setgstate". */
extern void PSsetgstate(int gst);

/* Sends "sethalftone". */
extern void PSsethalftone(void);

/* Sends "x y sethalftonephase". */
extern void PSsethalftonephase(float x, float y);

/* Sends "h s b sethsbcolor". */
extern void PSsethsbcolor(float h, float s, float b);

/* Sends "linecap setlinecap". */
extern void PSsetlinecap(int linecap);

/* Sends "linejoin setlinejoin". */
extern void PSsetlinejoin(int linejoin);

/* Sends "width setlinewidth". */
extern void PSsetlinewidth(float width);

/* Sends "setmatrix". */
extern void PSsetmatrix(void);

/* Sends "limit setmiterlimit". */
extern void PSsetmiterlimit(float limit);

/* Sends "r g b setrgbcolor". */
extern void PSsetrgbcolor(float r, float g, float b);

/* Sends "setscreen". */
extern void PSsetscreen(void);

/* Sends "b setstrokeadjust". */
extern void PSsetstrokeadjust(int b);

/* Sends "settransfer". */
extern void PSsettransfer(void);

/* Sends "x y translate". */
extern void PStranslate(float x, float y);

/* Sends "equals". */
extern void PSequals(void);

/* Sends "equalsequals". */
extern void PSequalsequals(void);

/* Sends "bytesavailable" and gets n. */
extern void PSbytesavailable(int *n);

/* Sends "closefile". */
extern void PSclosefile(void);

/* Sends "currentfile". */
extern void PScurrentfile(void);

/* Sends "filename deletefile". */
extern void PSdeletefile(const char *filename);

/* Sends "b echo". */
extern void PSecho(int b);

/* Sends "name access file". */
extern void PSfile(const char *name, const char *access);

/* Sends "filenameforall". */
extern void PSfilenameforall(void);

/* Sends "fileposition" and gets pos. */
extern void PSfileposition(int *pos);

/* Sends "flush". */
extern void PSflush(void);

/* Sends "flushfile". */
extern void PSflushfile(void);

/* Sends "print". */
extern void PSprint(void);

/* Sends "tag printobject". */
extern void PSprintobject(int tag);

/* Sends "pstack". */
extern void PSpstack(void);

/* Sends "read" and gets b. */
extern void PSread(int *b);

/* Sends "readhexstring" and gets b. */
extern void PSreadhexstring(int *b);

/* Sends "readline" and gets b. */
extern void PSreadline(int *b);

/* Sends "readstring" and gets b. */
extern void PSreadstring(int *b);

/* Sends "old new renamefile". */
extern void PSrenamefile(const char *old, const char *new);

/* Sends "resetfile". */
extern void PSresetfile(void);

/* Sends "pos setfileposition". */
extern void PSsetfileposition(int pos);

/* Sends "stack". */
extern void PSstack(void);

/* Sends "status" and gets b. */
extern void PSstatus(int *b);

/* Sends "token" and gets b. */
extern void PStoken(int *b);

/* Sends "write". */
extern void PSwrite(void);

/* Sends "writehexstring". */
extern void PSwritehexstring(void);

/* Sends "tag writeobject". */
extern void PSwriteobject(int tag);

/* Sends "writestring". */
extern void PSwritestring(void);

/* Sends "abs". */
extern void PSabs(void);

/* Sends "add". */
extern void PSadd(void);

/* Sends "and". */
extern void PSand(void);

/* Sends "atan". */
extern void PSatan(void);

/* Sends "shift bitshift". */
extern void PSbitshift(int shift);

/* Sends "ceiling". */
extern void PSceiling(void);

/* Sends "cos". */
extern void PScos(void);

/* Sends "div". */
extern void PSdiv(void);

/* Sends "exp". */
extern void PSexp(void);

/* Sends "floor". */
extern void PSfloor(void);

/* Sends "idiv". */
extern void PSidiv(void);

/* Sends "ln". */
extern void PSln(void);

/* Sends "log". */
extern void PSlog(void);

/* Sends "mod". */
extern void PSmod(void);

/* Sends "mul". */
extern void PSmul(void);

/* Sends "neg". */
extern void PSneg(void);

/* Sends "round". */
extern void PSround(void);

/* Sends "sin". */
extern void PSsin(void);

/* Sends "sqrt". */
extern void PSsqrt(void);

/* Sends "sub". */
extern void PSsub(void);

/* Sends "truncate". */
extern void PStruncate(void);

/* Sends "xor". */
extern void PSxor(void);

/* Sends "concatmatrix". */
extern void PSconcatmatrix(void);

/* Sends "x1 y1 dtransform" and gets x2 and y2. */
extern void PSdtransform(float x1, float y1, float *x2, float *y2);

/* Sends "identmatrix". */
extern void PSidentmatrix(void);

/* Sends "x1 y1 idtransform" and gets x2 and y2. */
extern void PSidtransform(float x1, float y1, float *x2, float *y2);

/* Sends "invertmatrix". */
extern void PSinvertmatrix(void);

/* Sends "x1 y1 itransform" and gets x2 and y2. */
extern void PSitransform(float x1, float y1, float *x2, float *y2);

/* Sends "x1 y1 transform" and gets x2 and y2. */
extern void PStransform(float x1, float y1, float *x2, float *y2);

/* Sends "banddevice". */
extern void PSbanddevice(void);

/* Sends "framedevice". */
extern void PSframedevice(void);

/* Sends "nulldevice". */
extern void PSnulldevice(void);

/* Sends "renderbands". */
extern void PSrenderbands(void);

/* Sends nothing and gets it. */
extern void PSgetboolean(int *it);

/* Sends nothing and gets s. */
extern void PSgetchararray(int size, char s[]);

/* Sends nothing and gets it. */
extern void PSgetfloat(float *it);

/* Sends nothing and gets a. */
extern void PSgetfloatarray(int size, float a[]);

/* Sends nothing and gets it. */
extern void PSgetint(int *it);

/* Sends nothing and gets a. */
extern void PSgetintarray(int size, int a[]);

/* Sends nothing and gets s. */
extern void PSgetstring(char *s);

/* Sends "it". */
extern void PSsendboolean(int it);

/* Sends "s". */
extern void PSsendchararray(const char s[], int size);

/* Sends "it". */
extern void PSsendfloat(float it);

/* Sends "a". */
extern void PSsendfloatarray(const float a[], int size);

/* Sends "it". */
extern void PSsendint(int it);

/* Sends "a". */
extern void PSsendintarray(const int a[], int size);

/* Sends "s". */
extern void PSsendstring(const char *s);

/* Sends "x y s ashow". */
extern void PSashow(float x, float y, const char *s);

/* Sends "cx cy c ax ay s awidthshow". */
extern void PSawidthshow(float cx, float cy, int c, float ax, float ay, const char *s);

/* Sends "copypage". */
extern void PScopypage(void);

/* Sends "eofill". */
extern void PSeofill(void);

/* Sends "erasepage". */
extern void PSerasepage(void);

/* Sends "fill". */
extern void PSfill(void);

/* Sends "image". */
extern void PSimage(void);

/* Sends "imagemask". */
extern void PSimagemask(void);

/* Sends "s kshow". */
extern void PSkshow(const char *s);

/* Sends "x y w h rectfill". */
extern void PSrectfill(float x, float y, float w, float h);

/* Sends "x y w h rectstroke". */
extern void PSrectstroke(float x, float y, float w, float h);

/* Sends "s show". */
extern void PSshow(const char *s);

/* Sends "showpage". */
extern void PSshowpage(void);

/* Sends "stroke". */
extern void PSstroke(void);

/* Sends "strokepath". */
extern void PSstrokepath(void);

/* Sends "[ nums ops ] ueofill". */
extern void PSueofill(const char nums[], int n, const char ops[], int l);

/* Sends "[ nums ops ] ufill". */
extern void PSufill(const char nums[], int n, const char ops[], int l);

/* Sends "[ nums ops ] ustroke". */
extern void PSustroke(const char nums[], int n, const char ops[], int l);

/* Sends "[ nums ops ] ustrokepath". */
extern void PSustrokepath(const char nums[], int n, const char ops[], int l);

/* Sends "x y c s widthshow". */
extern void PSwidthshow(float x, float y, int c, const char *s);

/* Sends "s numarray xshow". */
extern void PSxshow(const char *s, const float numarray[], int size);

/* Sends "s numarray xyshow". */
extern void PSxyshow(const char *s, const float numarray[], int size);

/* Sends "s numarray yshow". */
extern void PSyshow(const char *s, const float numarray[], int size);

/* Sends "x y r angle1 angle2 arc". */
extern void PSarc(float x, float y, float r, float angle1, float angle2);

/* Sends "x y r angle1 angle2 arcn". */
extern void PSarcn(float x, float y, float r, float angle1, float angle2);

/* Sends "x1 y1 x2 y2 r arct". */
extern void PSarct(float x1, float y1, float x2, float y2, float r);

/* Sends "x1 y1 x2 y2 r arcto" and gets xt1, yt1, xt2 and yt2. */
extern void PSarcto(float x1, float y1, float x2, float y2, float r, float *xt1, float *yt1, float *xt2, float *yt2);

/* Sends "s b charpath". */
extern void PScharpath(const char *s, int b);

/* Sends "clip". */
extern void PSclip(void);

/* Sends "clippath". */
extern void PSclippath(void);

/* Sends "closepath". */
extern void PSclosepath(void);

/* Sends "x1 y1 x2 y2 x3 y3 curveto". */
extern void PScurveto(float x1, float y1, float x2, float y2, float x3, float y3);

/* Sends "eoclip". */
extern void PSeoclip(void);

/* Sends "eoviewclip". */
extern void PSeoviewclip(void);

/* Sends "flattenpath". */
extern void PSflattenpath(void);

/* Sends "initclip". */
extern void PSinitclip(void);

/* Sends "initviewclip". */
extern void PSinitviewclip(void);

/* Sends "x y lineto". */
extern void PSlineto(float x, float y);

/* Sends "x y moveto". */
extern void PSmoveto(float x, float y);

/* Sends "newpath". */
extern void PSnewpath(void);

/* Sends "pathbbox" and gets llx, lly, urx and ury. */
extern void PSpathbbox(float *llx, float *lly, float *urx, float *ury);

/* Sends "pathforall". */
extern void PSpathforall(void);

/* Sends "x1 y1 x2 y2 x3 y3 rcurveto". */
extern void PSrcurveto(float x1, float y1, float x2, float y2, float x3, float y3);

/* Sends "x y w h rectclip". */
extern void PSrectclip(float x, float y, float w, float h);

/* Sends "x y w h rectviewclip". */
extern void PSrectviewclip(float x, float y, float w, float h);

/* Sends "reversepath". */
extern void PSreversepath(void);

/* Sends "x y rlineto". */
extern void PSrlineto(float x, float y);

/* Sends "x y rmoveto". */
extern void PSrmoveto(float x, float y);

/* Sends "llx lly urx ury setbbox". */
extern void PSsetbbox(float llx, float lly, float urx, float ury);

/* Sends "setucacheparams". */
extern void PSsetucacheparams(void);

/* Sends "[ nums ops ] uappend". */
extern void PSuappend(const char nums[], int n, const char ops[], int l);

/* Sends "ucache". */
extern void PSucache(void);

/* Sends "ucachestatus". */
extern void PSucachestatus(void);

/* Sends "b upath". */
extern void PSupath(int b);

/* Sends "viewclip". */
extern void PSviewclip(void);

/* Sends "viewclippath". */
extern void PSviewclippath(void);

/* Sends "bind". */
extern void PSbind(void);

/* Sends "countdictstack" and gets n. */
extern void PScountdictstack(int *n);

/* Sends "countexecstack" and gets n. */
extern void PScountexecstack(int *n);

/* Sends "currentdict". */
extern void PScurrentdict(void);

/* Sends "currentpacking" and gets b. */
extern void PScurrentpacking(int *b);

/* Sends "currentshared" and gets b. */
extern void PScurrentshared(int *b);

/* Sends "deviceinfo". */
extern void PSdeviceinfo(void);

/* Sends "errordict". */
extern void PSerrordict(void);

/* Sends "exec". */
extern void PSexec(void);

/* Sends "prompt". */
extern void PSprompt(void);

/* Sends "quit". */
extern void PSquit(void);

/* Sends "rand". */
extern void PSrand(void);

/* Sends "realtime" and gets i. */
extern void PSrealtime(int *i);

/* Sends "restore". */
extern void PSrestore(void);

/* Sends "rrand". */
extern void PSrrand(void);

/* Sends "filename run". */
extern void PSrun(const char *filename);

/* Sends "save". */
extern void PSsave(void);

/* Sends "b setpacking". */
extern void PSsetpacking(int b);

/* Sends "b setshared". */
extern void PSsetshared(int b);

/* Sends "srand". */
extern void PSsrand(void);

/* Sends "start". */
extern void PSstart(void);

/* Sends "type". */
extern void PStype(void);

/* Sends "name undef". */
extern void PSundef(const char *name);

/* Sends "usertime" and gets milliseconds. */
extern void PSusertime(int *milliseconds);

/* Sends "version" and gets buf. */
extern void PSversion(int bufsize, char buf[]);

/* Sends "code vmreclaim". */
extern void PSvmreclaim(int code);

/* Sends "vmstatus" and gets level, used and maximum. */
extern void PSvmstatus(int *level, int *used, int *maximum);

/* Sends "x y ineofill" and gets b. */
extern void PSineofill(float x, float y, int *b);

/* Sends "x y infill" and gets b. */
extern void PSinfill(float x, float y, int *b);

/* Sends "x y instroke" and gets b. */
extern void PSinstroke(float x, float y, int *b);

/* Sends "x y [ nums ops ] inueofill" and gets b. */
extern void PSinueofill(float x, float y, const char nums[], int n, const char ops[], int l, int *b);

/* Sends "x y [ nums ops ] inufill" and gets b. */
extern void PSinufill(float x, float y, const char nums[], int n, const char ops[], int l, int *b);

/* Sends "x y [ nums ops ] inustroke" and gets b. */
extern void PSinustroke(float x, float y, const char nums[], int n, const char ops[], int l, int *b);

/* Sends "wtranslation" and gets x and y. */
extern void PSwtranslation(float *x, float *y);

/* Sends "leftbracket". */
extern void PSleftbracket(void);

/* Sends "rightbracket". */
extern void PSrightbracket(void);

/* Sends "leftleft". */
extern void PSleftleft(void);

/* Sends "rightright". */
extern void PSrightright(void);

/* Sends "s cshow". */
extern void PScshow(const char *s);

/* Sends "currentcolor". */
extern void PScurrentcolor(void);

/* Sends "currentcolorrendering". */
extern void PScurrentcolorrendering(void);

/* Sends "currentcolorspace". */
extern void PScurrentcolorspace(void);

/* Sends "dev currentdevparams". */
extern void PScurrentdevparams(const char *dev);

/* Sends "currentglobal" and gets b. */
extern void PScurrentglobal(int *b);

/* Sends "currentoverprint" and gets b. */
extern void PScurrentoverprint(int *b);

/* Sends "currentpagedevice". */
extern void PScurrentpagedevice(void);

/* Sends "currentsystemparams". */
extern void PScurrentsystemparams(void);

/* Sends "currentuserparams". */
extern void PScurrentuserparams(void);

/* Sends "category defineresource". */
extern void PSdefineresource(const char *category);

/* Sends "execform". */
extern void PSexecform(void);

/* Sends "filter". */
extern void PSfilter(void);

/* Sends "key findencoding". */
extern void PSfindencoding(const char *key);

/* Sends "key category findresource". */
extern void PSfindresource(const char *key, const char *category);

/* Sends "gcheck" and gets b. */
extern void PSgcheck(int *b);

/* Sends "globaldict". */
extern void PSglobaldict(void);

/* Sends "GlobalFontDirectory". */
extern void PSGlobalFontDirectory(void);

/* Sends "name glyphshow". */
extern void PSglyphshow(const char *name);

/* Sends "languagelevel" and gets n. */
extern void PSlanguagelevel(int *n);

/* Sends "makepattern". */
extern void PSmakepattern(void);

/* Sends "product". */
extern void PSproduct(void);

/* Sends "category resourceforall". */
extern void PSresourceforall(const char *category);

/* Sends "key category resourcestatus" and gets b. */
extern void PSresourcestatus(const char *key, const char *category, int *b);

/* Sends "revision" and gets n. */
extern void PSrevision(int *n);

/* Sends "rootfont". */
extern void PSrootfont(void);

/* Sends "serialnumber" and gets n. */
extern void PSserialnumber(int *n);

/* Sends "setcolor". */
extern void PSsetcolor(void);

/* Sends "setcolorrendering". */
extern void PSsetcolorrendering(void);

/* Sends "setcolorspace". */
extern void PSsetcolorspace(void);

/* Sends "setdevparams". */
extern void PSsetdevparams(void);

/* Sends "b setglobal". */
extern void PSsetglobal(int b);

/* Sends "b setoverprint". */
extern void PSsetoverprint(int b);

/* Sends "setpagedevice". */
extern void PSsetpagedevice(void);

/* Sends "patternDict setpattern". */
extern void PSsetpattern(int patternDict);

/* Sends "setsystemparams". */
extern void PSsetsystemparams(void);

/* Sends "setuserparams". */
extern void PSsetuserparams(void);

/* Sends "b password startjob". */
extern void PSstartjob(int b, const char *password);

/* Sends "key category undefineresource". */
extern void PSundefineresource(const char *key, const char *category);

#ifdef __cplusplus
}
#endif

#endif /* PSOPS_H */
