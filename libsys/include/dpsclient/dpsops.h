/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Made by tools/gen-dpsclient.py from tools/dpsops.txt. Do not edit. */
/* The DPS wraps with an explicit context. */
#ifndef DPSOPS_H
#define DPSOPS_H

#include <dpsclient/dpsclient.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Sends "colorimage". */
extern void DPScolorimage(DPSContext ctxt);

/* Sends "currentblackgeneration". */
extern void DPScurrentblackgeneration(DPSContext ctxt);

/* Sends "currentcmykcolor" and gets c, m, y and k. */
extern void DPScurrentcmykcolor(DPSContext ctxt, float *c, float *m, float *y, float *k);

/* Sends "currentcolorscreen". */
extern void DPScurrentcolorscreen(DPSContext ctxt);

/* Sends "currentcolortransfer". */
extern void DPScurrentcolortransfer(DPSContext ctxt);

/* Sends "currentundercolorremoval". */
extern void DPScurrentundercolorremoval(DPSContext ctxt);

/* Sends "setblackgeneration". */
extern void DPSsetblackgeneration(DPSContext ctxt);

/* Sends "c m y k setcmykcolor". */
extern void DPSsetcmykcolor(DPSContext ctxt, float c, float m, float y, float k);

/* Sends "setcolorscreen". */
extern void DPSsetcolorscreen(DPSContext ctxt);

/* Sends "setcolortransfer". */
extern void DPSsetcolortransfer(DPSContext ctxt);

/* Sends "setundercolorremoval". */
extern void DPSsetundercolorremoval(DPSContext ctxt);

/* Sends "eq". */
extern void DPSeq(DPSContext ctxt);

/* Sends "exit". */
extern void DPSexit(DPSContext ctxt);

/* Sends "false". */
extern void DPSfalse(DPSContext ctxt);

/* Sends "for". */
extern void DPSfor(DPSContext ctxt);

/* Sends "forall". */
extern void DPSforall(DPSContext ctxt);

/* Sends "ge". */
extern void DPSge(DPSContext ctxt);

/* Sends "gt". */
extern void DPSgt(DPSContext ctxt);

/* Sends "if". */
extern void DPSif(DPSContext ctxt);

/* Sends "ifelse". */
extern void DPSifelse(DPSContext ctxt);

/* Sends "le". */
extern void DPSle(DPSContext ctxt);

/* Sends "loop". */
extern void DPSloop(DPSContext ctxt);

/* Sends "lt". */
extern void DPSlt(DPSContext ctxt);

/* Sends "ne". */
extern void DPSne(DPSContext ctxt);

/* Sends "not". */
extern void DPSnot(DPSContext ctxt);

/* Sends "or". */
extern void DPSor(DPSContext ctxt);

/* Sends "repeat". */
extern void DPSrepeat(DPSContext ctxt);

/* Sends "stop". */
extern void DPSstop(DPSContext ctxt);

/* Sends "stopped". */
extern void DPSstopped(DPSContext ctxt);

/* Sends "true". */
extern void DPStrue(DPSContext ctxt);

/* Sends "condition". */
extern void DPScondition(DPSContext ctxt);

/* Sends "currentcontext" and gets cid. */
extern void DPScurrentcontext(DPSContext ctxt, int *cid);

/* Sends "currentobjectformat" and gets code. */
extern void DPScurrentobjectformat(DPSContext ctxt, int *code);

/* Sends "i username defineusername". */
extern void DPSdefineusername(DPSContext ctxt, int i, const char *username);

/* Sends "defineuserobject". */
extern void DPSdefineuserobject(DPSContext ctxt);

/* Sends "detach". */
extern void DPSdetach(DPSContext ctxt);

/* Sends "index execuserobject". */
extern void DPSexecuserobject(DPSContext ctxt, int index);

/* Sends "fork". */
extern void DPSfork(DPSContext ctxt);

/* Sends "join". */
extern void DPSjoin(DPSContext ctxt);

/* Sends "lock". */
extern void DPSlock(DPSContext ctxt);

/* Sends "monitor". */
extern void DPSmonitor(DPSContext ctxt);

/* Sends "notify". */
extern void DPSnotify(DPSContext ctxt);

/* Sends "code setobjectformat". */
extern void DPSsetobjectformat(DPSContext ctxt, int code);

/* Sends "i setvmthreshold". */
extern void DPSsetvmthreshold(DPSContext ctxt, int i);

/* Sends "index undefineuserobject". */
extern void DPSundefineuserobject(DPSContext ctxt, int index);

/* Sends "userobject". */
extern void DPSuserobject(DPSContext ctxt);

/* Sends "wait". */
extern void DPSwait(DPSContext ctxt);

/* Sends "yield". */
extern void DPSyield(DPSContext ctxt);

/* Sends "aload". */
extern void DPSaload(DPSContext ctxt);

