/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Made by tools/gen-dpsclient.py from tools/dpsops.txt. Do not edit. */
/* The DPS wraps with an explicit context. */
#ifndef DPSWRAPS_H
#define DPSWRAPS_H

#include <dpsclient/dpsops.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Sends "hidecursor". */
extern void DPShidecursor(DPSContext ctxt);

/* Sends "showcursor". */
extern void DPSshowcursor(DPSContext ctxt);

/* Sends "obscurecursor". */
extern void DPSobscurecursor(DPSContext ctxt);

/* Sends "revealcursor". */
extern void DPSrevealcursor(DPSContext ctxt);

/* Sends "x y hotx hoty setcursor". */
extern void DPSsetcursor(DPSContext ctxt, float x, float y, float hotx, float hoty);

/* Sends "dx dy adjustcursor". */
extern void DPSadjustcursor(DPSContext ctxt, float dx, float dy);

/* Sends "winNum currentmouse" and gets x and y. */
extern void DPScurrentmouse(DPSContext ctxt, int winNum, float *x, float *y);

/* Sends "x y setmouse". */
extern void DPSsetmouse(DPSContext ctxt, float x, float y);

/* Sends "buttondown" and gets truth. */
extern void DPSbuttondown(DPSContext ctxt, int *truth);

/* Sends "rightbuttondown" and gets truth. */
extern void DPSrightbuttondown(DPSContext ctxt, int *truth);

/* Sends "eNum stilldown" and gets truth. */
extern void DPSstilldown(DPSContext ctxt, int eNum, int *truth);

/* Sends "eNum rightstilldown" and gets truth. */
extern void DPSrightstilldown(DPSContext ctxt, int eNum, int *truth);

/* Sends "printeventtimes". */
extern void DPSprinteventtimes(DPSContext ctxt);

/* Sends "initeventtimes". */
extern void DPSiniteventtimes(DPSContext ctxt);

/* Sends "type x y time flags win subtype data1 data2 context posteventbycontext" and gets success. */
extern void DPSposteventbycontext(DPSContext ctxt, int type, float x, float y, int time, int flags, int win, int subtype, int data1, int data2, int context, int *success);

/* Sends "flag setflushexposures". */
extern void DPSsetflushexposures(DPSContext ctxt, int flag);

/* Sends "flag setwaitcursorenabled". */
extern void DPSsetwaitcursorenabled(DPSContext ctxt, int flag);

/* Sends "currentwaitcursorenabled" and gets flag. */
extern void DPScurrentwaitcursorenabled(DPSContext ctxt, int *flag);

/* Sends "cntxt setactiveapp". */
extern void DPSsetactiveapp(DPSContext ctxt, int cntxt);

/* Sends "currentactiveapp" and gets cntxt. */
extern void DPScurrentactiveapp(DPSContext ctxt, int *cntxt);

/* Sends "osname" and gets str. */
extern void DPSosname(DPSContext ctxt, int size, char str[]);

/* Sends "ostype" and gets result. */
extern void DPSostype(DPSContext ctxt, int *result);

/* Sends "nextrelease" and gets result. */
extern void DPSnextrelease(DPSContext ctxt, int size, char result[]);

/* Sends "currentrusage" and gets now, uTime, sTime, msgSend, msgRcv, nSignals, nVCSw and nIvCSw. */
extern void DPScurrentrusage(DPSContext ctxt, float *now, float *uTime, float *sTime, int *msgSend, int *msgRcv, int *nSignals, int *nVCSw, int *nIvCSw);

/* Sends "name priority playsound". */
extern void DPSplaysound(DPSContext ctxt, const char *name, int priority);

/* Sends "cleardictstack". */
extern void DPScleardictstack(DPSContext ctxt);

/* Sends "currentuser" and gets uid and gid. */
extern void DPScurrentuser(DPSContext ctxt, int *uid, int *gid);

/* Sends "flag setwriteblock". */
extern void DPSsetwriteblock(DPSContext ctxt, int flag);

/* Sends "currentwriteblock" and gets flag. */
extern void DPScurrentwriteblock(DPSContext ctxt, int *flag);

/* Sends "w h bbox matrix host port pixelDict machportdevice". */
extern void DPSmachportdevice(DPSContext ctxt, int w, int h, const int bbox[], int bboxSize, const float matrix[], const char *host, const char *port, const char *pixelDict);

/* Sends "countframebuffers" and gets count. */
extern void DPScountframebuffers(DPSContext ctxt, int *count);

