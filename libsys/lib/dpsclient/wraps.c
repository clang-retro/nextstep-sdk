/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Made by tools/gen-dpsclient.py from tools/dpsops.txt. Do not edit. */
#include <dpsclient/wraps.h>
#include <dpsclient/dpswraps.h>

/* Sends "hidecursor" to the current context. */
void
PShidecursor(void)
{
    DPShidecursor(DPSGetCurrentContext());
}

/* Sends "showcursor" to the current context. */
void
PSshowcursor(void)
{
    DPSshowcursor(DPSGetCurrentContext());
}

/* Sends "obscurecursor" to the current context. */
void
PSobscurecursor(void)
{
    DPSobscurecursor(DPSGetCurrentContext());
}

/* Sends "revealcursor" to the current context. */
void
PSrevealcursor(void)
{
    DPSrevealcursor(DPSGetCurrentContext());
}

/* Sends "x y hotx hoty setcursor" to the current context. */
void
PSsetcursor(float x, float y, float hotx, float hoty)
{
    DPSsetcursor(DPSGetCurrentContext(), x, y, hotx, hoty);
}

/* Sends "dx dy adjustcursor" to the current context. */
void
PSadjustcursor(float dx, float dy)
{
    DPSadjustcursor(DPSGetCurrentContext(), dx, dy);
}

/* Sends "winNum currentmouse" and gets x and y to the current context. */
void
PScurrentmouse(int winNum, float *x, float *y)
{
    DPScurrentmouse(DPSGetCurrentContext(), winNum, x, y);
}

/* Sends "x y setmouse" to the current context. */
void
PSsetmouse(float x, float y)
{
    DPSsetmouse(DPSGetCurrentContext(), x, y);
}

/* Sends "buttondown" and gets truth to the current context. */
void
PSbuttondown(int *truth)
{
    DPSbuttondown(DPSGetCurrentContext(), truth);
}

/* Sends "rightbuttondown" and gets truth to the current context. */
void
PSrightbuttondown(int *truth)
{
    DPSrightbuttondown(DPSGetCurrentContext(), truth);
}

/* Sends "eNum stilldown" and gets truth to the current context. */
void
PSstilldown(int eNum, int *truth)
{
    DPSstilldown(DPSGetCurrentContext(), eNum, truth);
}

/* Sends "eNum rightstilldown" and gets truth to the current context. */
void
PSrightstilldown(int eNum, int *truth)
{
    DPSrightstilldown(DPSGetCurrentContext(), eNum, truth);
}

/* Sends "printeventtimes" to the current context. */
void
PSprinteventtimes(void)
{
    DPSprinteventtimes(DPSGetCurrentContext());
}

/* Sends "initeventtimes" to the current context. */
void
PSiniteventtimes(void)
{
    DPSiniteventtimes(DPSGetCurrentContext());
}

/* Sends "type x y time flags win subtype data1 data2 context posteventbycontext" and gets success to the current context. */
void
PSposteventbycontext(int type, float x, float y, int time, int flags, int win, int subtype, int data1, int data2, int context, int *success)
{
    DPSposteventbycontext(DPSGetCurrentContext(), type, x, y, time, flags, win, subtype, data1, data2, context, success);
}

/* Sends "flag setflushexposures" to the current context. */
void
PSsetflushexposures(int flag)
{
    DPSsetflushexposures(DPSGetCurrentContext(), flag);
}

/* Sends "flag setwaitcursorenabled" to the current context. */
void
PSsetwaitcursorenabled(int flag)
{
    DPSsetwaitcursorenabled(DPSGetCurrentContext(), flag);
}

/* Sends "currentwaitcursorenabled" and gets flag to the current context. */
void
PScurrentwaitcursorenabled(int *flag)
{
    DPScurrentwaitcursorenabled(DPSGetCurrentContext(), flag);
}

/* Sends "cntxt setactiveapp" to the current context. */
void
PSsetactiveapp(int cntxt)
{
    DPSsetactiveapp(DPSGetCurrentContext(), cntxt);
}