/* Sends "anchorsearch" and gets truth. */
extern void DPSanchorsearch(DPSContext ctxt, int *truth);

/* Sends "len array". */
extern void DPSarray(DPSContext ctxt, int len);

/* Sends "astore". */
extern void DPSastore(DPSContext ctxt);

/* Sends "begin". */
extern void DPSbegin(DPSContext ctxt);

/* Sends "clear". */
extern void DPSclear(DPSContext ctxt);

/* Sends "cleartomark". */
extern void DPScleartomark(DPSContext ctxt);

/* Sends "n copy". */
extern void DPScopy(DPSContext ctxt, int n);

/* Sends "count" and gets n. */
extern void DPScount(DPSContext ctxt, int *n);

/* Sends "counttomark" and gets n. */
extern void DPScounttomark(DPSContext ctxt, int *n);

/* Sends "cvi". */
extern void DPScvi(DPSContext ctxt);

/* Sends "cvlit". */
extern void DPScvlit(DPSContext ctxt);

/* Sends "cvn". */
extern void DPScvn(DPSContext ctxt);

/* Sends "cvr". */
extern void DPScvr(DPSContext ctxt);

/* Sends "cvrs". */
extern void DPScvrs(DPSContext ctxt);

/* Sends "cvs". */
extern void DPScvs(DPSContext ctxt);

/* Sends "cvx". */
extern void DPScvx(DPSContext ctxt);

/* Sends "def". */
extern void DPSdef(DPSContext ctxt);

/* Sends "len dict". */
extern void DPSdict(DPSContext ctxt, int len);

/* Sends "dictstack". */
extern void DPSdictstack(DPSContext ctxt);

/* Sends "dup". */
extern void DPSdup(DPSContext ctxt);

/* Sends "end". */
extern void DPSend(DPSContext ctxt);

/* Sends "exch". */
extern void DPSexch(DPSContext ctxt);

/* Sends "execstack". */
extern void DPSexecstack(DPSContext ctxt);

/* Sends "executeonly". */
extern void DPSexecuteonly(DPSContext ctxt);

/* Sends "get". */
extern void DPSget(DPSContext ctxt);

/* Sends "getinterval". */
extern void DPSgetinterval(DPSContext ctxt);

/* Sends "i index". */
extern void DPSindex(DPSContext ctxt, int i);

/* Sends "known" and gets b. */
extern void DPSknown(DPSContext ctxt, int *b);

/* Sends "length" and gets len. */
extern void DPSlength(DPSContext ctxt, int *len);

/* Sends "load". */
extern void DPSload(DPSContext ctxt);

/* Sends "mark". */
extern void DPSmark(DPSContext ctxt);

/* Sends "matrix". */
extern void DPSmatrix(DPSContext ctxt);

/* Sends "maxlength" and gets len. */
extern void DPSmaxlength(DPSContext ctxt, int *len);

/* Sends "noaccess". */
extern void DPSnoaccess(DPSContext ctxt);

/* Sends "null". */
extern void DPSnull(DPSContext ctxt);

/* Sends "packedarray". */
extern void DPSpackedarray(DPSContext ctxt);

/* Sends "pop". */
extern void DPSpop(DPSContext ctxt);

/* Sends "put". */
extern void DPSput(DPSContext ctxt);

/* Sends "putinterval". */
extern void DPSputinterval(DPSContext ctxt);

/* Sends "rcheck" and gets b. */
extern void DPSrcheck(DPSContext ctxt, int *b);

/* Sends "readonly". */
extern void DPSreadonly(DPSContext ctxt);

/* Sends "n j roll". */
extern void DPSroll(DPSContext ctxt, int n, int j);

/* Sends "scheck" and gets b. */
extern void DPSscheck(DPSContext ctxt, int *b);

/* Sends "search" and gets b. */
extern void DPSsearch(DPSContext ctxt, int *b);

/* Sends "shareddict". */
extern void DPSshareddict(DPSContext ctxt);

/* Sends "statusdict". */
extern void DPSstatusdict(DPSContext ctxt);

/* Sends "store". */
extern void DPSstore(DPSContext ctxt);

/* Sends "len string". */
extern void DPSstring(DPSContext ctxt, int len);

/* Sends "s stringwidth" and gets xp and yp. */
extern void DPSstringwidth(DPSContext ctxt, const char *s, float *xp, float *yp);

/* Sends "systemdict". */
extern void DPSsystemdict(DPSContext ctxt);

/* Sends "userdict". */
extern void DPSuserdict(DPSContext ctxt);

/* Sends "wcheck" and gets b. */
extern void DPSwcheck(DPSContext ctxt, int *b);

/* Sends "where" and gets b. */
extern void DPSwhere(DPSContext ctxt, int *b);

/* Sends "xcheck" and gets b. */
extern void DPSxcheck(DPSContext ctxt, int *b);

