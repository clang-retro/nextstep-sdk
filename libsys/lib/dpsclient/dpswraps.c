/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Made by tools/gen-dpsclient.py from tools/dpsops.txt. Do not edit. */
#include "dpsprivate.h"
#include <dpsclient/dpswraps.h>

/* Sends "hidecursor". */
void
DPShidecursor(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "hidecursor");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "showcursor". */
void
DPSshowcursor(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "showcursor");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "obscurecursor". */
void
DPSobscurecursor(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "obscurecursor");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "revealcursor". */
void
DPSrevealcursor(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "revealcursor");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "x y hotx hoty setcursor". */
void
DPSsetcursor(DPSContext ctxt, float x, float y, float hotx, float hoty)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapReal(&wrap_, hotx);
    _DPSWrapReal(&wrap_, hoty);
    _DPSWrapName(&wrap_, "setcursor");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "dx dy adjustcursor". */
void
DPSadjustcursor(DPSContext ctxt, float dx, float dy)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, dx);
    _DPSWrapReal(&wrap_, dy);
    _DPSWrapName(&wrap_, "adjustcursor");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "winNum currentmouse" and gets x and y. */
void
DPScurrentmouse(DPSContext ctxt, int winNum, float *x, float *y)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[2];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, winNum);
    _DPSWrapName(&wrap_, "currentmouse");
    _DPSWrapResult(&wrap_, res_, 1, dps_tFloat, -1, y);
    _DPSWrapResult(&wrap_, res_, 0, dps_tFloat, -1, x);
    _DPSWrapEnd(&wrap_, res_, 2);
}

/* Sends "x y setmouse". */
void
DPSsetmouse(DPSContext ctxt, float x, float y)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapName(&wrap_, "setmouse");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "buttondown" and gets truth. */
void
DPSbuttondown(DPSContext ctxt, int *truth)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "buttondown");
    _DPSWrapResult(&wrap_, res_, 0, dps_tBoolean, -1, truth);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "rightbuttondown" and gets truth. */
void
DPSrightbuttondown(DPSContext ctxt, int *truth)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "rightbuttondown");
    _DPSWrapResult(&wrap_, res_, 0, dps_tBoolean, -1, truth);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "eNum stilldown" and gets truth. */
void
DPSstilldown(DPSContext ctxt, int eNum, int *truth)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, eNum);
    _DPSWrapName(&wrap_, "stilldown");
    _DPSWrapResult(&wrap_, res_, 0, dps_tBoolean, -1, truth);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "eNum rightstilldown" and gets truth. */
void
DPSrightstilldown(DPSContext ctxt, int eNum, int *truth)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, eNum);
    _DPSWrapName(&wrap_, "rightstilldown");
    _DPSWrapResult(&wrap_, res_, 0, dps_tBoolean, -1, truth);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "printeventtimes". */
void
DPSprinteventtimes(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "printeventtimes");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "initeventtimes". */
void
DPSiniteventtimes(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "initeventtimes");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "type x y time flags win subtype data1 data2 context posteventbycontext" and gets success. */
void
DPSposteventbycontext(DPSContext ctxt, int type, float x, float y, int time, int flags, int win, int subtype, int data1, int data2, int context, int *success)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, type);
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapInt(&wrap_, time);
    _DPSWrapInt(&wrap_, flags);
    _DPSWrapInt(&wrap_, win);
    _DPSWrapInt(&wrap_, subtype);
    _DPSWrapInt(&wrap_, data1);
    _DPSWrapInt(&wrap_, data2);
    _DPSWrapInt(&wrap_, context);
    _DPSWrapName(&wrap_, "posteventbycontext");
    _DPSWrapResult(&wrap_, res_, 0, dps_tBoolean, -1, success);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "flag setflushexposures". */
void
DPSsetflushexposures(DPSContext ctxt, int flag)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapBool(&wrap_, flag);
    _DPSWrapName(&wrap_, "setflushexposures");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "flag setwaitcursorenabled". */
