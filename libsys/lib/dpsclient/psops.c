/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Made by tools/gen-dpsclient.py from tools/dpsops.txt. Do not edit. */
#include <dpsclient/psops.h>
#include <dpsclient/dpsops.h>

/* Sends "colorimage" to the current context. */
void
PScolorimage(void)
{
    DPScolorimage(DPSGetCurrentContext());
}

/* Sends "currentblackgeneration" to the current context. */
void
PScurrentblackgeneration(void)
{
    DPScurrentblackgeneration(DPSGetCurrentContext());
}

/* Sends "currentcmykcolor" and gets c, m, y and k to the current context. */
void
PScurrentcmykcolor(float *c, float *m, float *y, float *k)
{
    DPScurrentcmykcolor(DPSGetCurrentContext(), c, m, y, k);
}

/* Sends "currentcolorscreen" to the current context. */
void
PScurrentcolorscreen(void)
{
    DPScurrentcolorscreen(DPSGetCurrentContext());
}

/* Sends "currentcolortransfer" to the current context. */
void
PScurrentcolortransfer(void)
{
    DPScurrentcolortransfer(DPSGetCurrentContext());
}

/* Sends "currentundercolorremoval" to the current context. */
void
PScurrentundercolorremoval(void)
{
    DPScurrentundercolorremoval(DPSGetCurrentContext());
}

/* Sends "setblackgeneration" to the current context. */
void
PSsetblackgeneration(void)
{
    DPSsetblackgeneration(DPSGetCurrentContext());
}

/* Sends "c m y k setcmykcolor" to the current context. */
void
PSsetcmykcolor(float c, float m, float y, float k)
{
    DPSsetcmykcolor(DPSGetCurrentContext(), c, m, y, k);
}

/* Sends "setcolorscreen" to the current context. */
void
PSsetcolorscreen(void)
{
    DPSsetcolorscreen(DPSGetCurrentContext());
}

/* Sends "setcolortransfer" to the current context. */
void
PSsetcolortransfer(void)
{
    DPSsetcolortransfer(DPSGetCurrentContext());
}

/* Sends "setundercolorremoval" to the current context. */
void
PSsetundercolorremoval(void)
{
    DPSsetundercolorremoval(DPSGetCurrentContext());
}

/* Sends "eq" to the current context. */
void
PSeq(void)
{
    DPSeq(DPSGetCurrentContext());
}

/* Sends "exit" to the current context. */
void
PSexit(void)
{
    DPSexit(DPSGetCurrentContext());
}

/* Sends "false" to the current context. */
void
PSfalse(void)
{
    DPSfalse(DPSGetCurrentContext());
}

/* Sends "for" to the current context. */
void
PSfor(void)
{
    DPSfor(DPSGetCurrentContext());
}

/* Sends "forall" to the current context. */
void
PSforall(void)
{
    DPSforall(DPSGetCurrentContext());
}

/* Sends "ge" to the current context. */
void
PSge(void)
{
    DPSge(DPSGetCurrentContext());
}

/* Sends "gt" to the current context. */
void
PSgt(void)
{
    DPSgt(DPSGetCurrentContext());
}

/* Sends "if" to the current context. */
void
PSif(void)
{
    DPSif(DPSGetCurrentContext());
}

/* Sends "ifelse" to the current context. */
void
PSifelse(void)
{
    DPSifelse(DPSGetCurrentContext());
}

/* Sends "le" to the current context. */
void
PSle(void)
{
    DPSle(DPSGetCurrentContext());
}

/* Sends "loop" to the current context. */
void
PSloop(void)
{
    DPSloop(DPSGetCurrentContext());
}

/* Sends "lt" to the current context. */
void
PSlt(void)
{
    DPSlt(DPSGetCurrentContext());
}

/* Sends "ne" to the current context. */
void
PSne(void)
{
    DPSne(DPSGetCurrentContext());
}

/* Sends "not" to the current context. */
void
PSnot(void)
{
    DPSnot(DPSGetCurrentContext());
}

/* Sends "or" to the current context. */
void
PSor(void)
{
    DPSor(DPSGetCurrentContext());
}

/* Sends "repeat" to the current context. */
void
PSrepeat(void)
{
    DPSrepeat(DPSGetCurrentContext());
}

/* Sends "stop" to the current context. */
void
PSstop(void)
{
    DPSstop(DPSGetCurrentContext());
}

/* Sends "stopped" to the current context. */
void
PSstopped(void)
{
    DPSstopped(DPSGetCurrentContext());
}

/* Sends "true" to the current context. */
void
PStrue(void)
{
    DPStrue(DPSGetCurrentContext());
}

/* Sends "condition" to the current context. */
void
PScondition(void)
{
    DPScondition(DPSGetCurrentContext());
}

/* Sends "currentcontext" and gets cid to the current context. */
void
PScurrentcontext(int *cid)
{
    DPScurrentcontext(DPSGetCurrentContext(), cid);
}

/* Sends "currentobjectformat" and gets code to the current context. */
void
PScurrentobjectformat(int *code)
{
    DPScurrentobjectformat(DPSGetCurrentContext(), code);
}

/* Sends "i username defineusername" to the current context. */
void
PSdefineusername(int i, const char *username)
{
    DPSdefineusername(DPSGetCurrentContext(), i, username);
}

/* Sends "defineuserobject" to the current context. */
void
PSdefineuserobject(void)
{
    DPSdefineuserobject(DPSGetCurrentContext());
}

/* Sends "detach" to the current context. */
void
PSdetach(void)
{
    DPSdetach(DPSGetCurrentContext());
}

/* Sends "index execuserobject" to the current context. */
void
PSexecuserobject(int index)
{
    DPSexecuserobject(DPSGetCurrentContext(), index);
}

/* Sends "fork" to the current context. */
void
PSfork(void)
{
    DPSfork(DPSGetCurrentContext());
}

/* Sends "join" to the current context. */
void
PSjoin(void)
{
    DPSjoin(DPSGetCurrentContext());
}

/* Sends "lock" to the current context. */
void
PSlock(void)
{
    DPSlock(DPSGetCurrentContext());
}

/* Sends "monitor" to the current context. */
void
PSmonitor(void)
{
    DPSmonitor(DPSGetCurrentContext());
}

/* Sends "notify" to the current context. */
void
PSnotify(void)
{
    DPSnotify(DPSGetCurrentContext());
}

/* Sends "code setobjectformat" to the current context. */
void
PSsetobjectformat(int code)
{
    DPSsetobjectformat(DPSGetCurrentContext(), code);
}

/* Sends "i setvmthreshold" to the current context. */
void
PSsetvmthreshold(int i)
{
    DPSsetvmthreshold(DPSGetCurrentContext(), i);
}

/* Sends "index undefineuserobject" to the current context. */
void
PSundefineuserobject(int index)
{
    DPSundefineuserobject(DPSGetCurrentContext(), index);
}

/* Sends "userobject" to the current context. */
void
PSuserobject(void)
{
    DPSuserobject(DPSGetCurrentContext());
}

/* Sends "wait" to the current context. */
void
PSwait(void)
{
    DPSwait(DPSGetCurrentContext());
}

/* Sends "yield" to the current context. */
void
PSyield(void)
{
    DPSyield(DPSGetCurrentContext());
}

/* Sends "aload" to the current context. */
void
PSaload(void)
{
    DPSaload(DPSGetCurrentContext());
}