/* Sends "FontDirectory". */
extern void DPSFontDirectory(DPSContext ctxt);

/* Sends "ISOLatin1Encoding". */
extern void DPSISOLatin1Encoding(DPSContext ctxt);

/* Sends "SharedFontDirectory". */
extern void DPSSharedFontDirectory(DPSContext ctxt);

/* Sends "StandardEncoding". */
extern void DPSStandardEncoding(DPSContext ctxt);

/* Sends "cachestatus" and gets bsize, bmax and msize. */
extern void DPScachestatus(DPSContext ctxt, int *bsize, int *bmax, int *msize);

/* Sends "currentcacheparams". */
extern void DPScurrentcacheparams(DPSContext ctxt);

/* Sends "currentfont". */
extern void DPScurrentfont(DPSContext ctxt);

/* Sends "definefont". */
extern void DPSdefinefont(DPSContext ctxt);

/* Sends "name findfont". */
extern void DPSfindfont(DPSContext ctxt, const char *name);

/* Sends "makefont". */
extern void DPSmakefont(DPSContext ctxt);

/* Sends "size scalefont". */
extern void DPSscalefont(DPSContext ctxt, float size);

/* Sends "name scale selectfont". */
extern void DPSselectfont(DPSContext ctxt, const char *name, float scale);

/* Sends "wx wy llx lly urx ury setcachedevice". */
extern void DPSsetcachedevice(DPSContext ctxt, float wx, float wy, float llx, float lly, float urx, float ury);

/* Sends "n setcachelimit". */
extern void DPSsetcachelimit(DPSContext ctxt, float n);

/* Sends "setcacheparams". */
extern void DPSsetcacheparams(DPSContext ctxt);

/* Sends "wx wy setcharwidth". */
extern void DPSsetcharwidth(DPSContext ctxt, float wx, float wy);

/* Sends "f setfont". */
extern void DPSsetfont(DPSContext ctxt, int f);

/* Sends "name undefinefont". */
extern void DPSundefinefont(DPSContext ctxt, const char *name);

/* Sends "m concat". */
extern void DPSconcat(DPSContext ctxt, const float m[]);

/* Sends "currentdash". */
extern void DPScurrentdash(DPSContext ctxt);

/* Sends "currentflat" and gets flatness. */
extern void DPScurrentflat(DPSContext ctxt, float *flatness);

/* Sends "currentgray" and gets gray. */
extern void DPScurrentgray(DPSContext ctxt, float *gray);

/* Sends "gst currentgstate". */
extern void DPScurrentgstate(DPSContext ctxt, int gst);

/* Sends "currenthalftone". */
extern void DPScurrenthalftone(DPSContext ctxt);

/* Sends "currenthalftonephase" and gets x and y. */
extern void DPScurrenthalftonephase(DPSContext ctxt, float *x, float *y);

/* Sends "currenthsbcolor" and gets h, s and b. */
extern void DPScurrenthsbcolor(DPSContext ctxt, float *h, float *s, float *b);

/* Sends "currentlinecap" and gets linecap. */
extern void DPScurrentlinecap(DPSContext ctxt, int *linecap);

/* Sends "currentlinejoin" and gets linejoin. */
extern void DPScurrentlinejoin(DPSContext ctxt, int *linejoin);

/* Sends "currentlinewidth" and gets width. */
extern void DPScurrentlinewidth(DPSContext ctxt, float *width);

/* Sends "currentmatrix". */
extern void DPScurrentmatrix(DPSContext ctxt);

/* Sends "currentmiterlimit" and gets limit. */
extern void DPScurrentmiterlimit(DPSContext ctxt, float *limit);

/* Sends "currentpoint" and gets x and y. */
extern void DPScurrentpoint(DPSContext ctxt, float *x, float *y);

/* Sends "currentrgbcolor" and gets r, g and b. */
extern void DPScurrentrgbcolor(DPSContext ctxt, float *r, float *g, float *b);

/* Sends "currentscreen". */
extern void DPScurrentscreen(DPSContext ctxt);

/* Sends "currentstrokeadjust" and gets b. */
extern void DPScurrentstrokeadjust(DPSContext ctxt, int *b);

/* Sends "currenttransfer". */
extern void DPScurrenttransfer(DPSContext ctxt);

/* Sends "defaultmatrix". */
extern void DPSdefaultmatrix(DPSContext ctxt);

/* Sends "grestore". */
extern void DPSgrestore(DPSContext ctxt);

/* Sends "grestoreall". */
extern void DPSgrestoreall(DPSContext ctxt);

/* Sends "gsave". */
extern void DPSgsave(DPSContext ctxt);

/* Sends "gstate". */
extern void DPSgstate(DPSContext ctxt);

/* Sends "initgraphics". */
extern void DPSinitgraphics(DPSContext ctxt);

/* Sends "initmatrix". */
extern void DPSinitmatrix(DPSContext ctxt);