/* Sends "currentactiveapp" and gets cntxt to the current context. */
void
PScurrentactiveapp(int *cntxt)
{
    DPScurrentactiveapp(DPSGetCurrentContext(), cntxt);
}

/* Sends "osname" and gets str to the current context. */
void
PSosname(int size, char str[])
{
    DPSosname(DPSGetCurrentContext(), size, str);
}

/* Sends "ostype" and gets result to the current context. */
void
PSostype(int *result)
{
    DPSostype(DPSGetCurrentContext(), result);
}

/* Sends "nextrelease" and gets result to the current context. */
void
PSnextrelease(int size, char result[])
{
    DPSnextrelease(DPSGetCurrentContext(), size, result);
}

/* Sends "currentrusage" and gets now, uTime, sTime, msgSend, msgRcv, nSignals, nVCSw and nIvCSw to the current context. */
void
PScurrentrusage(float *now, float *uTime, float *sTime, int *msgSend, int *msgRcv, int *nSignals, int *nVCSw, int *nIvCSw)
{
    DPScurrentrusage(DPSGetCurrentContext(), now, uTime, sTime, msgSend, msgRcv, nSignals, nVCSw, nIvCSw);
}

/* Sends "name priority playsound" to the current context. */
void
PSplaysound(const char *name, int priority)
{
    DPSplaysound(DPSGetCurrentContext(), name, priority);
}

/* Sends "cleardictstack" to the current context. */
void
PScleardictstack(void)
{
    DPScleardictstack(DPSGetCurrentContext());
}

/* Sends "currentuser" and gets uid and gid to the current context. */
void
PScurrentuser(int *uid, int *gid)
{
    DPScurrentuser(DPSGetCurrentContext(), uid, gid);
}

/* Sends "flag setwriteblock" to the current context. */
void
PSsetwriteblock(int flag)
{
    DPSsetwriteblock(DPSGetCurrentContext(), flag);
}

/* Sends "currentwriteblock" and gets flag to the current context. */
void
PScurrentwriteblock(int *flag)
{
    DPScurrentwriteblock(DPSGetCurrentContext(), flag);
}

/* Sends "w h bbox matrix host port pixelDict machportdevice" to the current context. */
void
PSmachportdevice(int w, int h, const int bbox[], int bboxSize, const float matrix[], const char *host, const char *port, const char *pixelDict)
{
    DPSmachportdevice(DPSGetCurrentContext(), w, h, bbox, bboxSize, matrix, host, port, pixelDict);
}

/* Sends "countframebuffers" and gets count to the current context. */
void
PScountframebuffers(int *count)
{
    DPScountframebuffers(DPSGetCurrentContext(), count);
}

/* Sends "index nameLen string framebuffer" and gets name, slot, unit, ROMid, x, y, w, h and depth to the current context. */
void
PSframebuffer(int index, int nameLen, char name[], int *slot, int *unit, int *ROMid, int *x, int *y, int *w, int *h, int *depth)
{
    DPSframebuffer(DPSGetCurrentContext(), index, nameLen, name, slot, unit, ROMid, x, y, w, h, depth);
}

/* Sends "setframebuffertransfer" to the current context. */
void
PSsetframebuffertransfer(void)
{
    DPSsetframebuffertransfer(DPSGetCurrentContext());
}

/* Sends "currentframebuffertransfer" to the current context. */
void
PScurrentframebuffertransfer(void)
{
    DPScurrentframebuffertransfer(DPSGetCurrentContext());
}

/* Sends "x y w h type window" and gets num to the current context. */
void
PSwindow(float x, float y, float w, float h, int type, int *num)
{
    DPSwindow(DPSGetCurrentContext(), x, y, w, h, type, num);
}

/* Sends "num termwindow" to the current context. */
void
PStermwindow(int num)
{
    DPStermwindow(DPSGetCurrentContext(), num);
}

/* Sends "num windowdevice" to the current context. */
void
PSwindowdevice(int num)
{
    DPSwindowdevice(DPSGetCurrentContext(), num);
}