/* Sends "anchorsearch" and gets truth to the current context. */
void
PSanchorsearch(int *truth)
{
    DPSanchorsearch(DPSGetCurrentContext(), truth);
}

/* Sends "len array" to the current context. */
void
PSarray(int len)
{
    DPSarray(DPSGetCurrentContext(), len);
}

/* Sends "astore" to the current context. */
void
PSastore(void)
{
    DPSastore(DPSGetCurrentContext());
}

/* Sends "begin" to the current context. */
void
PSbegin(void)
{
    DPSbegin(DPSGetCurrentContext());
}

/* Sends "clear" to the current context. */
void
PSclear(void)
{
    DPSclear(DPSGetCurrentContext());
}

/* Sends "cleartomark" to the current context. */
void
PScleartomark(void)
{
    DPScleartomark(DPSGetCurrentContext());
}

/* Sends "n copy" to the current context. */
void
PScopy(int n)
{
    DPScopy(DPSGetCurrentContext(), n);
}

/* Sends "count" and gets n to the current context. */
void
PScount(int *n)
{
    DPScount(DPSGetCurrentContext(), n);
}

/* Sends "counttomark" and gets n to the current context. */
void
PScounttomark(int *n)
{
    DPScounttomark(DPSGetCurrentContext(), n);
}

/* Sends "cvi" to the current context. */
void
PScvi(void)
{
    DPScvi(DPSGetCurrentContext());
}

/* Sends "cvlit" to the current context. */
void
PScvlit(void)
{
    DPScvlit(DPSGetCurrentContext());
}

/* Sends "cvn" to the current context. */
void
PScvn(void)
{
    DPScvn(DPSGetCurrentContext());
}

/* Sends "cvr" to the current context. */
void
PScvr(void)
{
    DPScvr(DPSGetCurrentContext());
}

/* Sends "cvrs" to the current context. */
void
PScvrs(void)
{
    DPScvrs(DPSGetCurrentContext());
}

/* Sends "cvs" to the current context. */
void
PScvs(void)
{
    DPScvs(DPSGetCurrentContext());
}

/* Sends "cvx" to the current context. */
void
PScvx(void)
{
    DPScvx(DPSGetCurrentContext());
}

/* Sends "def" to the current context. */
void
PSdef(void)
{
    DPSdef(DPSGetCurrentContext());
}

/* Sends "len dict" to the current context. */
void
PSdict(int len)
{
    DPSdict(DPSGetCurrentContext(), len);
}

/* Sends "dictstack" to the current context. */
void
PSdictstack(void)
{
    DPSdictstack(DPSGetCurrentContext());
}

/* Sends "dup" to the current context. */
void
PSdup(void)
{
    DPSdup(DPSGetCurrentContext());
}

/* Sends "end" to the current context. */
void
PSend(void)
{
    DPSend(DPSGetCurrentContext());
}

/* Sends "exch" to the current context. */
void
PSexch(void)
{
    DPSexch(DPSGetCurrentContext());
}

/* Sends "execstack" to the current context. */
void
PSexecstack(void)
{
    DPSexecstack(DPSGetCurrentContext());
}

/* Sends "executeonly" to the current context. */
void
PSexecuteonly(void)
{
    DPSexecuteonly(DPSGetCurrentContext());
}

/* Sends "get" to the current context. */
void
PSget(void)
{
    DPSget(DPSGetCurrentContext());
}

/* Sends "getinterval" to the current context. */
void
PSgetinterval(void)
{
    DPSgetinterval(DPSGetCurrentContext());
}

/* Sends "i index" to the current context. */
void
PSindex(int i)
{
    DPSindex(DPSGetCurrentContext(), i);
}

/* Sends "known" and gets b to the current context. */
void
PSknown(int *b)
{
    DPSknown(DPSGetCurrentContext(), b);
}

/* Sends "length" and gets len to the current context. */
void
PSlength(int *len)
{
    DPSlength(DPSGetCurrentContext(), len);
}

/* Sends "load" to the current context. */
void
PSload(void)
{
    DPSload(DPSGetCurrentContext());
}

/* Sends "mark" to the current context. */
void
PSmark(void)
{
    DPSmark(DPSGetCurrentContext());
}

/* Sends "matrix" to the current context. */
void
PSmatrix(void)
{
    DPSmatrix(DPSGetCurrentContext());
}

/* Sends "maxlength" and gets len to the current context. */
void
PSmaxlength(int *len)
{
    DPSmaxlength(DPSGetCurrentContext(), len);
}

/* Sends "noaccess" to the current context. */
void
PSnoaccess(void)
{
    DPSnoaccess(DPSGetCurrentContext());
}

/* Sends "null" to the current context. */
void
PSnull(void)
{
    DPSnull(DPSGetCurrentContext());
}

/* Sends "packedarray" to the current context. */
void
PSpackedarray(void)
{
    DPSpackedarray(DPSGetCurrentContext());
}

/* Sends "pop" to the current context. */
void
PSpop(void)
{
    DPSpop(DPSGetCurrentContext());
}

/* Sends "put" to the current context. */
void
PSput(void)
{
    DPSput(DPSGetCurrentContext());
}

/* Sends "putinterval" to the current context. */
void
PSputinterval(void)
{
    DPSputinterval(DPSGetCurrentContext());
}

/* Sends "rcheck" and gets b to the current context. */
void
PSrcheck(int *b)
{
    DPSrcheck(DPSGetCurrentContext(), b);
}

/* Sends "readonly" to the current context. */
void
PSreadonly(void)
{
    DPSreadonly(DPSGetCurrentContext());
}

/* Sends "n j roll" to the current context. */
void
PSroll(int n, int j)
{
    DPSroll(DPSGetCurrentContext(), n, j);
}

/* Sends "scheck" and gets b to the current context. */
void
PSscheck(int *b)
{
    DPSscheck(DPSGetCurrentContext(), b);
}

/* Sends "search" and gets b to the current context. */
void
PSsearch(int *b)
{
    DPSsearch(DPSGetCurrentContext(), b);
}

/* Sends "shareddict" to the current context. */
void
PSshareddict(void)
{
    DPSshareddict(DPSGetCurrentContext());
}

/* Sends "statusdict" to the current context. */
void
PSstatusdict(void)
{
    DPSstatusdict(DPSGetCurrentContext());
}

/* Sends "store" to the current context. */
void
PSstore(void)
{
    DPSstore(DPSGetCurrentContext());
}

/* Sends "len string" to the current context. */
void
PSstring(int len)
{
    DPSstring(DPSGetCurrentContext(), len);
}

/* Sends "s stringwidth" and gets xp and yp to the current context. */
void
PSstringwidth(const char *s, float *xp, float *yp)
{
    DPSstringwidth(DPSGetCurrentContext(), s, xp, yp);
}

/* Sends "systemdict" to the current context. */
void
PSsystemdict(void)
{
    DPSsystemdict(DPSGetCurrentContext());
}

/* Sends "userdict" to the current context. */
void
PSuserdict(void)
{
    DPSuserdict(DPSGetCurrentContext());
}

/* Sends "wcheck" and gets b to the current context. */
void
PSwcheck(int *b)
{
    DPSwcheck(DPSGetCurrentContext(), b);
}

/* Sends "where" and gets b to the current context. */
void
PSwhere(int *b)
{
    DPSwhere(DPSGetCurrentContext(), b);
}

/* Sends "xcheck" and gets b to the current context. */
void
PSxcheck(int *b)
{
    DPSxcheck(DPSGetCurrentContext(), b);
}