/* Sends "angle rotate". */
extern void DPSrotate(DPSContext ctxt, float angle);

/* Sends "x y scale". */
extern void DPSscale(DPSContext ctxt, float x, float y);

/* Sends "pat offset setdash". */
extern void DPSsetdash(DPSContext ctxt, const float pat[], int size, float offset);

/* Sends "flatness setflat". */
extern void DPSsetflat(DPSContext ctxt, float flatness);

/* Sends "gray setgray". */
extern void DPSsetgray(DPSContext ctxt, float gray);

/* Sends "gst setgstate". */
extern void DPSsetgstate(DPSContext ctxt, int gst);

/* Sends "sethalftone". */
extern void DPSsethalftone(DPSContext ctxt);

/* Sends "x y sethalftonephase". */
extern void DPSsethalftonephase(DPSContext ctxt, float x, float y);

/* Sends "h s b sethsbcolor". */
extern void DPSsethsbcolor(DPSContext ctxt, float h, float s, float b);

/* Sends "linecap setlinecap". */
extern void DPSsetlinecap(DPSContext ctxt, int linecap);

/* Sends "linejoin setlinejoin". */
extern void DPSsetlinejoin(DPSContext ctxt, int linejoin);

/* Sends "width setlinewidth". */
extern void DPSsetlinewidth(DPSContext ctxt, float width);

/* Sends "setmatrix". */
extern void DPSsetmatrix(DPSContext ctxt);

/* Sends "limit setmiterlimit". */
extern void DPSsetmiterlimit(DPSContext ctxt, float limit);

/* Sends "r g b setrgbcolor". */
extern void DPSsetrgbcolor(DPSContext ctxt, float r, float g, float b);

/* Sends "setscreen". */
extern void DPSsetscreen(DPSContext ctxt);

/* Sends "b setstrokeadjust". */
extern void DPSsetstrokeadjust(DPSContext ctxt, int b);

/* Sends "settransfer". */
extern void DPSsettransfer(DPSContext ctxt);

/* Sends "x y translate". */
extern void DPStranslate(DPSContext ctxt, float x, float y);

/* Sends "equals". */
extern void DPSequals(DPSContext ctxt);

/* Sends "equalsequals". */
extern void DPSequalsequals(DPSContext ctxt);

/* Sends "bytesavailable" and gets n. */
extern void DPSbytesavailable(DPSContext ctxt, int *n);

/* Sends "closefile". */
extern void DPSclosefile(DPSContext ctxt);

/* Sends "currentfile". */
extern void DPScurrentfile(DPSContext ctxt);

/* Sends "filename deletefile". */
extern void DPSdeletefile(DPSContext ctxt, const char *filename);

/* Sends "b echo". */
extern void DPSecho(DPSContext ctxt, int b);

/* Sends "name access file". */
extern void DPSfile(DPSContext ctxt, const char *name, const char *access);

/* Sends "filenameforall". */
extern void DPSfilenameforall(DPSContext ctxt);

/* Sends "fileposition" and gets pos. */
extern void DPSfileposition(DPSContext ctxt, int *pos);

/* Sends "flush". */
extern void DPSflush(DPSContext ctxt);

/* Sends "flushfile". */
extern void DPSflushfile(DPSContext ctxt);

/* Sends "print". */
extern void DPSprint(DPSContext ctxt);

/* Sends "tag printobject". */
extern void DPSprintobject(DPSContext ctxt, int tag);

/* Sends "pstack". */
extern void DPSpstack(DPSContext ctxt);

/* Sends "read" and gets b. */
extern void DPSread(DPSContext ctxt, int *b);

/* Sends "readhexstring" and gets b. */
extern void DPSreadhexstring(DPSContext ctxt, int *b);

/* Sends "readline" and gets b. */
extern void DPSreadline(DPSContext ctxt, int *b);

/* Sends "readstring" and gets b. */
extern void DPSreadstring(DPSContext ctxt, int *b);

/* Sends "old new renamefile". */
extern void DPSrenamefile(DPSContext ctxt, const char *old, const char *new);

/* Sends "resetfile". */
extern void DPSresetfile(DPSContext ctxt);

/* Sends "pos setfileposition". */
extern void DPSsetfileposition(DPSContext ctxt, int pos);

/* Sends "stack". */
extern void DPSstack(DPSContext ctxt);

/* Sends "status" and gets b. */
extern void DPSstatus(DPSContext ctxt, int *b);

/* Sends "token" and gets b. */
extern void DPStoken(DPSContext ctxt, int *b);

/* Sends "write". */
extern void DPSwrite(DPSContext ctxt);

/* Sends "writehexstring". */
extern void DPSwritehexstring(DPSContext ctxt);

/* Sends "tag writeobject". */
extern void DPSwriteobject(DPSContext ctxt, int tag);