/* Sends "num windowdeviceround" to the current context. */
void
PSwindowdeviceround(int num)
{
    DPSwindowdeviceround(DPSGetCurrentContext(), num);
}

/* Sends "currentwindow" and gets num to the current context. */
void
PScurrentwindow(int *num)
{
    DPScurrentwindow(DPSGetCurrentContext(), num);
}

/* Sends "flushgraphics" to the current context. */
void
PSflushgraphics(void)
{
    DPSflushgraphics(DPSGetCurrentContext());
}

/* Sends "op otherWin winNum orderwindow" to the current context. */
void
PSorderwindow(int op, int otherWin, int winNum)
{
    DPSorderwindow(DPSGetCurrentContext(), op, otherWin, winNum);
}

/* Sends "x y num movewindow" to the current context. */
void
PSmovewindow(float x, float y, int num)
{
    DPSmovewindow(DPSGetCurrentContext(), x, y, num);
}

/* Sends "x y w h win placewindow" to the current context. */
void
PSplacewindow(float x, float y, float w, float h, int win)
{
    DPSplacewindow(DPSGetCurrentContext(), x, y, w, h, win);
}

/* Sends "frontwindow" and gets num to the current context. */
void
PSfrontwindow(int *num)
{
    DPSfrontwindow(DPSGetCurrentContext(), num);
}

/* Sends "x y op otherWin findwindow" and gets lx, ly, winFound and didFind to the current context. */
void
PSfindwindow(float x, float y, int op, int otherWin, float *lx, float *ly, int *winFound, int *didFind)
{
    DPSfindwindow(DPSGetCurrentContext(), x, y, op, otherWin, lx, ly, winFound, didFind);
}

/* Sends "num currentwindowbounds" and gets x, y, w and h to the current context. */
void
PScurrentwindowbounds(int num, float *x, float *y, float *w, float *h)
{
    DPScurrentwindowbounds(DPSGetCurrentContext(), num, x, y, w, h);
}

/* Sends "mask num seteventmask" to the current context. */
void
PSseteventmask(int mask, int num)
{
    DPSseteventmask(DPSGetCurrentContext(), mask, num);
}

/* Sends "num currenteventmask" and gets mask to the current context. */
void
PScurrenteventmask(int num, int *mask)
{
    DPScurrenteventmask(DPSGetCurrentContext(), num, mask);
}

/* Sends "setexposurecolor" to the current context. */
void
PSsetexposurecolor(void)
{
    DPSsetexposurecolor(DPSGetCurrentContext());
}

/* Sends "truth num setsendexposed" to the current context. */
void
PSsetsendexposed(int truth, int num)
{
    DPSsetsendexposed(DPSGetCurrentContext(), truth, num);
}

/* Sends "truth num setautofill" to the current context. */
void
PSsetautofill(int truth, int num)
{
    DPSsetautofill(DPSGetCurrentContext(), truth, num);
}

/* Sends "num setwindowdict" to the current context. */
void
PSsetwindowdict(int num)
{
    DPSsetwindowdict(DPSGetCurrentContext(), num);
}

/* Sends "num currentwindowdict" to the current context. */
void
PScurrentwindowdict(int num)
{
    DPScurrentwindowdict(DPSGetCurrentContext(), num);
}

/* Sends "win currentwindowalpha" and gets alpha to the current context. */
void
PScurrentwindowalpha(int win, int *alpha)
{
    DPScurrentwindowalpha(DPSGetCurrentContext(), win, alpha);
}

/* Sends "context countscreenlist" and gets count to the current context. */
void
PScountscreenlist(int context, int *count)
{
    DPScountscreenlist(DPSGetCurrentContext(), context, count);
}

/* Sends "count array context screenlist" and gets windows to the current context. */
void
PSscreenlist(int context, int count, int windows[])
{
    DPSscreenlist(DPSGetCurrentContext(), context, count, windows);
}