void
DPSsetwaitcursorenabled(DPSContext ctxt, int flag)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapBool(&wrap_, flag);
    _DPSWrapName(&wrap_, "setwaitcursorenabled");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "currentwaitcursorenabled" and gets flag. */
void
DPScurrentwaitcursorenabled(DPSContext ctxt, int *flag)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentwaitcursorenabled");
    _DPSWrapResult(&wrap_, res_, 0, dps_tBoolean, -1, flag);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "cntxt setactiveapp". */
void
DPSsetactiveapp(DPSContext ctxt, int cntxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, cntxt);
    _DPSWrapName(&wrap_, "setactiveapp");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "currentactiveapp" and gets cntxt. */
void
DPScurrentactiveapp(DPSContext ctxt, int *cntxt)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentactiveapp");
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, cntxt);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "osname" and gets str. */
void
DPSosname(DPSContext ctxt, int size, char str[])
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "osname");
    _DPSWrapResult(&wrap_, res_, 0, dps_tChar, size, str);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "ostype" and gets result. */
void
DPSostype(DPSContext ctxt, int *result)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "ostype");
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, result);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "nextrelease" and gets result. */
void
DPSnextrelease(DPSContext ctxt, int size, char result[])
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "nextrelease");
    _DPSWrapResult(&wrap_, res_, 0, dps_tChar, size, result);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "currentrusage" and gets now, uTime, sTime, msgSend, msgRcv, nSignals, nVCSw and nIvCSw. */
void
DPScurrentrusage(DPSContext ctxt, float *now, float *uTime, float *sTime, int *msgSend, int *msgRcv, int *nSignals, int *nVCSw, int *nIvCSw)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[8];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentrusage");
    _DPSWrapResult(&wrap_, res_, 7, dps_tInt, -1, nIvCSw);
    _DPSWrapResult(&wrap_, res_, 6, dps_tInt, -1, nVCSw);
    _DPSWrapResult(&wrap_, res_, 5, dps_tInt, -1, nSignals);
    _DPSWrapResult(&wrap_, res_, 4, dps_tInt, -1, msgRcv);
    _DPSWrapResult(&wrap_, res_, 3, dps_tInt, -1, msgSend);
    _DPSWrapResult(&wrap_, res_, 2, dps_tFloat, -1, sTime);
    _DPSWrapResult(&wrap_, res_, 1, dps_tFloat, -1, uTime);
    _DPSWrapResult(&wrap_, res_, 0, dps_tFloat, -1, now);
    _DPSWrapEnd(&wrap_, res_, 8);
}

/* Sends "name priority playsound". */
void
DPSplaysound(DPSContext ctxt, const char *name, int priority)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapCString(&wrap_, name);
    _DPSWrapInt(&wrap_, priority);
    _DPSWrapName(&wrap_, "playsound");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "cleardictstack". */
void
DPScleardictstack(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "cleardictstack");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "currentuser" and gets uid and gid. */
void
DPScurrentuser(DPSContext ctxt, int *uid, int *gid)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[2];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentuser");
    _DPSWrapResult(&wrap_, res_, 1, dps_tInt, -1, gid);
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, uid);
    _DPSWrapEnd(&wrap_, res_, 2);
}

/* Sends "flag setwriteblock". */
void
DPSsetwriteblock(DPSContext ctxt, int flag)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapBool(&wrap_, flag);
    _DPSWrapName(&wrap_, "setwriteblock");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "currentwriteblock" and gets flag. */
void
DPScurrentwriteblock(DPSContext ctxt, int *flag)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentwriteblock");
    _DPSWrapResult(&wrap_, res_, 0, dps_tBoolean, -1, flag);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "w h bbox matrix host port pixelDict machportdevice". */