/* Sends "FontDirectory" to the current context. */
void
PSFontDirectory(void)
{
    DPSFontDirectory(DPSGetCurrentContext());
}

/* Sends "ISOLatin1Encoding" to the current context. */
void
PSISOLatin1Encoding(void)
{
    DPSISOLatin1Encoding(DPSGetCurrentContext());
}

/* Sends "SharedFontDirectory" to the current context. */
void
PSSharedFontDirectory(void)
{
    DPSSharedFontDirectory(DPSGetCurrentContext());
}

/* Sends "StandardEncoding" to the current context. */
void
PSStandardEncoding(void)
{
    DPSStandardEncoding(DPSGetCurrentContext());
}

/* Sends "cachestatus" and gets bsize, bmax and msize to the current context. */
void
PScachestatus(int *bsize, int *bmax, int *msize)
{
    DPScachestatus(DPSGetCurrentContext(), bsize, bmax, msize);
}

/* Sends "currentcacheparams" to the current context. */
void
PScurrentcacheparams(void)
{
    DPScurrentcacheparams(DPSGetCurrentContext());
}

/* Sends "currentfont" to the current context. */
void
PScurrentfont(void)
{
    DPScurrentfont(DPSGetCurrentContext());
}

/* Sends "definefont" to the current context. */
void
PSdefinefont(void)
{
    DPSdefinefont(DPSGetCurrentContext());
}

/* Sends "name findfont" to the current context. */
void
PSfindfont(const char *name)
{
    DPSfindfont(DPSGetCurrentContext(), name);
}

/* Sends "makefont" to the current context. */
void
PSmakefont(void)
{
    DPSmakefont(DPSGetCurrentContext());
}

/* Sends "size scalefont" to the current context. */
void
PSscalefont(float size)
{
    DPSscalefont(DPSGetCurrentContext(), size);
}

/* Sends "name scale selectfont" to the current context. */
void
PSselectfont(const char *name, float scale)
{
    DPSselectfont(DPSGetCurrentContext(), name, scale);
}

/* Sends "wx wy llx lly urx ury setcachedevice" to the current context. */
void
PSsetcachedevice(float wx, float wy, float llx, float lly, float urx, float ury)
{
    DPSsetcachedevice(DPSGetCurrentContext(), wx, wy, llx, lly, urx, ury);
}

/* Sends "n setcachelimit" to the current context. */
void
PSsetcachelimit(float n)
{
    DPSsetcachelimit(DPSGetCurrentContext(), n);
}

/* Sends "setcacheparams" to the current context. */
void
PSsetcacheparams(void)
{
    DPSsetcacheparams(DPSGetCurrentContext());
}

/* Sends "wx wy setcharwidth" to the current context. */
void
PSsetcharwidth(float wx, float wy)
{
    DPSsetcharwidth(DPSGetCurrentContext(), wx, wy);
}

/* Sends "f setfont" to the current context. */
void
PSsetfont(int f)
{
    DPSsetfont(DPSGetCurrentContext(), f);
}

/* Sends "name undefinefont" to the current context. */
void
PSundefinefont(const char *name)
{
    DPSundefinefont(DPSGetCurrentContext(), name);
}

/* Sends "m concat" to the current context. */
void
PSconcat(const float m[])
{
    DPSconcat(DPSGetCurrentContext(), m);
}

/* Sends "currentdash" to the current context. */
void
PScurrentdash(void)
{
    DPScurrentdash(DPSGetCurrentContext());
}

/* Sends "currentflat" and gets flatness to the current context. */
void
PScurrentflat(float *flatness)
{
    DPScurrentflat(DPSGetCurrentContext(), flatness);
}

/* Sends "currentgray" and gets gray to the current context. */
void
PScurrentgray(float *gray)
{
    DPScurrentgray(DPSGetCurrentContext(), gray);
}

/* Sends "gst currentgstate" to the current context. */
void
PScurrentgstate(int gst)
{
    DPScurrentgstate(DPSGetCurrentContext(), gst);
}

/* Sends "currenthalftone" to the current context. */
void
PScurrenthalftone(void)
{
    DPScurrenthalftone(DPSGetCurrentContext());
}

/* Sends "currenthalftonephase" and gets x and y to the current context. */
void
PScurrenthalftonephase(float *x, float *y)
{
    DPScurrenthalftonephase(DPSGetCurrentContext(), x, y);
}

/* Sends "currenthsbcolor" and gets h, s and b to the current context. */
void
PScurrenthsbcolor(float *h, float *s, float *b)
{
    DPScurrenthsbcolor(DPSGetCurrentContext(), h, s, b);
}

/* Sends "currentlinecap" and gets linecap to the current context. */
void
PScurrentlinecap(int *linecap)
{
    DPScurrentlinecap(DPSGetCurrentContext(), linecap);
}

/* Sends "currentlinejoin" and gets linejoin to the current context. */
void
PScurrentlinejoin(int *linejoin)
{
    DPScurrentlinejoin(DPSGetCurrentContext(), linejoin);
}

/* Sends "currentlinewidth" and gets width to the current context. */
void
PScurrentlinewidth(float *width)
{
    DPScurrentlinewidth(DPSGetCurrentContext(), width);
}

/* Sends "currentmatrix" to the current context. */
void
PScurrentmatrix(void)
{
    DPScurrentmatrix(DPSGetCurrentContext());
}

/* Sends "currentmiterlimit" and gets limit to the current context. */
void
PScurrentmiterlimit(float *limit)
{
    DPScurrentmiterlimit(DPSGetCurrentContext(), limit);
}

/* Sends "currentpoint" and gets x and y to the current context. */
void
PScurrentpoint(float *x, float *y)
{
    DPScurrentpoint(DPSGetCurrentContext(), x, y);
}

/* Sends "currentrgbcolor" and gets r, g and b to the current context. */
void
PScurrentrgbcolor(float *r, float *g, float *b)
{
    DPScurrentrgbcolor(DPSGetCurrentContext(), r, g, b);
}

/* Sends "currentscreen" to the current context. */
void
PScurrentscreen(void)
{
    DPScurrentscreen(DPSGetCurrentContext());
}

/* Sends "currentstrokeadjust" and gets b to the current context. */
void
PScurrentstrokeadjust(int *b)
{
    DPScurrentstrokeadjust(DPSGetCurrentContext(), b);
}

/* Sends "currenttransfer" to the current context. */
void
PScurrenttransfer(void)
{
    DPScurrenttransfer(DPSGetCurrentContext());
}

/* Sends "defaultmatrix" to the current context. */
void
PSdefaultmatrix(void)
{
    DPSdefaultmatrix(DPSGetCurrentContext());
}

/* Sends "grestore" to the current context. */
void
PSgrestore(void)
{
    DPSgrestore(DPSGetCurrentContext());
}

/* Sends "grestoreall" to the current context. */
void
PSgrestoreall(void)
{
    DPSgrestoreall(DPSGetCurrentContext());
}

/* Sends "gsave" to the current context. */
void
PSgsave(void)
{
    DPSgsave(DPSGetCurrentContext());
}

/* Sends "gstate" to the current context. */
void
PSgstate(void)
{
    DPSgstate(DPSGetCurrentContext());
}

/* Sends "initgraphics" to the current context. */
void
PSinitgraphics(void)
{
    DPSinitgraphics(DPSGetCurrentContext());
}

