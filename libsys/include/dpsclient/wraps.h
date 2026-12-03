/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Made by tools/gen-dpsclient.py from tools/dpsops.txt. Do not edit. */
/* The PS wraps for the current context. */
#ifndef WRAPS_H
#define WRAPS_H

#include <dpsclient/psops.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Sends "hidecursor". */
extern void PShidecursor(void);

/* Sends "showcursor". */
extern void PSshowcursor(void);

/* Sends "obscurecursor". */
extern void PSobscurecursor(void);

/* Sends "revealcursor". */
extern void PSrevealcursor(void);

/* Sends "x y hotx hoty setcursor". */
extern void PSsetcursor(float x, float y, float hotx, float hoty);

/* Sends "dx dy adjustcursor". */
extern void PSadjustcursor(float dx, float dy);

/* Sends "winNum currentmouse" and gets x and y. */
extern void PScurrentmouse(int winNum, float *x, float *y);

/* Sends "x y setmouse". */
extern void PSsetmouse(float x, float y);

/* Sends "buttondown" and gets truth. */
extern void PSbuttondown(int *truth);

/* Sends "rightbuttondown" and gets truth. */
extern void PSrightbuttondown(int *truth);

/* Sends "eNum stilldown" and gets truth. */
extern void PSstilldown(int eNum, int *truth);

/* Sends "eNum rightstilldown" and gets truth. */
extern void PSrightstilldown(int eNum, int *truth);

/* Sends "printeventtimes". */
extern void PSprinteventtimes(void);

/* Sends "initeventtimes". */
extern void PSiniteventtimes(void);

/* Sends "type x y time flags win subtype data1 data2 context posteventbycontext" and gets success. */
extern void PSposteventbycontext(int type, float x, float y, int time, int flags, int win, int subtype, int data1, int data2, int context, int *success);

/* Sends "flag setflushexposures". */
extern void PSsetflushexposures(int flag);

/* Sends "flag setwaitcursorenabled". */
extern void PSsetwaitcursorenabled(int flag);

/* Sends "currentwaitcursorenabled" and gets flag. */
extern void PScurrentwaitcursorenabled(int *flag);

/* Sends "cntxt setactiveapp". */
extern void PSsetactiveapp(int cntxt);

/* Sends "currentactiveapp" and gets cntxt. */
extern void PScurrentactiveapp(int *cntxt);

/* Sends "osname" and gets str. */
extern void PSosname(int size, char str[]);

/* Sends "ostype" and gets result. */
extern void PSostype(int *result);

/* Sends "nextrelease" and gets result. */
extern void PSnextrelease(int size, char result[]);

/* Sends "currentrusage" and gets now, uTime, sTime, msgSend, msgRcv, nSignals, nVCSw and nIvCSw. */
extern void PScurrentrusage(float *now, float *uTime, float *sTime, int *msgSend, int *msgRcv, int *nSignals, int *nVCSw, int *nIvCSw);

/* Sends "name priority playsound". */
extern void PSplaysound(const char *name, int priority);

/* Sends "cleardictstack". */
extern void PScleardictstack(void);

/* Sends "currentuser" and gets uid and gid. */
extern void PScurrentuser(int *uid, int *gid);

/* Sends "flag setwriteblock". */
extern void PSsetwriteblock(int flag);

/* Sends "currentwriteblock" and gets flag. */
extern void PScurrentwriteblock(int *flag);

/* Sends "w h bbox matrix host port pixelDict machportdevice". */
extern void PSmachportdevice(int w, int h, const int bbox[], int bboxSize, const float matrix[], const char *host, const char *port, const char *pixelDict);

/* Sends "countframebuffers" and gets count. */
extern void PScountframebuffers(int *count);

/* Sends "index nameLen string framebuffer" and gets name, slot, unit, ROMid, x, y, w, h and depth. */
extern void PSframebuffer(int index, int nameLen, char name[], int *slot, int *unit, int *ROMid, int *x, int *y, int *w, int *h, int *depth);

/* Sends "setframebuffertransfer". */
extern void PSsetframebuffertransfer(void);

/* Sends "currentframebuffertransfer". */
extern void PScurrentframebuffertransfer(void);

/* Sends "x y w h type window" and gets num. */
extern void PSwindow(float x, float y, float w, float h, int type, int *num);

/* Sends "num termwindow". */
extern void PStermwindow(int num);

/* Sends "num windowdevice". */
extern void PSwindowdevice(int num);

/* Sends "num windowdeviceround". */
extern void PSwindowdeviceround(int num);

/* Sends "currentwindow" and gets num. */
extern void PScurrentwindow(int *num);

/* Sends "flushgraphics". */
extern void PSflushgraphics(void);

/* Sends "op otherWin winNum orderwindow". */
extern void PSorderwindow(int op, int otherWin, int winNum);

/* Sends "x y num movewindow". */
extern void PSmovewindow(float x, float y, int num);

/* Sends "x y w h win placewindow". */
extern void PSplacewindow(float x, float y, float w, float h, int win);

/* Sends "frontwindow" and gets num. */
extern void PSfrontwindow(int *num);

/* Sends "x y op otherWin findwindow" and gets lx, ly, winFound and didFind. */
extern void PSfindwindow(float x, float y, int op, int otherWin, float *lx, float *ly, int *winFound, int *didFind);

/* Sends "num currentwindowbounds" and gets x, y, w and h. */
extern void PScurrentwindowbounds(int num, float *x, float *y, float *w, float *h);