void
DPSmachportdevice(DPSContext ctxt, int w, int h, const int bbox[], int bboxSize, const float matrix[], const char *host, const char *port, const char *pixelDict)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, w);
    _DPSWrapInt(&wrap_, h);
    _DPSWrapIntArray(&wrap_, bbox, bboxSize);
    _DPSWrapFloatArray(&wrap_, matrix, 6);
    _DPSWrapCString(&wrap_, host);
    _DPSWrapCString(&wrap_, port);
    _DPSWrapCString(&wrap_, pixelDict);
    _DPSWrapName(&wrap_, "machportdevice");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "countframebuffers" and gets count. */
void
DPScountframebuffers(DPSContext ctxt, int *count)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "countframebuffers");
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, count);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "index nameLen string framebuffer" and gets name, slot, unit, ROMid, x, y, w, h and depth. */
void
DPSframebuffer(DPSContext ctxt, int index, int nameLen, char name[], int *slot, int *unit, int *ROMid, int *x, int *y, int *w, int *h, int *depth)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[9];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, index);
    _DPSWrapInt(&wrap_, nameLen);
    _DPSWrapName(&wrap_, "string");
    _DPSWrapName(&wrap_, "framebuffer");
    _DPSWrapResult(&wrap_, res_, 8, dps_tInt, -1, depth);
    _DPSWrapResult(&wrap_, res_, 7, dps_tInt, -1, h);
    _DPSWrapResult(&wrap_, res_, 6, dps_tInt, -1, w);
    _DPSWrapResult(&wrap_, res_, 5, dps_tInt, -1, y);
    _DPSWrapResult(&wrap_, res_, 4, dps_tInt, -1, x);
    _DPSWrapResult(&wrap_, res_, 3, dps_tInt, -1, ROMid);
    _DPSWrapResult(&wrap_, res_, 2, dps_tInt, -1, unit);
    _DPSWrapResult(&wrap_, res_, 1, dps_tInt, -1, slot);
    _DPSWrapResult(&wrap_, res_, 0, dps_tChar, nameLen, name);
    _DPSWrapEnd(&wrap_, res_, 9);
}

/* Sends "setframebuffertransfer". */
void
DPSsetframebuffertransfer(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "setframebuffertransfer");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "currentframebuffertransfer". */
void
DPScurrentframebuffertransfer(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentframebuffertransfer");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "x y w h type window" and gets num. */
void
DPSwindow(DPSContext ctxt, float x, float y, float w, float h, int type, int *num)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapReal(&wrap_, w);
    _DPSWrapReal(&wrap_, h);
    _DPSWrapInt(&wrap_, type);
    _DPSWrapName(&wrap_, "window");
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, num);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "num termwindow". */
void
DPStermwindow(DPSContext ctxt, int num)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, num);
    _DPSWrapName(&wrap_, "termwindow");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "num windowdevice". */
void
DPSwindowdevice(DPSContext ctxt, int num)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, num);
    _DPSWrapName(&wrap_, "windowdevice");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "num windowdeviceround". */
void
DPSwindowdeviceround(DPSContext ctxt, int num)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, num);
    _DPSWrapName(&wrap_, "windowdeviceround");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "currentwindow" and gets num. */
void
DPScurrentwindow(DPSContext ctxt, int *num)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentwindow");
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, num);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "flushgraphics". */
void
DPSflushgraphics(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "flushgraphics");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "op otherWin winNum orderwindow". */
void
DPSorderwindow(DPSContext ctxt, int op, int otherWin, int winNum)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, op);
    _DPSWrapInt(&wrap_, otherWin);
    _DPSWrapInt(&wrap_, winNum);
    _DPSWrapName(&wrap_, "orderwindow");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "x y num movewindow". */
void
DPSmovewindow(DPSContext ctxt, float x, float y, int num)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapInt(&wrap_, num);
    _DPSWrapName(&wrap_, "movewindow");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "x y w h win placewindow". */