/* Sends "initmatrix" to the current context. */
void
PSinitmatrix(void)
{
    DPSinitmatrix(DPSGetCurrentContext());
}

/* Sends "angle rotate" to the current context. */
void
PSrotate(float angle)
{
    DPSrotate(DPSGetCurrentContext(), angle);
}

/* Sends "x y scale" to the current context. */
void
PSscale(float x, float y)
{
    DPSscale(DPSGetCurrentContext(), x, y);
}

/* Sends "pat offset setdash" to the current context. */
void
PSsetdash(const float pat[], int size, float offset)
{
    DPSsetdash(DPSGetCurrentContext(), pat, size, offset);
}

/* Sends "flatness setflat" to the current context. */
void
PSsetflat(float flatness)
{
    DPSsetflat(DPSGetCurrentContext(), flatness);
}

/* Sends "gray setgray" to the current context. */
void
PSsetgray(float gray)
{
    DPSsetgray(DPSGetCurrentContext(), gray);
}

/* Sends "gst setgstate" to the current context. */
void
PSsetgstate(int gst)
{
    DPSsetgstate(DPSGetCurrentContext(), gst);
}

/* Sends "sethalftone" to the current context. */
void
PSsethalftone(void)
{
    DPSsethalftone(DPSGetCurrentContext());
}

/* Sends "x y sethalftonephase" to the current context. */
void
PSsethalftonephase(float x, float y)
{
    DPSsethalftonephase(DPSGetCurrentContext(), x, y);
}

/* Sends "h s b sethsbcolor" to the current context. */
void
PSsethsbcolor(float h, float s, float b)
{
    DPSsethsbcolor(DPSGetCurrentContext(), h, s, b);
}

/* Sends "linecap setlinecap" to the current context. */
void
PSsetlinecap(int linecap)
{
    DPSsetlinecap(DPSGetCurrentContext(), linecap);
}

/* Sends "linejoin setlinejoin" to the current context. */
void
PSsetlinejoin(int linejoin)
{
    DPSsetlinejoin(DPSGetCurrentContext(), linejoin);
}

/* Sends "width setlinewidth" to the current context. */
void
PSsetlinewidth(float width)
{
    DPSsetlinewidth(DPSGetCurrentContext(), width);
}

/* Sends "setmatrix" to the current context. */
void
PSsetmatrix(void)
{
    DPSsetmatrix(DPSGetCurrentContext());
}

/* Sends "limit setmiterlimit" to the current context. */
void
PSsetmiterlimit(float limit)
{
    DPSsetmiterlimit(DPSGetCurrentContext(), limit);
}

/* Sends "r g b setrgbcolor" to the current context. */
void
PSsetrgbcolor(float r, float g, float b)
{
    DPSsetrgbcolor(DPSGetCurrentContext(), r, g, b);
}

/* Sends "setscreen" to the current context. */
void
PSsetscreen(void)
{
    DPSsetscreen(DPSGetCurrentContext());
}

/* Sends "b setstrokeadjust" to the current context. */
void
PSsetstrokeadjust(int b)
{
    DPSsetstrokeadjust(DPSGetCurrentContext(), b);
}

/* Sends "settransfer" to the current context. */
void
PSsettransfer(void)
{
    DPSsettransfer(DPSGetCurrentContext());
}

/* Sends "x y translate" to the current context. */
void
PStranslate(float x, float y)
{
    DPStranslate(DPSGetCurrentContext(), x, y);
}

/* Sends "equals" to the current context. */
void
PSequals(void)
{
    DPSequals(DPSGetCurrentContext());
}

/* Sends "equalsequals" to the current context. */
void
PSequalsequals(void)
{
    DPSequalsequals(DPSGetCurrentContext());
}

/* Sends "bytesavailable" and gets n to the current context. */
void
PSbytesavailable(int *n)
{
    DPSbytesavailable(DPSGetCurrentContext(), n);
}

/* Sends "closefile" to the current context. */
void
PSclosefile(void)
{
    DPSclosefile(DPSGetCurrentContext());
}

/* Sends "currentfile" to the current context. */
void
PScurrentfile(void)
{
    DPScurrentfile(DPSGetCurrentContext());
}

/* Sends "filename deletefile" to the current context. */
void
PSdeletefile(const char *filename)
{
    DPSdeletefile(DPSGetCurrentContext(), filename);
}

/* Sends "b echo" to the current context. */
void
PSecho(int b)
{
    DPSecho(DPSGetCurrentContext(), b);
}

/* Sends "name access file" to the current context. */
void
PSfile(const char *name, const char *access)
{
    DPSfile(DPSGetCurrentContext(), name, access);
}

/* Sends "filenameforall" to the current context. */
void
PSfilenameforall(void)
{
    DPSfilenameforall(DPSGetCurrentContext());
}

/* Sends "fileposition" and gets pos to the current context. */
void
PSfileposition(int *pos)
{
    DPSfileposition(DPSGetCurrentContext(), pos);
}

/* Sends "flush" to the current context. */
void
PSflush(void)
{
    DPSflush(DPSGetCurrentContext());
}

/* Sends "flushfile" to the current context. */
void
PSflushfile(void)
{
    DPSflushfile(DPSGetCurrentContext());
}

/* Sends "print" to the current context. */
void
PSprint(void)
{
    DPSprint(DPSGetCurrentContext());
}

/* Sends "tag printobject" to the current context. */
void
PSprintobject(int tag)
{
    DPSprintobject(DPSGetCurrentContext(), tag);
}

/* Sends "pstack" to the current context. */
void
PSpstack(void)
{
    DPSpstack(DPSGetCurrentContext());
}

/* Sends "read" and gets b to the current context. */
void
PSread(int *b)
{
    DPSread(DPSGetCurrentContext(), b);
}

/* Sends "readhexstring" and gets b to the current context. */
void
PSreadhexstring(int *b)
{
    DPSreadhexstring(DPSGetCurrentContext(), b);
}

/* Sends "readline" and gets b to the current context. */
void
PSreadline(int *b)
{
    DPSreadline(DPSGetCurrentContext(), b);
}

/* Sends "readstring" and gets b to the current context. */
void
PSreadstring(int *b)
{
    DPSreadstring(DPSGetCurrentContext(), b);
}

/* Sends "old new renamefile" to the current context. */
void
PSrenamefile(const char *old, const char *new)
{
    DPSrenamefile(DPSGetCurrentContext(), old, new);
}

/* Sends "resetfile" to the current context. */
void
PSresetfile(void)
{
    DPSresetfile(DPSGetCurrentContext());
}

/* Sends "pos setfileposition" to the current context. */
void
PSsetfileposition(int pos)
{
    DPSsetfileposition(DPSGetCurrentContext(), pos);
}

/* Sends "stack" to the current context. */
void
PSstack(void)
{
    DPSstack(DPSGetCurrentContext());
}

/* Sends "status" and gets b to the current context. */
void
PSstatus(int *b)
{
    DPSstatus(DPSGetCurrentContext(), b);
}

/* Sends "token" and gets b to the current context. */
void
PStoken(int *b)
{
    DPStoken(DPSGetCurrentContext(), b);
}

/* Sends "write" to the current context. */
void
PSwrite(void)
{
    DPSwrite(DPSGetCurrentContext());
}

/* Sends "writehexstring" to the current context. */
void
PSwritehexstring(void)
{
    DPSwritehexstring(DPSGetCurrentContext());
}

/* Sends "tag writeobject" to the current context. */
void
PSwriteobject(int tag)
{
    DPSwriteobject(DPSGetCurrentContext(), tag);
}