/* Sends "writestring". */
extern void DPSwritestring(DPSContext ctxt);

/* Sends "abs". */
extern void DPSabs(DPSContext ctxt);

/* Sends "add". */
extern void DPSadd(DPSContext ctxt);

/* Sends "and". */
extern void DPSand(DPSContext ctxt);

/* Sends "atan". */
extern void DPSatan(DPSContext ctxt);

/* Sends "shift bitshift". */
extern void DPSbitshift(DPSContext ctxt, int shift);

/* Sends "ceiling". */
extern void DPSceiling(DPSContext ctxt);

/* Sends "cos". */
extern void DPScos(DPSContext ctxt);

/* Sends "div". */
extern void DPSdiv(DPSContext ctxt);

/* Sends "exp". */
extern void DPSexp(DPSContext ctxt);

/* Sends "floor". */
extern void DPSfloor(DPSContext ctxt);

/* Sends "idiv". */
extern void DPSidiv(DPSContext ctxt);

/* Sends "ln". */
extern void DPSln(DPSContext ctxt);

/* Sends "log". */
extern void DPSlog(DPSContext ctxt);

/* Sends "mod". */
extern void DPSmod(DPSContext ctxt);

/* Sends "mul". */
extern void DPSmul(DPSContext ctxt);

/* Sends "neg". */
extern void DPSneg(DPSContext ctxt);

/* Sends "round". */
extern void DPSround(DPSContext ctxt);

/* Sends "sin". */
extern void DPSsin(DPSContext ctxt);

/* Sends "sqrt". */
extern void DPSsqrt(DPSContext ctxt);

/* Sends "sub". */
extern void DPSsub(DPSContext ctxt);

/* Sends "truncate". */
extern void DPStruncate(DPSContext ctxt);

/* Sends "xor". */
extern void DPSxor(DPSContext ctxt);

/* Sends "concatmatrix". */
extern void DPSconcatmatrix(DPSContext ctxt);

/* Sends "x1 y1 dtransform" and gets x2 and y2. */
extern void DPSdtransform(DPSContext ctxt, float x1, float y1, float *x2, float *y2);

/* Sends "identmatrix". */
extern void DPSidentmatrix(DPSContext ctxt);

/* Sends "x1 y1 idtransform" and gets x2 and y2. */
extern void DPSidtransform(DPSContext ctxt, float x1, float y1, float *x2, float *y2);

/* Sends "invertmatrix". */
extern void DPSinvertmatrix(DPSContext ctxt);

/* Sends "x1 y1 itransform" and gets x2 and y2. */
extern void DPSitransform(DPSContext ctxt, float x1, float y1, float *x2, float *y2);

/* Sends "x1 y1 transform" and gets x2 and y2. */
extern void DPStransform(DPSContext ctxt, float x1, float y1, float *x2, float *y2);

/* Sends "banddevice". */
extern void DPSbanddevice(DPSContext ctxt);

/* Sends "framedevice". */
extern void DPSframedevice(DPSContext ctxt);

/* Sends "nulldevice". */
extern void DPSnulldevice(DPSContext ctxt);

/* Sends "renderbands". */
extern void DPSrenderbands(DPSContext ctxt);

/* Sends nothing and gets it. */
extern void DPSgetboolean(DPSContext ctxt, int *it);

/* Sends nothing and gets s. */
extern void DPSgetchararray(DPSContext ctxt, int size, char s[]);

/* Sends nothing and gets it. */
extern void DPSgetfloat(DPSContext ctxt, float *it);

/* Sends nothing and gets a. */
extern void DPSgetfloatarray(DPSContext ctxt, int size, float a[]);

/* Sends nothing and gets it. */
extern void DPSgetint(DPSContext ctxt, int *it);

/* Sends nothing and gets a. */
extern void DPSgetintarray(DPSContext ctxt, int size, int a[]);

/* Sends nothing and gets s. */
extern void DPSgetstring(DPSContext ctxt, char *s);

/* Sends "it". */
extern void DPSsendboolean(DPSContext ctxt, int it);

/* Sends "s". */
extern void DPSsendchararray(DPSContext ctxt, const char s[], int size);

/* Sends "it". */
extern void DPSsendfloat(DPSContext ctxt, float it);

/* Sends "a". */
extern void DPSsendfloatarray(DPSContext ctxt, const float a[], int size);

/* Sends "it". */
extern void DPSsendint(DPSContext ctxt, int it);

/* Sends "a". */
extern void DPSsendintarray(DPSContext ctxt, const int a[], int size);

/* Sends "s". */
extern void DPSsendstring(DPSContext ctxt, const char *s);

/* Sends "x y s ashow". */
extern void DPSashow(DPSContext ctxt, float x, float y, const char *s);

/* Sends "cx cy c ax ay s awidthshow". */
extern void DPSawidthshow(DPSContext ctxt, float cx, float cy, int c, float ax, float ay, const char *s);