/* Sends "index nameLen string framebuffer" and gets name, slot, unit, ROMid, x, y, w, h and depth. */
extern void DPSframebuffer(DPSContext ctxt, int index, int nameLen, char name[], int *slot, int *unit, int *ROMid, int *x, int *y, int *w, int *h, int *depth);

/* Sends "setframebuffertransfer". */
extern void DPSsetframebuffertransfer(DPSContext ctxt);

/* Sends "currentframebuffertransfer". */
extern void DPScurrentframebuffertransfer(DPSContext ctxt);

/* Sends "x y w h type window" and gets num. */
extern void DPSwindow(DPSContext ctxt, float x, float y, float w, float h, int type, int *num);

/* Sends "num termwindow". */
extern void DPStermwindow(DPSContext ctxt, int num);

/* Sends "num windowdevice". */
extern void DPSwindowdevice(DPSContext ctxt, int num);

/* Sends "num windowdeviceround". */
extern void DPSwindowdeviceround(DPSContext ctxt, int num);

/* Sends "currentwindow" and gets num. */
extern void DPScurrentwindow(DPSContext ctxt, int *num);

/* Sends "flushgraphics". */
extern void DPSflushgraphics(DPSContext ctxt);

/* Sends "op otherWin winNum orderwindow". */
extern void DPSorderwindow(DPSContext ctxt, int op, int otherWin, int winNum);

/* Sends "x y num movewindow". */
extern void DPSmovewindow(DPSContext ctxt, float x, float y, int num);

/* Sends "x y w h win placewindow". */
extern void DPSplacewindow(DPSContext ctxt, float x, float y, float w, float h, int win);

/* Sends "frontwindow" and gets num. */
extern void DPSfrontwindow(DPSContext ctxt, int *num);

/* Sends "x y op otherWin findwindow" and gets lx, ly, winFound and didFind. */
extern void DPSfindwindow(DPSContext ctxt, float x, float y, int op, int otherWin, float *lx, float *ly, int *winFound, int *didFind);

/* Sends "num currentwindowbounds" and gets x, y, w and h. */
extern void DPScurrentwindowbounds(DPSContext ctxt, int num, float *x, float *y, float *w, float *h);

/* Sends "mask num seteventmask". */
extern void DPSseteventmask(DPSContext ctxt, int mask, int num);

/* Sends "num currenteventmask" and gets mask. */
extern void DPScurrenteventmask(DPSContext ctxt, int num, int *mask);

/* Sends "setexposurecolor". */
extern void DPSsetexposurecolor(DPSContext ctxt);

/* Sends "truth num setsendexposed". */
extern void DPSsetsendexposed(DPSContext ctxt, int truth, int num);

/* Sends "truth num setautofill". */
extern void DPSsetautofill(DPSContext ctxt, int truth, int num);

/* Sends "num setwindowdict". */
extern void DPSsetwindowdict(DPSContext ctxt, int num);

/* Sends "num currentwindowdict". */
extern void DPScurrentwindowdict(DPSContext ctxt, int num);

/* Sends "win currentwindowalpha" and gets alpha. */
extern void DPScurrentwindowalpha(DPSContext ctxt, int win, int *alpha);

/* Sends "context countscreenlist" and gets count. */
extern void DPScountscreenlist(DPSContext ctxt, int context, int *count);

/* Sends "count array context screenlist" and gets windows. */
extern void DPSscreenlist(DPSContext ctxt, int context, int count, int windows[]);

/* Sends "win currentdeviceinfo" and gets minbps, maxbps and color. */
extern void DPScurrentdeviceinfo(DPSContext ctxt, int win, int *minbps, int *maxbps, int *color);

/* Sends "owner win setowner". */
extern void DPSsetowner(DPSContext ctxt, int owner, int win);

/* Sends "win currentowner" and gets owner. */
extern void DPScurrentowner(DPSContext ctxt, int win, int *owner);

/* Sends "x y basetoscreen" and gets xp and yp. */
extern void DPSbasetoscreen(DPSContext ctxt, float x, float y, float *xp, float *yp);

/* Sends "x y basetocurrent" and gets xp and yp. */
extern void DPSbasetocurrent(DPSContext ctxt, float x, float y, float *xp, float *yp);

/* Sends "x y screentocurrent" and gets xp and yp. */
extern void DPSscreentocurrent(DPSContext ctxt, float x, float y, float *xp, float *yp);