void
DPSplacewindow(DPSContext ctxt, float x, float y, float w, float h, int win)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapReal(&wrap_, w);
    _DPSWrapReal(&wrap_, h);
    _DPSWrapInt(&wrap_, win);
    _DPSWrapName(&wrap_, "placewindow");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "frontwindow" and gets num. */
void
DPSfrontwindow(DPSContext ctxt, int *num)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "frontwindow");
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, num);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "x y op otherWin findwindow" and gets lx, ly, winFound and didFind. */
void
DPSfindwindow(DPSContext ctxt, float x, float y, int op, int otherWin, float *lx, float *ly, int *winFound, int *didFind)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[4];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapInt(&wrap_, op);
    _DPSWrapInt(&wrap_, otherWin);
    _DPSWrapName(&wrap_, "findwindow");
    _DPSWrapResult(&wrap_, res_, 3, dps_tInt, -1, didFind);
    _DPSWrapResult(&wrap_, res_, 2, dps_tInt, -1, winFound);
    _DPSWrapResult(&wrap_, res_, 1, dps_tFloat, -1, ly);
    _DPSWrapResult(&wrap_, res_, 0, dps_tFloat, -1, lx);
    _DPSWrapEnd(&wrap_, res_, 4);
}

/* Sends "num currentwindowbounds" and gets x, y, w and h. */
void
DPScurrentwindowbounds(DPSContext ctxt, int num, float *x, float *y, float *w, float *h)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[4];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, num);
    _DPSWrapName(&wrap_, "currentwindowbounds");
    _DPSWrapResult(&wrap_, res_, 3, dps_tFloat, -1, h);
    _DPSWrapResult(&wrap_, res_, 2, dps_tFloat, -1, w);
    _DPSWrapResult(&wrap_, res_, 1, dps_tFloat, -1, y);
    _DPSWrapResult(&wrap_, res_, 0, dps_tFloat, -1, x);
    _DPSWrapEnd(&wrap_, res_, 4);
}

/* Sends "mask num seteventmask". */
void
DPSseteventmask(DPSContext ctxt, int mask, int num)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, mask);
    _DPSWrapInt(&wrap_, num);
    _DPSWrapName(&wrap_, "seteventmask");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "num currenteventmask" and gets mask. */
void
DPScurrenteventmask(DPSContext ctxt, int num, int *mask)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, num);
    _DPSWrapName(&wrap_, "currenteventmask");
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, mask);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "setexposurecolor". */
void
DPSsetexposurecolor(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "setexposurecolor");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "truth num setsendexposed". */
void
DPSsetsendexposed(DPSContext ctxt, int truth, int num)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapBool(&wrap_, truth);
    _DPSWrapInt(&wrap_, num);
    _DPSWrapName(&wrap_, "setsendexposed");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "truth num setautofill". */
void
DPSsetautofill(DPSContext ctxt, int truth, int num)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapBool(&wrap_, truth);
    _DPSWrapInt(&wrap_, num);
    _DPSWrapName(&wrap_, "setautofill");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "num setwindowdict". */
void
DPSsetwindowdict(DPSContext ctxt, int num)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, num);
    _DPSWrapName(&wrap_, "setwindowdict");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "num currentwindowdict". */
void
DPScurrentwindowdict(DPSContext ctxt, int num)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, num);
    _DPSWrapName(&wrap_, "currentwindowdict");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "win currentwindowalpha" and gets alpha. */