/* Sends "writestring" to the current context. */
void
PSwritestring(void)
{
    DPSwritestring(DPSGetCurrentContext());
}

/* Sends "abs" to the current context. */
void
PSabs(void)
{
    DPSabs(DPSGetCurrentContext());
}

/* Sends "add" to the current context. */
void
PSadd(void)
{
    DPSadd(DPSGetCurrentContext());
}

/* Sends "and" to the current context. */
void
PSand(void)
{
    DPSand(DPSGetCurrentContext());
}

/* Sends "atan" to the current context. */
void
PSatan(void)
{
    DPSatan(DPSGetCurrentContext());
}

/* Sends "shift bitshift" to the current context. */
void
PSbitshift(int shift)
{
    DPSbitshift(DPSGetCurrentContext(), shift);
}

/* Sends "ceiling" to the current context. */
void
PSceiling(void)
{
    DPSceiling(DPSGetCurrentContext());
}

/* Sends "cos" to the current context. */
void
PScos(void)
{
    DPScos(DPSGetCurrentContext());
}

/* Sends "div" to the current context. */
void
PSdiv(void)
{
    DPSdiv(DPSGetCurrentContext());
}

/* Sends "exp" to the current context. */
void
PSexp(void)
{
    DPSexp(DPSGetCurrentContext());
}

/* Sends "floor" to the current context. */
void
PSfloor(void)
{
    DPSfloor(DPSGetCurrentContext());
}

/* Sends "idiv" to the current context. */
void
PSidiv(void)
{
    DPSidiv(DPSGetCurrentContext());
}

/* Sends "ln" to the current context. */
void
PSln(void)
{
    DPSln(DPSGetCurrentContext());
}

/* Sends "log" to the current context. */
void
PSlog(void)
{
    DPSlog(DPSGetCurrentContext());
}

/* Sends "mod" to the current context. */
void
PSmod(void)
{
    DPSmod(DPSGetCurrentContext());
}

/* Sends "mul" to the current context. */
void
PSmul(void)
{
    DPSmul(DPSGetCurrentContext());
}

/* Sends "neg" to the current context. */
void
PSneg(void)
{
    DPSneg(DPSGetCurrentContext());
}

/* Sends "round" to the current context. */
void
PSround(void)
{
    DPSround(DPSGetCurrentContext());
}

/* Sends "sin" to the current context. */
void
PSsin(void)
{
    DPSsin(DPSGetCurrentContext());
}

/* Sends "sqrt" to the current context. */
void
PSsqrt(void)
{
    DPSsqrt(DPSGetCurrentContext());
}

/* Sends "sub" to the current context. */
void
PSsub(void)
{
    DPSsub(DPSGetCurrentContext());
}

/* Sends "truncate" to the current context. */
void
PStruncate(void)
{
    DPStruncate(DPSGetCurrentContext());
}

/* Sends "xor" to the current context. */
void
PSxor(void)
{
    DPSxor(DPSGetCurrentContext());
}

/* Sends "concatmatrix" to the current context. */
void
PSconcatmatrix(void)
{
    DPSconcatmatrix(DPSGetCurrentContext());
}

/* Sends "x1 y1 dtransform" and gets x2 and y2 to the current context. */
void
PSdtransform(float x1, float y1, float *x2, float *y2)
{
    DPSdtransform(DPSGetCurrentContext(), x1, y1, x2, y2);
}

/* Sends "identmatrix" to the current context. */
void
PSidentmatrix(void)
{
    DPSidentmatrix(DPSGetCurrentContext());
}

/* Sends "x1 y1 idtransform" and gets x2 and y2 to the current context. */
void
PSidtransform(float x1, float y1, float *x2, float *y2)
{
    DPSidtransform(DPSGetCurrentContext(), x1, y1, x2, y2);
}

/* Sends "invertmatrix" to the current context. */
void
PSinvertmatrix(void)
{
    DPSinvertmatrix(DPSGetCurrentContext());
}

/* Sends "x1 y1 itransform" and gets x2 and y2 to the current context. */
void
PSitransform(float x1, float y1, float *x2, float *y2)
{
    DPSitransform(DPSGetCurrentContext(), x1, y1, x2, y2);
}

/* Sends "x1 y1 transform" and gets x2 and y2 to the current context. */
void
PStransform(float x1, float y1, float *x2, float *y2)
{
    DPStransform(DPSGetCurrentContext(), x1, y1, x2, y2);
}

/* Sends "banddevice" to the current context. */
void
PSbanddevice(void)
{
    DPSbanddevice(DPSGetCurrentContext());
}

/* Sends "framedevice" to the current context. */
void
PSframedevice(void)
{
    DPSframedevice(DPSGetCurrentContext());
}

/* Sends "nulldevice" to the current context. */
void
PSnulldevice(void)
{
    DPSnulldevice(DPSGetCurrentContext());
}

/* Sends "renderbands" to the current context. */
void
PSrenderbands(void)
{
    DPSrenderbands(DPSGetCurrentContext());
}

/* Sends nothing and gets it to the current context. */
void
PSgetboolean(int *it)
{
    DPSgetboolean(DPSGetCurrentContext(), it);
}

/* Sends nothing and gets s to the current context. */
void
PSgetchararray(int size, char s[])
{
    DPSgetchararray(DPSGetCurrentContext(), size, s);
}

/* Sends nothing and gets it to the current context. */
void
PSgetfloat(float *it)
{
    DPSgetfloat(DPSGetCurrentContext(), it);
}

/* Sends nothing and gets a to the current context. */
void
PSgetfloatarray(int size, float a[])
{
    DPSgetfloatarray(DPSGetCurrentContext(), size, a);
}

/* Sends nothing and gets it to the current context. */
void
PSgetint(int *it)
{
    DPSgetint(DPSGetCurrentContext(), it);
}

/* Sends nothing and gets a to the current context. */
void
PSgetintarray(int size, int a[])
{
    DPSgetintarray(DPSGetCurrentContext(), size, a);
}

/* Sends nothing and gets s to the current context. */
void
PSgetstring(char *s)
{
    DPSgetstring(DPSGetCurrentContext(), s);
}

/* Sends "it" to the current context. */
void
PSsendboolean(int it)
{
    DPSsendboolean(DPSGetCurrentContext(), it);
}

/* Sends "s" to the current context. */
void
PSsendchararray(const char s[], int size)
{
    DPSsendchararray(DPSGetCurrentContext(), s, size);
}

/* Sends "it" to the current context. */
void
PSsendfloat(float it)
{
    DPSsendfloat(DPSGetCurrentContext(), it);
}

/* Sends "a" to the current context. */
void
PSsendfloatarray(const float a[], int size)
{
    DPSsendfloatarray(DPSGetCurrentContext(), a, size);
}

/* Sends "it" to the current context. */
void
PSsendint(int it)
{
    DPSsendint(DPSGetCurrentContext(), it);
}

/* Sends "a" to the current context. */
void
PSsendintarray(const int a[], int size)
{
    DPSsendintarray(DPSGetCurrentContext(), a, size);
}

/* Sends "s" to the current context. */
void
PSsendstring(const char *s)
{
    DPSsendstring(DPSGetCurrentContext(), s);
}

/* Sends "x y s ashow" to the current context. */
void
PSashow(float x, float y, const char *s)
{
    DPSashow(DPSGetCurrentContext(), x, y, s);
}