/* Sends "win currentdeviceinfo" and gets minbps, maxbps and color to the current context. */
void
PScurrentdeviceinfo(int win, int *minbps, int *maxbps, int *color)
{
    DPScurrentdeviceinfo(DPSGetCurrentContext(), win, minbps, maxbps, color);
}

/* Sends "owner win setowner" to the current context. */
void
PSsetowner(int owner, int win)
{
    DPSsetowner(DPSGetCurrentContext(), owner, win);
}

/* Sends "win currentowner" and gets owner to the current context. */
void
PScurrentowner(int win, int *owner)
{
    DPScurrentowner(DPSGetCurrentContext(), win, owner);
}

/* Sends "x y basetoscreen" and gets xp and yp to the current context. */
void
PSbasetoscreen(float x, float y, float *xp, float *yp)
{
    DPSbasetoscreen(DPSGetCurrentContext(), x, y, xp, yp);
}

/* Sends "x y basetocurrent" and gets xp and yp to the current context. */
void
PSbasetocurrent(float x, float y, float *xp, float *yp)
{
    DPSbasetocurrent(DPSGetCurrentContext(), x, y, xp, yp);
}

/* Sends "x y screentocurrent" and gets xp and yp to the current context. */
void
PSscreentocurrent(float x, float y, float *xp, float *yp)
{
    DPSscreentocurrent(DPSGetCurrentContext(), x, y, xp, yp);
}

/* Sends "x y screentobase" and gets xp and yp to the current context. */
void
PSscreentobase(float x, float y, float *xp, float *yp)
{
    DPSscreentobase(DPSGetCurrentContext(), x, y, xp, yp);
}

/* Sends "x y currenttoscreen" and gets xp and yp to the current context. */
void
PScurrenttoscreen(float x, float y, float *xp, float *yp)
{
    DPScurrenttoscreen(DPSGetCurrentContext(), x, y, xp, yp);
}

/* Sends "x y currenttobase" and gets xp and yp to the current context. */
void
PScurrenttobase(float x, float y, float *xp, float *yp)
{
    DPScurrenttobase(DPSGetCurrentContext(), x, y, xp, yp);
}

/* Sends "level win dumpwindow" to the current context. */
void
PSdumpwindow(int level, int win)
{
    DPSdumpwindow(DPSGetCurrentContext(), level, win);
}

/* Sends "level context dumpwindows" to the current context. */
void
PSdumpwindows(int level, int context)
{
    DPSdumpwindows(DPSGetCurrentContext(), level, context);
}

/* Sends "type win setwindowtype" to the current context. */
void
PSsetwindowtype(int type, int win)
{
    DPSsetwindowtype(DPSGetCurrentContext(), type, win);
}

/* Sends "level win setwindowlevel" to the current context. */
void
PSsetwindowlevel(int level, int win)
{
    DPSsetwindowlevel(DPSGetCurrentContext(), level, win);
}

/* Sends "win currentwindowlevel" and gets level to the current context. */
void
PScurrentwindowlevel(int win, int *level)
{
    DPScurrentwindowlevel(DPSGetCurrentContext(), win, level);
}

/* Sends "context countwindowlist" and gets count to the current context. */
void
PScountwindowlist(int context, int *count)
{
    DPScountwindowlist(DPSGetCurrentContext(), context, count);
}

/* Sends "count array context windowlist" and gets windows to the current context. */
void
PSwindowlist(int context, int count, int windows[])
{
    DPSwindowlist(DPSGetCurrentContext(), context, count, windows);
}

/* Sends "limit win setwindowdepthlimit" to the current context. */
void
PSsetwindowdepthlimit(int limit, int win)
{
    DPSsetwindowdepthlimit(DPSGetCurrentContext(), limit, win);
}

/* Sends "win currentwindowdepthlimit" and gets limit to the current context. */
void
PScurrentwindowdepthlimit(int win, int *limit)
{
    DPScurrentwindowdepthlimit(DPSGetCurrentContext(), win, limit);
}