void
DPScurrentwindowalpha(DPSContext ctxt, int win, int *alpha)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, win);
    _DPSWrapName(&wrap_, "currentwindowalpha");
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, alpha);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "context countscreenlist" and gets count. */
void
DPScountscreenlist(DPSContext ctxt, int context, int *count)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, context);
    _DPSWrapName(&wrap_, "countscreenlist");
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, count);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "count array context screenlist" and gets windows. */
void
DPSscreenlist(DPSContext ctxt, int context, int count, int windows[])
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, count);
    _DPSWrapName(&wrap_, "array");
    _DPSWrapInt(&wrap_, context);
    _DPSWrapName(&wrap_, "screenlist");
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, count, windows);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "win currentdeviceinfo" and gets minbps, maxbps and color. */
void
DPScurrentdeviceinfo(DPSContext ctxt, int win, int *minbps, int *maxbps, int *color)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[3];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, win);
    _DPSWrapName(&wrap_, "currentdeviceinfo");
    _DPSWrapResult(&wrap_, res_, 2, dps_tInt, -1, color);
    _DPSWrapResult(&wrap_, res_, 1, dps_tInt, -1, maxbps);
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, minbps);
    _DPSWrapEnd(&wrap_, res_, 3);
}

/* Sends "owner win setowner". */
void
DPSsetowner(DPSContext ctxt, int owner, int win)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, owner);
    _DPSWrapInt(&wrap_, win);
    _DPSWrapName(&wrap_, "setowner");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "win currentowner" and gets owner. */
void
DPScurrentowner(DPSContext ctxt, int win, int *owner)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, win);
    _DPSWrapName(&wrap_, "currentowner");
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, owner);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "x y basetoscreen" and gets xp and yp. */
void
DPSbasetoscreen(DPSContext ctxt, float x, float y, float *xp, float *yp)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[2];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapName(&wrap_, "basetoscreen");
    _DPSWrapResult(&wrap_, res_, 1, dps_tFloat, -1, yp);
    _DPSWrapResult(&wrap_, res_, 0, dps_tFloat, -1, xp);
    _DPSWrapEnd(&wrap_, res_, 2);
}

/* Sends "x y basetocurrent" and gets xp and yp. */
void
DPSbasetocurrent(DPSContext ctxt, float x, float y, float *xp, float *yp)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[2];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapName(&wrap_, "basetocurrent");
    _DPSWrapResult(&wrap_, res_, 1, dps_tFloat, -1, yp);
    _DPSWrapResult(&wrap_, res_, 0, dps_tFloat, -1, xp);
    _DPSWrapEnd(&wrap_, res_, 2);
}

/* Sends "x y screentocurrent" and gets xp and yp. */
void
DPSscreentocurrent(DPSContext ctxt, float x, float y, float *xp, float *yp)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[2];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapName(&wrap_, "screentocurrent");
    _DPSWrapResult(&wrap_, res_, 1, dps_tFloat, -1, yp);
    _DPSWrapResult(&wrap_, res_, 0, dps_tFloat, -1, xp);
    _DPSWrapEnd(&wrap_, res_, 2);
}

/* Sends "x y screentobase" and gets xp and yp. */
void
DPSscreentobase(DPSContext ctxt, float x, float y, float *xp, float *yp)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[2];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapName(&wrap_, "screentobase");
    _DPSWrapResult(&wrap_, res_, 1, dps_tFloat, -1, yp);
    _DPSWrapResult(&wrap_, res_, 0, dps_tFloat, -1, xp);
    _DPSWrapEnd(&wrap_, res_, 2);
}

/* Sends "x y currenttoscreen" and gets xp and yp. */
void
DPScurrenttoscreen(DPSContext ctxt, float x, float y, float *xp, float *yp)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[2];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapName(&wrap_, "currenttoscreen");
    _DPSWrapResult(&wrap_, res_, 1, dps_tFloat, -1, yp);
    _DPSWrapResult(&wrap_, res_, 0, dps_tFloat, -1, xp);
    _DPSWrapEnd(&wrap_, res_, 2);
}

/* Sends "x y currenttobase" and gets xp and yp. */
void
DPScurrenttobase(DPSContext ctxt, float x, float y, float *xp, float *yp)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[2];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapName(&wrap_, "currenttobase");
    _DPSWrapResult(&wrap_, res_, 1, dps_tFloat, -1, yp);
    _DPSWrapResult(&wrap_, res_, 0, dps_tFloat, -1, xp);
    _DPSWrapEnd(&wrap_, res_, 2);
}