/* Sends "cx cy c ax ay s awidthshow" to the current context. */
void
PSawidthshow(float cx, float cy, int c, float ax, float ay, const char *s)
{
    DPSawidthshow(DPSGetCurrentContext(), cx, cy, c, ax, ay, s);
}

/* Sends "copypage" to the current context. */
void
PScopypage(void)
{
    DPScopypage(DPSGetCurrentContext());
}

/* Sends "eofill" to the current context. */
void
PSeofill(void)
{
    DPSeofill(DPSGetCurrentContext());
}

/* Sends "erasepage" to the current context. */
void
PSerasepage(void)
{
    DPSerasepage(DPSGetCurrentContext());
}

/* Sends "fill" to the current context. */
void
PSfill(void)
{
    DPSfill(DPSGetCurrentContext());
}

/* Sends "image" to the current context. */
void
PSimage(void)
{
    DPSimage(DPSGetCurrentContext());
}

/* Sends "imagemask" to the current context. */
void
PSimagemask(void)
{
    DPSimagemask(DPSGetCurrentContext());
}

/* Sends "s kshow" to the current context. */
void
PSkshow(const char *s)
{
    DPSkshow(DPSGetCurrentContext(), s);
}

/* Sends "x y w h rectfill" to the current context. */
void
PSrectfill(float x, float y, float w, float h)
{
    DPSrectfill(DPSGetCurrentContext(), x, y, w, h);
}

/* Sends "x y w h rectstroke" to the current context. */
void
PSrectstroke(float x, float y, float w, float h)
{
    DPSrectstroke(DPSGetCurrentContext(), x, y, w, h);
}

/* Sends "s show" to the current context. */
void
PSshow(const char *s)
{
    DPSshow(DPSGetCurrentContext(), s);
}

/* Sends "showpage" to the current context. */
void
PSshowpage(void)
{
    DPSshowpage(DPSGetCurrentContext());
}

/* Sends "stroke" to the current context. */
void
PSstroke(void)
{
    DPSstroke(DPSGetCurrentContext());
}

/* Sends "strokepath" to the current context. */
void
PSstrokepath(void)
{
    DPSstrokepath(DPSGetCurrentContext());
}

/* Sends "[ nums ops ] ueofill" to the current context. */
void
PSueofill(const char nums[], int n, const char ops[], int l)
{
    DPSueofill(DPSGetCurrentContext(), nums, n, ops, l);
}

/* Sends "[ nums ops ] ufill" to the current context. */
void
PSufill(const char nums[], int n, const char ops[], int l)
{
    DPSufill(DPSGetCurrentContext(), nums, n, ops, l);
}

/* Sends "[ nums ops ] ustroke" to the current context. */
void
PSustroke(const char nums[], int n, const char ops[], int l)
{
    DPSustroke(DPSGetCurrentContext(), nums, n, ops, l);
}

/* Sends "[ nums ops ] ustrokepath" to the current context. */
void
PSustrokepath(const char nums[], int n, const char ops[], int l)
{
    DPSustrokepath(DPSGetCurrentContext(), nums, n, ops, l);
}

/* Sends "x y c s widthshow" to the current context. */
void
PSwidthshow(float x, float y, int c, const char *s)
{
    DPSwidthshow(DPSGetCurrentContext(), x, y, c, s);
}

/* Sends "s numarray xshow" to the current context. */
void
PSxshow(const char *s, const float numarray[], int size)
{
    DPSxshow(DPSGetCurrentContext(), s, numarray, size);
}

/* Sends "s numarray xyshow" to the current context. */
void
PSxyshow(const char *s, const float numarray[], int size)
{
    DPSxyshow(DPSGetCurrentContext(), s, numarray, size);
}

/* Sends "s numarray yshow" to the current context. */
void
PSyshow(const char *s, const float numarray[], int size)
{
    DPSyshow(DPSGetCurrentContext(), s, numarray, size);
}

/* Sends "x y r angle1 angle2 arc" to the current context. */
void
PSarc(float x, float y, float r, float angle1, float angle2)
{
    DPSarc(DPSGetCurrentContext(), x, y, r, angle1, angle2);
}

/* Sends "x y r angle1 angle2 arcn" to the current context. */
void
PSarcn(float x, float y, float r, float angle1, float angle2)
{
    DPSarcn(DPSGetCurrentContext(), x, y, r, angle1, angle2);
}

/* Sends "x1 y1 x2 y2 r arct" to the current context. */
void
PSarct(float x1, float y1, float x2, float y2, float r)
{
    DPSarct(DPSGetCurrentContext(), x1, y1, x2, y2, r);
}

/* Sends "x1 y1 x2 y2 r arcto" and gets xt1, yt1, xt2 and yt2 to the current context. */
void
PSarcto(float x1, float y1, float x2, float y2, float r, float *xt1, float *yt1, float *xt2, float *yt2)
{
    DPSarcto(DPSGetCurrentContext(), x1, y1, x2, y2, r, xt1, yt1, xt2, yt2);
}

/* Sends "s b charpath" to the current context. */
void
PScharpath(const char *s, int b)
{
    DPScharpath(DPSGetCurrentContext(), s, b);
}

/* Sends "clip" to the current context. */
void
PSclip(void)
{
    DPSclip(DPSGetCurrentContext());
}

/* Sends "clippath" to the current context. */
void
PSclippath(void)
{
    DPSclippath(DPSGetCurrentContext());
}

/* Sends "closepath" to the current context. */
void
PSclosepath(void)
{
    DPSclosepath(DPSGetCurrentContext());
}

/* Sends "x1 y1 x2 y2 x3 y3 curveto" to the current context. */
void
PScurveto(float x1, float y1, float x2, float y2, float x3, float y3)
{
    DPScurveto(DPSGetCurrentContext(), x1, y1, x2, y2, x3, y3);
}

/* Sends "eoclip" to the current context. */
void
PSeoclip(void)
{
    DPSeoclip(DPSGetCurrentContext());
}

/* Sends "eoviewclip" to the current context. */
void
PSeoviewclip(void)
{
    DPSeoviewclip(DPSGetCurrentContext());
}

/* Sends "flattenpath" to the current context. */
void
PSflattenpath(void)
{
    DPSflattenpath(DPSGetCurrentContext());
}

/* Sends "initclip" to the current context. */
void
PSinitclip(void)
{
    DPSinitclip(DPSGetCurrentContext());
}

/* Sends "initviewclip" to the current context. */
void
PSinitviewclip(void)
{
    DPSinitviewclip(DPSGetCurrentContext());
}

/* Sends "x y lineto" to the current context. */
void
PSlineto(float x, float y)
{
    DPSlineto(DPSGetCurrentContext(), x, y);
}

/* Sends "x y moveto" to the current context. */
void
PSmoveto(float x, float y)
{
    DPSmoveto(DPSGetCurrentContext(), x, y);
}

/* Sends "newpath" to the current context. */
void
PSnewpath(void)
{
    DPSnewpath(DPSGetCurrentContext());
}

/* Sends "pathbbox" and gets llx, lly, urx and ury to the current context. */
void
PSpathbbox(float *llx, float *lly, float *urx, float *ury)
{
    DPSpathbbox(DPSGetCurrentContext(), llx, lly, urx, ury);
}

/* Sends "pathforall" to the current context. */
void
PSpathforall(void)
{
    DPSpathforall(DPSGetCurrentContext());
}