/* Sends "copypage". */
extern void DPScopypage(DPSContext ctxt);

/* Sends "eofill". */
extern void DPSeofill(DPSContext ctxt);

/* Sends "erasepage". */
extern void DPSerasepage(DPSContext ctxt);

/* Sends "fill". */
extern void DPSfill(DPSContext ctxt);

/* Sends "image". */
extern void DPSimage(DPSContext ctxt);

/* Sends "imagemask". */
extern void DPSimagemask(DPSContext ctxt);

/* Sends "s kshow". */
extern void DPSkshow(DPSContext ctxt, const char *s);

/* Sends "x y w h rectfill". */
extern void DPSrectfill(DPSContext ctxt, float x, float y, float w, float h);

/* Sends "x y w h rectstroke". */
extern void DPSrectstroke(DPSContext ctxt, float x, float y, float w, float h);

/* Sends "s show". */
extern void DPSshow(DPSContext ctxt, const char *s);

/* Sends "showpage". */
extern void DPSshowpage(DPSContext ctxt);

/* Sends "stroke". */
extern void DPSstroke(DPSContext ctxt);

/* Sends "strokepath". */
extern void DPSstrokepath(DPSContext ctxt);

/* Sends "[ nums ops ] ueofill". */
extern void DPSueofill(DPSContext ctxt, const char nums[], int n, const char ops[], int l);

/* Sends "[ nums ops ] ufill". */
extern void DPSufill(DPSContext ctxt, const char nums[], int n, const char ops[], int l);

/* Sends "[ nums ops ] ustroke". */
extern void DPSustroke(DPSContext ctxt, const char nums[], int n, const char ops[], int l);

/* Sends "[ nums ops ] ustrokepath". */
extern void DPSustrokepath(DPSContext ctxt, const char nums[], int n, const char ops[], int l);

/* Sends "x y c s widthshow". */
extern void DPSwidthshow(DPSContext ctxt, float x, float y, int c, const char *s);

/* Sends "s numarray xshow". */
extern void DPSxshow(DPSContext ctxt, const char *s, const float numarray[], int size);

/* Sends "s numarray xyshow". */
extern void DPSxyshow(DPSContext ctxt, const char *s, const float numarray[], int size);

/* Sends "s numarray yshow". */
extern void DPSyshow(DPSContext ctxt, const char *s, const float numarray[], int size);

/* Sends "x y r angle1 angle2 arc". */
extern void DPSarc(DPSContext ctxt, float x, float y, float r, float angle1, float angle2);

/* Sends "x y r angle1 angle2 arcn". */
extern void DPSarcn(DPSContext ctxt, float x, float y, float r, float angle1, float angle2);

/* Sends "x1 y1 x2 y2 r arct". */
extern void DPSarct(DPSContext ctxt, float x1, float y1, float x2, float y2, float r);

/* Sends "x1 y1 x2 y2 r arcto" and gets xt1, yt1, xt2 and yt2. */
extern void DPSarcto(DPSContext ctxt, float x1, float y1, float x2, float y2, float r, float *xt1, float *yt1, float *xt2, float *yt2);

/* Sends "s b charpath". */
extern void DPScharpath(DPSContext ctxt, const char *s, int b);

/* Sends "clip". */
extern void DPSclip(DPSContext ctxt);

/* Sends "clippath". */
extern void DPSclippath(DPSContext ctxt);

/* Sends "closepath". */
extern void DPSclosepath(DPSContext ctxt);

/* Sends "x1 y1 x2 y2 x3 y3 curveto". */
extern void DPScurveto(DPSContext ctxt, float x1, float y1, float x2, float y2, float x3, float y3);

/* Sends "eoclip". */
extern void DPSeoclip(DPSContext ctxt);

/* Sends "eoviewclip". */
extern void DPSeoviewclip(DPSContext ctxt);

/* Sends "flattenpath". */
extern void DPSflattenpath(DPSContext ctxt);

/* Sends "initclip". */
extern void DPSinitclip(DPSContext ctxt);

/* Sends "initviewclip". */
extern void DPSinitviewclip(DPSContext ctxt);

/* Sends "x y lineto". */
extern void DPSlineto(DPSContext ctxt, float x, float y);

/* Sends "x y moveto". */
extern void DPSmoveto(DPSContext ctxt, float x, float y);

/* Sends "newpath". */
extern void DPSnewpath(DPSContext ctxt);

/* Sends "pathbbox" and gets llx, lly, urx and ury. */
extern void DPSpathbbox(DPSContext ctxt, float *llx, float *lly, float *urx, float *ury);

/* Sends "pathforall". */
extern void DPSpathforall(DPSContext ctxt);

/* Sends "x1 y1 x2 y2 x3 y3 rcurveto". */
extern void DPSrcurveto(DPSContext ctxt, float x1, float y1, float x2, float y2, float x3, float y3);