/* Sends "level win dumpwindow". */
void
DPSdumpwindow(DPSContext ctxt, int level, int win)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, level);
    _DPSWrapInt(&wrap_, win);
    _DPSWrapName(&wrap_, "dumpwindow");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "level context dumpwindows". */
void
DPSdumpwindows(DPSContext ctxt, int level, int context)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, level);
    _DPSWrapInt(&wrap_, context);
    _DPSWrapName(&wrap_, "dumpwindows");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "type win setwindowtype". */
void
DPSsetwindowtype(DPSContext ctxt, int type, int win)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, type);
    _DPSWrapInt(&wrap_, win);
    _DPSWrapName(&wrap_, "setwindowtype");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "level win setwindowlevel". */
void
DPSsetwindowlevel(DPSContext ctxt, int level, int win)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, level);
    _DPSWrapInt(&wrap_, win);
    _DPSWrapName(&wrap_, "setwindowlevel");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "win currentwindowlevel" and gets level. */
void
DPScurrentwindowlevel(DPSContext ctxt, int win, int *level)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, win);
    _DPSWrapName(&wrap_, "currentwindowlevel");
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, level);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "context countwindowlist" and gets count. */
void
DPScountwindowlist(DPSContext ctxt, int context, int *count)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, context);
    _DPSWrapName(&wrap_, "countwindowlist");
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, count);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "count array context windowlist" and gets windows. */
void
DPSwindowlist(DPSContext ctxt, int context, int count, int windows[])
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, count);
    _DPSWrapName(&wrap_, "array");
    _DPSWrapInt(&wrap_, context);
    _DPSWrapName(&wrap_, "windowlist");
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, count, windows);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "limit win setwindowdepthlimit". */
void
DPSsetwindowdepthlimit(DPSContext ctxt, int limit, int win)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, limit);
    _DPSWrapInt(&wrap_, win);
    _DPSWrapName(&wrap_, "setwindowdepthlimit");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "win currentwindowdepthlimit" and gets limit. */
void
DPScurrentwindowdepthlimit(DPSContext ctxt, int win, int *limit)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, win);
    _DPSWrapName(&wrap_, "currentwindowdepthlimit");
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, limit);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "win currentwindowdepth" and gets depth. */
void
DPScurrentwindowdepth(DPSContext ctxt, int win, int *depth)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, win);
    _DPSWrapName(&wrap_, "currentwindowdepth");
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, depth);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "limit setdefaultdepthlimit". */
void
DPSsetdefaultdepthlimit(DPSContext ctxt, int limit)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, limit);
    _DPSWrapName(&wrap_, "setdefaultdepthlimit");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "currentdefaultdepthlimit" and gets limit. */
void
DPScurrentdefaultdepthlimit(DPSContext ctxt, int *limit)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentdefaultdepthlimit");
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, limit);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "win setshowpageprocedure". */
void
DPSsetshowpageprocedure(DPSContext ctxt, int win)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, win);
    _DPSWrapName(&wrap_, "setshowpageprocedure");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "currentshowpageprocedure". */
void
DPScurrentshowpageprocedure(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentshowpageprocedure");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "x y w h leftreqd rightreqd in userData tNum gstateNum settrackingrect". */
void
DPSsettrackingrect(DPSContext ctxt, float x, float y, float w, float h, int leftreqd, int rightreqd, int in, int userData, int tNum, int gstateNum)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapReal(&wrap_, w);
    _DPSWrapReal(&wrap_, h);
    _DPSWrapBool(&wrap_, leftreqd);
    _DPSWrapBool(&wrap_, rightreqd);
    _DPSWrapBool(&wrap_, in);
    _DPSWrapInt(&wrap_, userData);
    _DPSWrapInt(&wrap_, tNum);
    _DPSWrapInt(&wrap_, gstateNum);
    _DPSWrapName(&wrap_, "settrackingrect");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "nrectnum gstateNum cleartrackingrect". */
void
DPScleartrackingrect(DPSContext ctxt, int nrectnum, int gstateNum)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, nrectnum);
    _DPSWrapInt(&wrap_, gstateNum);
    _DPSWrapName(&wrap_, "cleartrackingrect");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "newinstance". */