/* Sends "x1 y1 x2 y2 x3 y3 rcurveto" to the current context. */
void
PSrcurveto(float x1, float y1, float x2, float y2, float x3, float y3)
{
    DPSrcurveto(DPSGetCurrentContext(), x1, y1, x2, y2, x3, y3);
}

/* Sends "x y w h rectclip" to the current context. */
void
PSrectclip(float x, float y, float w, float h)
{
    DPSrectclip(DPSGetCurrentContext(), x, y, w, h);
}

/* Sends "x y w h rectviewclip" to the current context. */
void
PSrectviewclip(float x, float y, float w, float h)
{
    DPSrectviewclip(DPSGetCurrentContext(), x, y, w, h);
}

/* Sends "reversepath" to the current context. */
void
PSreversepath(void)
{
    DPSreversepath(DPSGetCurrentContext());
}

/* Sends "x y rlineto" to the current context. */
void
PSrlineto(float x, float y)
{
    DPSrlineto(DPSGetCurrentContext(), x, y);
}

/* Sends "x y rmoveto" to the current context. */
void
PSrmoveto(float x, float y)
{
    DPSrmoveto(DPSGetCurrentContext(), x, y);
}

/* Sends "llx lly urx ury setbbox" to the current context. */
void
PSsetbbox(float llx, float lly, float urx, float ury)
{
    DPSsetbbox(DPSGetCurrentContext(), llx, lly, urx, ury);
}

/* Sends "setucacheparams" to the current context. */
void
PSsetucacheparams(void)
{
    DPSsetucacheparams(DPSGetCurrentContext());
}

/* Sends "[ nums ops ] uappend" to the current context. */
void
PSuappend(const char nums[], int n, const char ops[], int l)
{
    DPSuappend(DPSGetCurrentContext(), nums, n, ops, l);
}

/* Sends "ucache" to the current context. */
void
PSucache(void)
{
    DPSucache(DPSGetCurrentContext());
}

/* Sends "ucachestatus" to the current context. */
void
PSucachestatus(void)
{
    DPSucachestatus(DPSGetCurrentContext());
}

/* Sends "b upath" to the current context. */
void
PSupath(int b)
{
    DPSupath(DPSGetCurrentContext(), b);
}

/* Sends "viewclip" to the current context. */
void
PSviewclip(void)
{
    DPSviewclip(DPSGetCurrentContext());
}

/* Sends "viewclippath" to the current context. */
void
PSviewclippath(void)
{
    DPSviewclippath(DPSGetCurrentContext());
}

/* Sends "bind" to the current context. */
void
PSbind(void)
{
    DPSbind(DPSGetCurrentContext());
}

/* Sends "countdictstack" and gets n to the current context. */
void
PScountdictstack(int *n)
{
    DPScountdictstack(DPSGetCurrentContext(), n);
}

/* Sends "countexecstack" and gets n to the current context. */
void
PScountexecstack(int *n)
{
    DPScountexecstack(DPSGetCurrentContext(), n);
}

/* Sends "currentdict" to the current context. */
void
PScurrentdict(void)
{
    DPScurrentdict(DPSGetCurrentContext());
}

/* Sends "currentpacking" and gets b to the current context. */
void
PScurrentpacking(int *b)
{
    DPScurrentpacking(DPSGetCurrentContext(), b);
}

/* Sends "currentshared" and gets b to the current context. */
void
PScurrentshared(int *b)
{
    DPScurrentshared(DPSGetCurrentContext(), b);
}

/* Sends "deviceinfo" to the current context. */
void
PSdeviceinfo(void)
{
    DPSdeviceinfo(DPSGetCurrentContext());
}

/* Sends "errordict" to the current context. */
void
PSerrordict(void)
{
    DPSerrordict(DPSGetCurrentContext());
}

/* Sends "exec" to the current context. */
void
PSexec(void)
{
    DPSexec(DPSGetCurrentContext());
}

/* Sends "prompt" to the current context. */
void
PSprompt(void)
{
    DPSprompt(DPSGetCurrentContext());
}

/* Sends "quit" to the current context. */
void
PSquit(void)
{
    DPSquit(DPSGetCurrentContext());
}

/* Sends "rand" to the current context. */
void
PSrand(void)
{
    DPSrand(DPSGetCurrentContext());
}

/* Sends "realtime" and gets i to the current context. */
void
PSrealtime(int *i)
{
    DPSrealtime(DPSGetCurrentContext(), i);
}

/* Sends "restore" to the current context. */
void
PSrestore(void)
{
    DPSrestore(DPSGetCurrentContext());
}

/* Sends "rrand" to the current context. */
void
PSrrand(void)
{
    DPSrrand(DPSGetCurrentContext());
}

/* Sends "filename run" to the current context. */
void
PSrun(const char *filename)
{
    DPSrun(DPSGetCurrentContext(), filename);
}

/* Sends "save" to the current context. */
void
PSsave(void)
{
    DPSsave(DPSGetCurrentContext());
}

/* Sends "b setpacking" to the current context. */
void
PSsetpacking(int b)
{
    DPSsetpacking(DPSGetCurrentContext(), b);
}

/* Sends "b setshared" to the current context. */
void
PSsetshared(int b)
{
    DPSsetshared(DPSGetCurrentContext(), b);
}

/* Sends "srand" to the current context. */
void
PSsrand(void)
{
    DPSsrand(DPSGetCurrentContext());
}

/* Sends "start" to the current context. */
void
PSstart(void)
{
    DPSstart(DPSGetCurrentContext());
}

/* Sends "type" to the current context. */
void
PStype(void)
{
    DPStype(DPSGetCurrentContext());
}

/* Sends "name undef" to the current context. */
void
PSundef(const char *name)
{
    DPSundef(DPSGetCurrentContext(), name);
}

/* Sends "usertime" and gets milliseconds to the current context. */
void
PSusertime(int *milliseconds)
{
    DPSusertime(DPSGetCurrentContext(), milliseconds);
}

/* Sends "version" and gets buf to the current context. */
void
PSversion(int bufsize, char buf[])
{
    DPSversion(DPSGetCurrentContext(), bufsize, buf);
}

/* Sends "code vmreclaim" to the current context. */
void
PSvmreclaim(int code)
{
    DPSvmreclaim(DPSGetCurrentContext(), code);
}

/* Sends "vmstatus" and gets level, used and maximum to the current context. */
void
PSvmstatus(int *level, int *used, int *maximum)
{
    DPSvmstatus(DPSGetCurrentContext(), level, used, maximum);
}

/* Sends "x y ineofill" and gets b to the current context. */
void
PSineofill(float x, float y, int *b)
{
    DPSineofill(DPSGetCurrentContext(), x, y, b);
}

/* Sends "x y infill" and gets b to the current context. */
void
PSinfill(float x, float y, int *b)
{
    DPSinfill(DPSGetCurrentContext(), x, y, b);
}

/* Sends "x y instroke" and gets b to the current context. */
void
PSinstroke(float x, float y, int *b)
{
    DPSinstroke(DPSGetCurrentContext(), x, y, b);
}

/* Sends "x y [ nums ops ] inueofill" and gets b to the current context. */
void
PSinueofill(float x, float y, const char nums[], int n, const char ops[], int l, int *b)
{
    DPSinueofill(DPSGetCurrentContext(), x, y, nums, n, ops, l, b);
}

/* Sends "x y [ nums ops ] inufill" and gets b to the current context. */
void
PSinufill(float x, float y, const char nums[], int n, const char ops[], int l, int *b)
{
    DPSinufill(DPSGetCurrentContext(), x, y, nums, n, ops, l, b);
}