/* Sends "x y w h rectclip". */
extern void DPSrectclip(DPSContext ctxt, float x, float y, float w, float h);

/* Sends "x y w h rectviewclip". */
extern void DPSrectviewclip(DPSContext ctxt, float x, float y, float w, float h);

/* Sends "reversepath". */
extern void DPSreversepath(DPSContext ctxt);

/* Sends "x y rlineto". */
extern void DPSrlineto(DPSContext ctxt, float x, float y);

/* Sends "x y rmoveto". */
extern void DPSrmoveto(DPSContext ctxt, float x, float y);

/* Sends "llx lly urx ury setbbox". */
extern void DPSsetbbox(DPSContext ctxt, float llx, float lly, float urx, float ury);

/* Sends "setucacheparams". */
extern void DPSsetucacheparams(DPSContext ctxt);

/* Sends "[ nums ops ] uappend". */
extern void DPSuappend(DPSContext ctxt, const char nums[], int n, const char ops[], int l);

/* Sends "ucache". */
extern void DPSucache(DPSContext ctxt);

/* Sends "ucachestatus". */
extern void DPSucachestatus(DPSContext ctxt);

/* Sends "b upath". */
extern void DPSupath(DPSContext ctxt, int b);

/* Sends "viewclip". */
extern void DPSviewclip(DPSContext ctxt);

/* Sends "viewclippath". */
extern void DPSviewclippath(DPSContext ctxt);

/* Sends "bind". */
extern void DPSbind(DPSContext ctxt);

/* Sends "countdictstack" and gets n. */
extern void DPScountdictstack(DPSContext ctxt, int *n);

/* Sends "countexecstack" and gets n. */
extern void DPScountexecstack(DPSContext ctxt, int *n);

/* Sends "currentdict". */
extern void DPScurrentdict(DPSContext ctxt);

/* Sends "currentpacking" and gets b. */
extern void DPScurrentpacking(DPSContext ctxt, int *b);

/* Sends "currentshared" and gets b. */
extern void DPScurrentshared(DPSContext ctxt, int *b);

/* Sends "deviceinfo". */
extern void DPSdeviceinfo(DPSContext ctxt);

/* Sends "errordict". */
extern void DPSerrordict(DPSContext ctxt);

/* Sends "exec". */
extern void DPSexec(DPSContext ctxt);

/* Sends "prompt". */
extern void DPSprompt(DPSContext ctxt);

/* Sends "quit". */
extern void DPSquit(DPSContext ctxt);

/* Sends "rand". */
extern void DPSrand(DPSContext ctxt);

/* Sends "realtime" and gets i. */
extern void DPSrealtime(DPSContext ctxt, int *i);

/* Sends "restore". */
extern void DPSrestore(DPSContext ctxt);

/* Sends "rrand". */
extern void DPSrrand(DPSContext ctxt);

/* Sends "filename run". */
extern void DPSrun(DPSContext ctxt, const char *filename);

/* Sends "save". */
extern void DPSsave(DPSContext ctxt);

/* Sends "b setpacking". */
extern void DPSsetpacking(DPSContext ctxt, int b);

/* Sends "b setshared". */
extern void DPSsetshared(DPSContext ctxt, int b);

/* Sends "srand". */
extern void DPSsrand(DPSContext ctxt);

/* Sends "start". */
extern void DPSstart(DPSContext ctxt);

/* Sends "type". */
extern void DPStype(DPSContext ctxt);

/* Sends "name undef". */
extern void DPSundef(DPSContext ctxt, const char *name);

/* Sends "usertime" and gets milliseconds. */
extern void DPSusertime(DPSContext ctxt, int *milliseconds);

/* Sends "version" and gets buf. */
extern void DPSversion(DPSContext ctxt, int bufsize, char buf[]);

/* Sends "code vmreclaim". */
extern void DPSvmreclaim(DPSContext ctxt, int code);

/* Sends "vmstatus" and gets level, used and maximum. */
extern void DPSvmstatus(DPSContext ctxt, int *level, int *used, int *maximum);

/* Sends "x y ineofill" and gets b. */
extern void DPSineofill(DPSContext ctxt, float x, float y, int *b);

/* Sends "x y infill" and gets b. */
extern void DPSinfill(DPSContext ctxt, float x, float y, int *b);

/* Sends "x y instroke" and gets b. */
extern void DPSinstroke(DPSContext ctxt, float x, float y, int *b);

/* Sends "x y [ nums ops ] inueofill" and gets b. */
extern void DPSinueofill(DPSContext ctxt, float x, float y, const char nums[], int n, const char ops[], int l, int *b);

/* Sends "x y [ nums ops ] inufill" and gets b. */
extern void DPSinufill(DPSContext ctxt, float x, float y, const char nums[], int n, const char ops[], int l, int *b);