void
DPSnewinstance(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "newinstance");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "x y w h hideinstance". */
void
DPShideinstance(DPSContext ctxt, float x, float y, float w, float h)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapReal(&wrap_, w);
    _DPSWrapReal(&wrap_, h);
    _DPSWrapName(&wrap_, "hideinstance");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "truth setinstance". */
void
DPSsetinstance(DPSContext ctxt, int truth)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapBool(&wrap_, truth);
    _DPSWrapName(&wrap_, "setinstance");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "x y w h gstateNum dx dy op composite". */
void
DPScomposite(DPSContext ctxt, float x, float y, float w, float h, int gstateNum, float dx, float dy, int op)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapReal(&wrap_, w);
    _DPSWrapReal(&wrap_, h);
    _DPSWrapInt(&wrap_, gstateNum);
    _DPSWrapReal(&wrap_, dx);
    _DPSWrapReal(&wrap_, dy);
    _DPSWrapInt(&wrap_, op);
    _DPSWrapName(&wrap_, "composite");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "x y w h op compositerect". */
void
DPScompositerect(DPSContext ctxt, float x, float y, float w, float h, int op)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapReal(&wrap_, w);
    _DPSWrapReal(&wrap_, h);
    _DPSWrapInt(&wrap_, op);
    _DPSWrapName(&wrap_, "compositerect");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "x y w h gstateNum dx dy delta dissolve". */
void
DPSdissolve(DPSContext ctxt, float x, float y, float w, float h, int gstateNum, float dx, float dy, float delta)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapReal(&wrap_, w);
    _DPSWrapReal(&wrap_, h);
    _DPSWrapInt(&wrap_, gstateNum);
    _DPSWrapReal(&wrap_, dx);
    _DPSWrapReal(&wrap_, dy);
    _DPSWrapReal(&wrap_, delta);
    _DPSWrapName(&wrap_, "dissolve");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "x y w h sizeimage" and gets dw, dh, depth, m, multiproc and numColors. */
void
DPSsizeimage(DPSContext ctxt, float x, float y, float w, float h, int *dw, int *dh, int *depth, float m[], int *multiproc, int *numColors)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[6];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapReal(&wrap_, w);
    _DPSWrapReal(&wrap_, h);
    _DPSWrapName(&wrap_, "sizeimage");
    _DPSWrapResult(&wrap_, res_, 5, dps_tInt, -1, numColors);
    _DPSWrapResult(&wrap_, res_, 4, dps_tInt, -1, multiproc);
    _DPSWrapResult(&wrap_, res_, 3, dps_tFloat, 6, m);
    _DPSWrapResult(&wrap_, res_, 2, dps_tInt, -1, depth);
    _DPSWrapResult(&wrap_, res_, 1, dps_tInt, -1, dh);
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, dw);
    _DPSWrapEnd(&wrap_, res_, 6);
}

/* Sends "readimage". */
void
DPSreadimage(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "readimage");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "alphaimage". */
void
DPSalphaimage(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "alphaimage");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "a setalpha". */
void
DPSsetalpha(DPSContext ctxt, float a)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, a);
    _DPSWrapName(&wrap_, "setalpha");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "currentalpha" and gets alpha. */
void
DPScurrentalpha(DPSContext ctxt, float *alpha)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentalpha");
    _DPSWrapResult(&wrap_, res_, 0, dps_tFloat, -1, alpha);
    _DPSWrapEnd(&wrap_, res_, 1);
}