/* Sends "x y [ nums ops ] inustroke" and gets b to the current context. */
void
PSinustroke(float x, float y, const char nums[], int n, const char ops[], int l, int *b)
{
    DPSinustroke(DPSGetCurrentContext(), x, y, nums, n, ops, l, b);
}

/* Sends "wtranslation" and gets x and y to the current context. */
void
PSwtranslation(float *x, float *y)
{
    DPSwtranslation(DPSGetCurrentContext(), x, y);
}

/* Sends "leftbracket" to the current context. */
void
PSleftbracket(void)
{
    DPSleftbracket(DPSGetCurrentContext());
}

/* Sends "rightbracket" to the current context. */
void
PSrightbracket(void)
{
    DPSrightbracket(DPSGetCurrentContext());
}

/* Sends "leftleft" to the current context. */
void
PSleftleft(void)
{
    DPSleftleft(DPSGetCurrentContext());
}

/* Sends "rightright" to the current context. */
void
PSrightright(void)
{
    DPSrightright(DPSGetCurrentContext());
}

/* Sends "s cshow" to the current context. */
void
PScshow(const char *s)
{
    DPScshow(DPSGetCurrentContext(), s);
}

/* Sends "currentcolor" to the current context. */
void
PScurrentcolor(void)
{
    DPScurrentcolor(DPSGetCurrentContext());
}

/* Sends "currentcolorrendering" to the current context. */
void
PScurrentcolorrendering(void)
{
    DPScurrentcolorrendering(DPSGetCurrentContext());
}

/* Sends "currentcolorspace" to the current context. */
void
PScurrentcolorspace(void)
{
    DPScurrentcolorspace(DPSGetCurrentContext());
}

/* Sends "dev currentdevparams" to the current context. */
void
PScurrentdevparams(const char *dev)
{
    DPScurrentdevparams(DPSGetCurrentContext(), dev);
}

/* Sends "currentglobal" and gets b to the current context. */
void
PScurrentglobal(int *b)
{
    DPScurrentglobal(DPSGetCurrentContext(), b);
}

/* Sends "currentoverprint" and gets b to the current context. */
void
PScurrentoverprint(int *b)
{
    DPScurrentoverprint(DPSGetCurrentContext(), b);
}

/* Sends "currentpagedevice" to the current context. */
void
PScurrentpagedevice(void)
{
    DPScurrentpagedevice(DPSGetCurrentContext());
}

/* Sends "currentsystemparams" to the current context. */
void
PScurrentsystemparams(void)
{
    DPScurrentsystemparams(DPSGetCurrentContext());
}

/* Sends "currentuserparams" to the current context. */
void
PScurrentuserparams(void)
{
    DPScurrentuserparams(DPSGetCurrentContext());
}

/* Sends "category defineresource" to the current context. */
void
PSdefineresource(const char *category)
{
    DPSdefineresource(DPSGetCurrentContext(), category);
}

/* Sends "execform" to the current context. */
void
PSexecform(void)
{
    DPSexecform(DPSGetCurrentContext());
}

/* Sends "filter" to the current context. */
void
PSfilter(void)
{
    DPSfilter(DPSGetCurrentContext());
}

/* Sends "key findencoding" to the current context. */
void
PSfindencoding(const char *key)
{
    DPSfindencoding(DPSGetCurrentContext(), key);
}

/* Sends "key category findresource" to the current context. */
void
PSfindresource(const char *key, const char *category)
{
    DPSfindresource(DPSGetCurrentContext(), key, category);
}

/* Sends "gcheck" and gets b to the current context. */
void
PSgcheck(int *b)
{
    DPSgcheck(DPSGetCurrentContext(), b);
}

/* Sends "globaldict" to the current context. */
void
PSglobaldict(void)
{
    DPSglobaldict(DPSGetCurrentContext());
}

/* Sends "GlobalFontDirectory" to the current context. */
void
PSGlobalFontDirectory(void)
{
    DPSGlobalFontDirectory(DPSGetCurrentContext());
}

/* Sends "name glyphshow" to the current context. */
void
PSglyphshow(const char *name)
{
    DPSglyphshow(DPSGetCurrentContext(), name);
}

/* Sends "languagelevel" and gets n to the current context. */
void
PSlanguagelevel(int *n)
{
    DPSlanguagelevel(DPSGetCurrentContext(), n);
}

/* Sends "makepattern" to the current context. */
void
PSmakepattern(void)
{
    DPSmakepattern(DPSGetCurrentContext());
}

/* Sends "product" to the current context. */
void
PSproduct(void)
{
    DPSproduct(DPSGetCurrentContext());
}

/* Sends "category resourceforall" to the current context. */
void
PSresourceforall(const char *category)
{
    DPSresourceforall(DPSGetCurrentContext(), category);
}

/* Sends "key category resourcestatus" and gets b to the current context. */
void
PSresourcestatus(const char *key, const char *category, int *b)
{
    DPSresourcestatus(DPSGetCurrentContext(), key, category, b);
}

/* Sends "revision" and gets n to the current context. */
void
PSrevision(int *n)
{
    DPSrevision(DPSGetCurrentContext(), n);
}

/* Sends "rootfont" to the current context. */
void
PSrootfont(void)
{
    DPSrootfont(DPSGetCurrentContext());
}

/* Sends "serialnumber" and gets n to the current context. */
void
PSserialnumber(int *n)
{
    DPSserialnumber(DPSGetCurrentContext(), n);
}

/* Sends "setcolor" to the current context. */
void
PSsetcolor(void)
{
    DPSsetcolor(DPSGetCurrentContext());
}

/* Sends "setcolorrendering" to the current context. */
void
PSsetcolorrendering(void)
{
    DPSsetcolorrendering(DPSGetCurrentContext());
}

/* Sends "setcolorspace" to the current context. */
void
PSsetcolorspace(void)
{
    DPSsetcolorspace(DPSGetCurrentContext());
}

/* Sends "setdevparams" to the current context. */
void
PSsetdevparams(void)
{
    DPSsetdevparams(DPSGetCurrentContext());
}

/* Sends "b setglobal" to the current context. */
void
PSsetglobal(int b)
{
    DPSsetglobal(DPSGetCurrentContext(), b);
}

/* Sends "b setoverprint" to the current context. */
void
PSsetoverprint(int b)
{
    DPSsetoverprint(DPSGetCurrentContext(), b);
}

/* Sends "setpagedevice" to the current context. */
void
PSsetpagedevice(void)
{
    DPSsetpagedevice(DPSGetCurrentContext());
}

/* Sends "patternDict setpattern" to the current context. */
void
PSsetpattern(int patternDict)
{
    DPSsetpattern(DPSGetCurrentContext(), patternDict);
}

/* Sends "setsystemparams" to the current context. */
void
PSsetsystemparams(void)
{
    DPSsetsystemparams(DPSGetCurrentContext());
}

/* Sends "setuserparams" to the current context. */
void
PSsetuserparams(void)
{
    DPSsetuserparams(DPSGetCurrentContext());
}

/* Sends "b password startjob" to the current context. */
void
PSstartjob(int b, const char *password)
{
    DPSstartjob(DPSGetCurrentContext(), b, password);
}

/* Sends "key category undefineresource" to the current context. */
void
PSundefineresource(const char *key, const char *category)
{
    DPSundefineresource(DPSGetCurrentContext(), key, category);
}