/* Sends "x y [ nums ops ] inustroke" and gets b. */
extern void DPSinustroke(DPSContext ctxt, float x, float y, const char nums[], int n, const char ops[], int l, int *b);

/* Sends "wtranslation" and gets x and y. */
extern void DPSwtranslation(DPSContext ctxt, float *x, float *y);

/* Sends "leftbracket". */
extern void DPSleftbracket(DPSContext ctxt);

/* Sends "rightbracket". */
extern void DPSrightbracket(DPSContext ctxt);

/* Sends "leftleft". */
extern void DPSleftleft(DPSContext ctxt);

/* Sends "rightright". */
extern void DPSrightright(DPSContext ctxt);

/* Sends "s cshow". */
extern void DPScshow(DPSContext ctxt, const char *s);

/* Sends "currentcolor". */
extern void DPScurrentcolor(DPSContext ctxt);

/* Sends "currentcolorrendering". */
extern void DPScurrentcolorrendering(DPSContext ctxt);

/* Sends "currentcolorspace". */
extern void DPScurrentcolorspace(DPSContext ctxt);

/* Sends "dev currentdevparams". */
extern void DPScurrentdevparams(DPSContext ctxt, const char *dev);

/* Sends "currentglobal" and gets b. */
extern void DPScurrentglobal(DPSContext ctxt, int *b);

/* Sends "currentoverprint" and gets b. */
extern void DPScurrentoverprint(DPSContext ctxt, int *b);

/* Sends "currentpagedevice". */
extern void DPScurrentpagedevice(DPSContext ctxt);

/* Sends "currentsystemparams". */
extern void DPScurrentsystemparams(DPSContext ctxt);

/* Sends "currentuserparams". */
extern void DPScurrentuserparams(DPSContext ctxt);

/* Sends "category defineresource". */
extern void DPSdefineresource(DPSContext ctxt, const char *category);

/* Sends "execform". */
extern void DPSexecform(DPSContext ctxt);

/* Sends "filter". */
extern void DPSfilter(DPSContext ctxt);

/* Sends "key findencoding". */
extern void DPSfindencoding(DPSContext ctxt, const char *key);

/* Sends "key category findresource". */
extern void DPSfindresource(DPSContext ctxt, const char *key, const char *category);

/* Sends "gcheck" and gets b. */
extern void DPSgcheck(DPSContext ctxt, int *b);

/* Sends "globaldict". */
extern void DPSglobaldict(DPSContext ctxt);

/* Sends "GlobalFontDirectory". */
extern void DPSGlobalFontDirectory(DPSContext ctxt);

/* Sends "name glyphshow". */
extern void DPSglyphshow(DPSContext ctxt, const char *name);

/* Sends "languagelevel" and gets n. */
extern void DPSlanguagelevel(DPSContext ctxt, int *n);

/* Sends "makepattern". */
extern void DPSmakepattern(DPSContext ctxt);

/* Sends "product". */
extern void DPSproduct(DPSContext ctxt);

/* Sends "category resourceforall". */
extern void DPSresourceforall(DPSContext ctxt, const char *category);

/* Sends "key category resourcestatus" and gets b. */
extern void DPSresourcestatus(DPSContext ctxt, const char *key, const char *category, int *b);

/* Sends "revision" and gets n. */
extern void DPSrevision(DPSContext ctxt, int *n);

/* Sends "rootfont". */
extern void DPSrootfont(DPSContext ctxt);

/* Sends "serialnumber" and gets n. */
extern void DPSserialnumber(DPSContext ctxt, int *n);

/* Sends "setcolor". */
extern void DPSsetcolor(DPSContext ctxt);

/* Sends "setcolorrendering". */
extern void DPSsetcolorrendering(DPSContext ctxt);

/* Sends "setcolorspace". */
extern void DPSsetcolorspace(DPSContext ctxt);

/* Sends "setdevparams". */
extern void DPSsetdevparams(DPSContext ctxt);

/* Sends "b setglobal". */
extern void DPSsetglobal(DPSContext ctxt, int b);

/* Sends "b setoverprint". */
extern void DPSsetoverprint(DPSContext ctxt, int b);

/* Sends "setpagedevice". */
extern void DPSsetpagedevice(DPSContext ctxt);

/* Sends "patternDict setpattern". */
extern void DPSsetpattern(DPSContext ctxt, int patternDict);

/* Sends "setsystemparams". */
extern void DPSsetsystemparams(DPSContext ctxt);

/* Sends "setuserparams". */
extern void DPSsetuserparams(DPSContext ctxt);

/* Sends "b password startjob". */
extern void DPSstartjob(DPSContext ctxt, int b, const char *password);

/* Sends "key category undefineresource". */
extern void DPSundefineresource(DPSContext ctxt, const char *key, const char *category);

#ifdef __cplusplus
}
#endif

#endif /* DPSOPS_H */