/* Sends "win currentwindowdepth" and gets depth to the current context. */
void
PScurrentwindowdepth(int win, int *depth)
{
    DPScurrentwindowdepth(DPSGetCurrentContext(), win, depth);
}

/* Sends "limit setdefaultdepthlimit" to the current context. */
void
PSsetdefaultdepthlimit(int limit)
{
    DPSsetdefaultdepthlimit(DPSGetCurrentContext(), limit);
}

/* Sends "currentdefaultdepthlimit" and gets limit to the current context. */
void
PScurrentdefaultdepthlimit(int *limit)
{
    DPScurrentdefaultdepthlimit(DPSGetCurrentContext(), limit);
}

/* Sends "win setshowpageprocedure" to the current context. */
void
PSsetshowpageprocedure(int win)
{
    DPSsetshowpageprocedure(DPSGetCurrentContext(), win);
}

/* Sends "currentshowpageprocedure" to the current context. */
void
PScurrentshowpageprocedure(void)
{
    DPScurrentshowpageprocedure(DPSGetCurrentContext());
}

/* Sends "x y w h leftreqd rightreqd in userData tNum gstateNum settrackingrect" to the current context. */
void
PSsettrackingrect(float x, float y, float w, float h, int leftreqd, int rightreqd, int in, int userData, int tNum, int gstateNum)
{
    DPSsettrackingrect(DPSGetCurrentContext(), x, y, w, h, leftreqd, rightreqd, in, userData, tNum, gstateNum);
}

/* Sends "nrectnum gstateNum cleartrackingrect" to the current context. */
void
PScleartrackingrect(int nrectnum, int gstateNum)
{
    DPScleartrackingrect(DPSGetCurrentContext(), nrectnum, gstateNum);
}

/* Sends "newinstance" to the current context. */
void
PSnewinstance(void)
{
    DPSnewinstance(DPSGetCurrentContext());
}

/* Sends "x y w h hideinstance" to the current context. */
void
PShideinstance(float x, float y, float w, float h)
{
    DPShideinstance(DPSGetCurrentContext(), x, y, w, h);
}

/* Sends "truth setinstance" to the current context. */
void
PSsetinstance(int truth)
{
    DPSsetinstance(DPSGetCurrentContext(), truth);
}

/* Sends "x y w h gstateNum dx dy op composite" to the current context. */
void
PScomposite(float x, float y, float w, float h, int gstateNum, float dx, float dy, int op)
{
    DPScomposite(DPSGetCurrentContext(), x, y, w, h, gstateNum, dx, dy, op);
}

/* Sends "x y w h op compositerect" to the current context. */
void
PScompositerect(float x, float y, float w, float h, int op)
{
    DPScompositerect(DPSGetCurrentContext(), x, y, w, h, op);
}

/* Sends "x y w h gstateNum dx dy delta dissolve" to the current context. */
void
PSdissolve(float x, float y, float w, float h, int gstateNum, float dx, float dy, float delta)
{
    DPSdissolve(DPSGetCurrentContext(), x, y, w, h, gstateNum, dx, dy, delta);
}

/* Sends "x y w h sizeimage" and gets dw, dh, depth, m, multiproc and numColors to the current context. */
void
PSsizeimage(float x, float y, float w, float h, int *dw, int *dh, int *depth, float m[], int *multiproc, int *numColors)
{
    DPSsizeimage(DPSGetCurrentContext(), x, y, w, h, dw, dh, depth, m, multiproc, numColors);
}

/* Sends "readimage" to the current context. */
void
PSreadimage(void)
{
    DPSreadimage(DPSGetCurrentContext());
}

/* Sends "alphaimage" to the current context. */
void
PSalphaimage(void)
{
    DPSalphaimage(DPSGetCurrentContext());
}

/* Sends "a setalpha" to the current context. */
void
PSsetalpha(float a)
{
    DPSsetalpha(DPSGetCurrentContext(), a);
}

/* Sends "currentalpha" and gets alpha to the current context. */
void
PScurrentalpha(float *alpha)
{
    DPScurrentalpha(DPSGetCurrentContext(), alpha);
}