/* Sends "x y screentobase" and gets xp and yp. */
extern void DPSscreentobase(DPSContext ctxt, float x, float y, float *xp, float *yp);

/* Sends "x y currenttoscreen" and gets xp and yp. */
extern void DPScurrenttoscreen(DPSContext ctxt, float x, float y, float *xp, float *yp);

/* Sends "x y currenttobase" and gets xp and yp. */
extern void DPScurrenttobase(DPSContext ctxt, float x, float y, float *xp, float *yp);

/* Sends "level win dumpwindow". */
extern void DPSdumpwindow(DPSContext ctxt, int level, int win);

/* Sends "level context dumpwindows". */
extern void DPSdumpwindows(DPSContext ctxt, int level, int context);

/* Sends "type win setwindowtype". */
extern void DPSsetwindowtype(DPSContext ctxt, int type, int win);

/* Sends "level win setwindowlevel". */
extern void DPSsetwindowlevel(DPSContext ctxt, int level, int win);

/* Sends "win currentwindowlevel" and gets level. */
extern void DPScurrentwindowlevel(DPSContext ctxt, int win, int *level);

/* Sends "context countwindowlist" and gets count. */
extern void DPScountwindowlist(DPSContext ctxt, int context, int *count);

/* Sends "count array context windowlist" and gets windows. */
extern void DPSwindowlist(DPSContext ctxt, int context, int count, int windows[]);

/* Sends "limit win setwindowdepthlimit". */
extern void DPSsetwindowdepthlimit(DPSContext ctxt, int limit, int win);

/* Sends "win currentwindowdepthlimit" and gets limit. */
extern void DPScurrentwindowdepthlimit(DPSContext ctxt, int win, int *limit);

/* Sends "win currentwindowdepth" and gets depth. */
extern void DPScurrentwindowdepth(DPSContext ctxt, int win, int *depth);

/* Sends "limit setdefaultdepthlimit". */
extern void DPSsetdefaultdepthlimit(DPSContext ctxt, int limit);

/* Sends "currentdefaultdepthlimit" and gets limit. */
extern void DPScurrentdefaultdepthlimit(DPSContext ctxt, int *limit);

/* Sends "win setshowpageprocedure". */
extern void DPSsetshowpageprocedure(DPSContext ctxt, int win);

/* Sends "currentshowpageprocedure". */
extern void DPScurrentshowpageprocedure(DPSContext ctxt);

/* Sends "x y w h leftreqd rightreqd in userData tNum gstateNum settrackingrect". */
extern void DPSsettrackingrect(DPSContext ctxt, float x, float y, float w, float h, int leftreqd, int rightreqd, int in, int userData, int tNum, int gstateNum);

/* Sends "nrectnum gstateNum cleartrackingrect". */
extern void DPScleartrackingrect(DPSContext ctxt, int nrectnum, int gstateNum);

/* Sends "newinstance". */
extern void DPSnewinstance(DPSContext ctxt);

/* Sends "x y w h hideinstance". */
extern void DPShideinstance(DPSContext ctxt, float x, float y, float w, float h);

/* Sends "truth setinstance". */
extern void DPSsetinstance(DPSContext ctxt, int truth);

/* Sends "x y w h gstateNum dx dy op composite". */
extern void DPScomposite(DPSContext ctxt, float x, float y, float w, float h, int gstateNum, float dx, float dy, int op);

/* Sends "x y w h op compositerect". */
extern void DPScompositerect(DPSContext ctxt, float x, float y, float w, float h, int op);

/* Sends "x y w h gstateNum dx dy delta dissolve". */
extern void DPSdissolve(DPSContext ctxt, float x, float y, float w, float h, int gstateNum, float dx, float dy, float delta);

/* Sends "x y w h sizeimage" and gets dw, dh, depth, m, multiproc and numColors. */
extern void DPSsizeimage(DPSContext ctxt, float x, float y, float w, float h, int *dw, int *dh, int *depth, float m[], int *multiproc, int *numColors);

/* Sends "readimage". */
extern void DPSreadimage(DPSContext ctxt);

/* Sends "alphaimage". */
extern void DPSalphaimage(DPSContext ctxt);

/* Sends "a setalpha". */
extern void DPSsetalpha(DPSContext ctxt, float a);

/* Sends "currentalpha" and gets alpha. */
extern void DPScurrentalpha(DPSContext ctxt, float *alpha);

#ifdef __cplusplus
}
#endif

#endif /* DPSWRAPS_H */