/* Sends "mask num seteventmask". */
extern void PSseteventmask(int mask, int num);

/* Sends "num currenteventmask" and gets mask. */
extern void PScurrenteventmask(int num, int *mask);

/* Sends "setexposurecolor". */
extern void PSsetexposurecolor(void);

/* Sends "truth num setsendexposed". */
extern void PSsetsendexposed(int truth, int num);

/* Sends "truth num setautofill". */
extern void PSsetautofill(int truth, int num);

/* Sends "num setwindowdict". */
extern void PSsetwindowdict(int num);

/* Sends "num currentwindowdict". */
extern void PScurrentwindowdict(int num);

/* Sends "win currentwindowalpha" and gets alpha. */
extern void PScurrentwindowalpha(int win, int *alpha);

/* Sends "context countscreenlist" and gets count. */
extern void PScountscreenlist(int context, int *count);

/* Sends "count array context screenlist" and gets windows. */
extern void PSscreenlist(int context, int count, int windows[]);

/* Sends "win currentdeviceinfo" and gets minbps, maxbps and color. */
extern void PScurrentdeviceinfo(int win, int *minbps, int *maxbps, int *color);

/* Sends "owner win setowner". */
extern void PSsetowner(int owner, int win);

/* Sends "win currentowner" and gets owner. */
extern void PScurrentowner(int win, int *owner);

/* Sends "x y basetoscreen" and gets xp and yp. */
extern void PSbasetoscreen(float x, float y, float *xp, float *yp);

/* Sends "x y basetocurrent" and gets xp and yp. */
extern void PSbasetocurrent(float x, float y, float *xp, float *yp);

/* Sends "x y screentocurrent" and gets xp and yp. */
extern void PSscreentocurrent(float x, float y, float *xp, float *yp);

/* Sends "x y screentobase" and gets xp and yp. */
extern void PSscreentobase(float x, float y, float *xp, float *yp);

/* Sends "x y currenttoscreen" and gets xp and yp. */
extern void PScurrenttoscreen(float x, float y, float *xp, float *yp);

/* Sends "x y currenttobase" and gets xp and yp. */
extern void PScurrenttobase(float x, float y, float *xp, float *yp);

/* Sends "level win dumpwindow". */
extern void PSdumpwindow(int level, int win);

/* Sends "level context dumpwindows". */
extern void PSdumpwindows(int level, int context);

/* Sends "type win setwindowtype". */
extern void PSsetwindowtype(int type, int win);

/* Sends "level win setwindowlevel". */
extern void PSsetwindowlevel(int level, int win);

/* Sends "win currentwindowlevel" and gets level. */
extern void PScurrentwindowlevel(int win, int *level);

/* Sends "context countwindowlist" and gets count. */
extern void PScountwindowlist(int context, int *count);

/* Sends "count array context windowlist" and gets windows. */
extern void PSwindowlist(int context, int count, int windows[]);

/* Sends "limit win setwindowdepthlimit". */
extern void PSsetwindowdepthlimit(int limit, int win);

/* Sends "win currentwindowdepthlimit" and gets limit. */
extern void PScurrentwindowdepthlimit(int win, int *limit);

/* Sends "win currentwindowdepth" and gets depth. */
extern void PScurrentwindowdepth(int win, int *depth);

/* Sends "limit setdefaultdepthlimit". */
extern void PSsetdefaultdepthlimit(int limit);

/* Sends "currentdefaultdepthlimit" and gets limit. */
extern void PScurrentdefaultdepthlimit(int *limit);

/* Sends "win setshowpageprocedure". */
extern void PSsetshowpageprocedure(int win);

/* Sends "currentshowpageprocedure". */
extern void PScurrentshowpageprocedure(void);

/* Sends "x y w h leftreqd rightreqd in userData tNum gstateNum settrackingrect". */
extern void PSsettrackingrect(float x, float y, float w, float h, int leftreqd, int rightreqd, int in, int userData, int tNum, int gstateNum);

/* Sends "nrectnum gstateNum cleartrackingrect". */
extern void PScleartrackingrect(int nrectnum, int gstateNum);

/* Sends "newinstance". */
extern void PSnewinstance(void);

/* Sends "x y w h hideinstance". */
extern void PShideinstance(float x, float y, float w, float h);

/* Sends "truth setinstance". */
extern void PSsetinstance(int truth);

/* Sends "x y w h gstateNum dx dy op composite". */
extern void PScomposite(float x, float y, float w, float h, int gstateNum, float dx, float dy, int op);

/* Sends "x y w h op compositerect". */
extern void PScompositerect(float x, float y, float w, float h, int op);

/* Sends "x y w h gstateNum dx dy delta dissolve". */
extern void PSdissolve(float x, float y, float w, float h, int gstateNum, float dx, float dy, float delta);

/* Sends "x y w h sizeimage" and gets dw, dh, depth, m, multiproc and numColors. */
extern void PSsizeimage(float x, float y, float w, float h, int *dw, int *dh, int *depth, float m[], int *multiproc, int *numColors);

/* Sends "readimage". */
extern void PSreadimage(void);

/* Sends "alphaimage". */
extern void PSalphaimage(void);

/* Sends "a setalpha". */
extern void PSsetalpha(float a);

/* Sends "currentalpha" and gets alpha. */
extern void PScurrentalpha(float *alpha);

#ifdef __cplusplus
}
#endif

#endif /* WRAPS_H */
