/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Made by tools/gen-dpsclient.py from tools/dpsops.txt. Do not edit. */
#include "dpsprivate.h"
#include <dpsclient/dpsops.h>

/* Sends "colorimage". */
void
DPScolorimage(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "colorimage");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "currentblackgeneration". */
void
DPScurrentblackgeneration(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentblackgeneration");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "currentcmykcolor" and gets c, m, y and k. */
void
DPScurrentcmykcolor(DPSContext ctxt, float *c, float *m, float *y, float *k)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[4];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentcmykcolor");
    _DPSWrapResult(&wrap_, res_, 3, dps_tFloat, -1, k);
    _DPSWrapResult(&wrap_, res_, 2, dps_tFloat, -1, y);
    _DPSWrapResult(&wrap_, res_, 1, dps_tFloat, -1, m);
    _DPSWrapResult(&wrap_, res_, 0, dps_tFloat, -1, c);
    _DPSWrapEnd(&wrap_, res_, 4);
}

/* Sends "currentcolorscreen". */
void
DPScurrentcolorscreen(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentcolorscreen");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "currentcolortransfer". */
void
DPScurrentcolortransfer(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentcolortransfer");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "currentundercolorremoval". */
void
DPScurrentundercolorremoval(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentundercolorremoval");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "setblackgeneration". */
void
DPSsetblackgeneration(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "setblackgeneration");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "c m y k setcmykcolor". */
void
DPSsetcmykcolor(DPSContext ctxt, float c, float m, float y, float k)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, c);
    _DPSWrapReal(&wrap_, m);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapReal(&wrap_, k);
    _DPSWrapName(&wrap_, "setcmykcolor");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "setcolorscreen". */
void
DPSsetcolorscreen(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "setcolorscreen");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "setcolortransfer". */
void
DPSsetcolortransfer(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "setcolortransfer");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "setundercolorremoval". */
void
DPSsetundercolorremoval(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "setundercolorremoval");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "eq". */
void
DPSeq(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "eq");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "exit". */
void
DPSexit(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "exit");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "false". */
void
DPSfalse(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "false");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "for". */
void
DPSfor(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "for");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "forall". */
void
DPSforall(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "forall");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "ge". */
void
DPSge(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "ge");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "gt". */
void
DPSgt(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "gt");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "if". */
void
DPSif(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "if");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "ifelse". */
void
DPSifelse(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "ifelse");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "le". */
void
DPSle(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "le");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "loop". */
void
DPSloop(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "loop");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "lt". */
void
DPSlt(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "lt");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "ne". */
void
DPSne(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "ne");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "not". */
void
DPSnot(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "not");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "or". */
void
DPSor(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "or");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "repeat". */
void
DPSrepeat(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "repeat");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "stop". */
void
DPSstop(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "stop");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "stopped". */
void
DPSstopped(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "stopped");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "true". */
void
DPStrue(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "true");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "condition". */
void
DPScondition(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "condition");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "currentcontext" and gets cid. */
void
DPScurrentcontext(DPSContext ctxt, int *cid)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentcontext");
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, cid);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "currentobjectformat" and gets code. */
void
DPScurrentobjectformat(DPSContext ctxt, int *code)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentobjectformat");
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, code);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "i username defineusername". */
void
DPSdefineusername(DPSContext ctxt, int i, const char *username)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, i);
    _DPSWrapLitName(&wrap_, username);
    _DPSWrapName(&wrap_, "defineusername");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "defineuserobject". */
void
DPSdefineuserobject(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "defineuserobject");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "detach". */
void
DPSdetach(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "detach");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "index execuserobject". */
void
DPSexecuserobject(DPSContext ctxt, int index)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, index);
    _DPSWrapName(&wrap_, "execuserobject");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "fork". */
void
DPSfork(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "fork");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "join". */
void
DPSjoin(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "join");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "lock". */
void
DPSlock(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "lock");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "monitor". */
void
DPSmonitor(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "monitor");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "notify". */
void
DPSnotify(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "notify");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "code setobjectformat". */
void
DPSsetobjectformat(DPSContext ctxt, int code)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, code);
    _DPSWrapName(&wrap_, "setobjectformat");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "i setvmthreshold". */
void
DPSsetvmthreshold(DPSContext ctxt, int i)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, i);
    _DPSWrapName(&wrap_, "setvmthreshold");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "index undefineuserobject". */
void
DPSundefineuserobject(DPSContext ctxt, int index)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, index);
    _DPSWrapName(&wrap_, "undefineuserobject");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "userobject". */
void
DPSuserobject(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "userobject");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "wait". */
void
DPSwait(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "wait");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "yield". */
void
DPSyield(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "yield");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "aload". */
void
DPSaload(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "aload");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "anchorsearch" and gets truth. */
void
DPSanchorsearch(DPSContext ctxt, int *truth)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "anchorsearch");
    _DPSWrapResult(&wrap_, res_, 0, dps_tBoolean, -1, truth);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "len array". */
void
DPSarray(DPSContext ctxt, int len)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, len);
    _DPSWrapName(&wrap_, "array");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "astore". */
void
DPSastore(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "astore");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "begin". */
void
DPSbegin(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "begin");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "clear". */
void
DPSclear(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "clear");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "cleartomark". */
void
DPScleartomark(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "cleartomark");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "n copy". */
void
DPScopy(DPSContext ctxt, int n)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, n);
    _DPSWrapName(&wrap_, "copy");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "count" and gets n. */
void
DPScount(DPSContext ctxt, int *n)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "count");
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, n);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "counttomark" and gets n. */
void
DPScounttomark(DPSContext ctxt, int *n)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "counttomark");
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, n);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "cvi". */
void
DPScvi(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "cvi");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "cvlit". */
void
DPScvlit(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "cvlit");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "cvn". */
void
DPScvn(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "cvn");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "cvr". */
void
DPScvr(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "cvr");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "cvrs". */
void
DPScvrs(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "cvrs");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "cvs". */
void
DPScvs(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "cvs");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "cvx". */
void
DPScvx(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "cvx");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "def". */
void
DPSdef(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "def");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "len dict". */
void
DPSdict(DPSContext ctxt, int len)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, len);
    _DPSWrapName(&wrap_, "dict");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "dictstack". */
void
DPSdictstack(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "dictstack");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "dup". */
void
DPSdup(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "dup");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "end". */
void
DPSend(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "end");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "exch". */
void
DPSexch(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "exch");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "execstack". */
void
DPSexecstack(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "execstack");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "executeonly". */
void
DPSexecuteonly(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "executeonly");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "get". */
void
DPSget(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "get");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "getinterval". */
void
DPSgetinterval(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "getinterval");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "i index". */
void
DPSindex(DPSContext ctxt, int i)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, i);
    _DPSWrapName(&wrap_, "index");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "known" and gets b. */
void
DPSknown(DPSContext ctxt, int *b)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "known");
    _DPSWrapResult(&wrap_, res_, 0, dps_tBoolean, -1, b);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "length" and gets len. */
void
DPSlength(DPSContext ctxt, int *len)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "length");
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, len);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "load". */
void
DPSload(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "load");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "mark". */
void
DPSmark(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "mark");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "matrix". */
void
DPSmatrix(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "matrix");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "maxlength" and gets len. */
void
DPSmaxlength(DPSContext ctxt, int *len)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "maxlength");
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, len);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "noaccess". */
void
DPSnoaccess(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "noaccess");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "null". */
void
DPSnull(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "null");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "packedarray". */
void
DPSpackedarray(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "packedarray");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "pop". */
void
DPSpop(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "pop");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "put". */
void
DPSput(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "put");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "putinterval". */
void
DPSputinterval(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "putinterval");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "rcheck" and gets b. */
void
DPSrcheck(DPSContext ctxt, int *b)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "rcheck");
    _DPSWrapResult(&wrap_, res_, 0, dps_tBoolean, -1, b);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "readonly". */
void
DPSreadonly(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "readonly");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "n j roll". */
void
DPSroll(DPSContext ctxt, int n, int j)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, n);
    _DPSWrapInt(&wrap_, j);
    _DPSWrapName(&wrap_, "roll");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "scheck" and gets b. */
void
DPSscheck(DPSContext ctxt, int *b)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "scheck");
    _DPSWrapResult(&wrap_, res_, 0, dps_tBoolean, -1, b);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "search" and gets b. */
void
DPSsearch(DPSContext ctxt, int *b)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "search");
    _DPSWrapResult(&wrap_, res_, 0, dps_tBoolean, -1, b);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "shareddict". */
void
DPSshareddict(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "shareddict");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "statusdict". */
void
DPSstatusdict(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "statusdict");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "store". */
void
DPSstore(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "store");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "len string". */
void
DPSstring(DPSContext ctxt, int len)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, len);
    _DPSWrapName(&wrap_, "string");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "s stringwidth" and gets xp and yp. */
void
DPSstringwidth(DPSContext ctxt, const char *s, float *xp, float *yp)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[2];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapCString(&wrap_, s);
    _DPSWrapName(&wrap_, "stringwidth");
    _DPSWrapResult(&wrap_, res_, 1, dps_tFloat, -1, yp);
    _DPSWrapResult(&wrap_, res_, 0, dps_tFloat, -1, xp);
    _DPSWrapEnd(&wrap_, res_, 2);
}

/* Sends "systemdict". */
void
DPSsystemdict(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "systemdict");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "userdict". */
void
DPSuserdict(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "userdict");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "wcheck" and gets b. */
void
DPSwcheck(DPSContext ctxt, int *b)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "wcheck");
    _DPSWrapResult(&wrap_, res_, 0, dps_tBoolean, -1, b);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "where" and gets b. */
void
DPSwhere(DPSContext ctxt, int *b)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "where");
    _DPSWrapResult(&wrap_, res_, 0, dps_tBoolean, -1, b);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "xcheck" and gets b. */
void
DPSxcheck(DPSContext ctxt, int *b)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "xcheck");
    _DPSWrapResult(&wrap_, res_, 0, dps_tBoolean, -1, b);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "FontDirectory". */
void
DPSFontDirectory(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "FontDirectory");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "ISOLatin1Encoding". */
void
DPSISOLatin1Encoding(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "ISOLatin1Encoding");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "SharedFontDirectory". */
void
DPSSharedFontDirectory(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "SharedFontDirectory");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "StandardEncoding". */
void
DPSStandardEncoding(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "StandardEncoding");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "cachestatus" and gets bsize, bmax and msize. */
void
DPScachestatus(DPSContext ctxt, int *bsize, int *bmax, int *msize)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[3];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "cachestatus");
    _DPSWrapResult(&wrap_, res_, 2, dps_tInt, -1, msize);
    _DPSWrapResult(&wrap_, res_, 1, dps_tInt, -1, bmax);
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, bsize);
    _DPSWrapEnd(&wrap_, res_, 3);
}

/* Sends "currentcacheparams". */
void
DPScurrentcacheparams(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentcacheparams");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "currentfont". */
void
DPScurrentfont(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentfont");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "definefont". */
void
DPSdefinefont(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "definefont");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "name findfont". */
void
DPSfindfont(DPSContext ctxt, const char *name)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapLitName(&wrap_, name);
    _DPSWrapName(&wrap_, "findfont");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "makefont". */
void
DPSmakefont(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "makefont");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "size scalefont". */
void
DPSscalefont(DPSContext ctxt, float size)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, size);
    _DPSWrapName(&wrap_, "scalefont");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "name scale selectfont". */
void
DPSselectfont(DPSContext ctxt, const char *name, float scale)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapLitName(&wrap_, name);
    _DPSWrapReal(&wrap_, scale);
    _DPSWrapName(&wrap_, "selectfont");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "wx wy llx lly urx ury setcachedevice". */
void
DPSsetcachedevice(DPSContext ctxt, float wx, float wy, float llx, float lly, float urx, float ury)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, wx);
    _DPSWrapReal(&wrap_, wy);
    _DPSWrapReal(&wrap_, llx);
    _DPSWrapReal(&wrap_, lly);
    _DPSWrapReal(&wrap_, urx);
    _DPSWrapReal(&wrap_, ury);
    _DPSWrapName(&wrap_, "setcachedevice");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "n setcachelimit". */
void
DPSsetcachelimit(DPSContext ctxt, float n)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, n);
    _DPSWrapName(&wrap_, "setcachelimit");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "setcacheparams". */
void
DPSsetcacheparams(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "setcacheparams");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "wx wy setcharwidth". */
void
DPSsetcharwidth(DPSContext ctxt, float wx, float wy)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, wx);
    _DPSWrapReal(&wrap_, wy);
    _DPSWrapName(&wrap_, "setcharwidth");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "f setfont". */
void
DPSsetfont(DPSContext ctxt, int f)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, f);
    _DPSWrapName(&wrap_, "setfont");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "name undefinefont". */
void
DPSundefinefont(DPSContext ctxt, const char *name)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapLitName(&wrap_, name);
    _DPSWrapName(&wrap_, "undefinefont");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "m concat". */
void
DPSconcat(DPSContext ctxt, const float m[])
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapFloatArray(&wrap_, m, 6);
    _DPSWrapName(&wrap_, "concat");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "currentdash". */
void
DPScurrentdash(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentdash");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "currentflat" and gets flatness. */
void
DPScurrentflat(DPSContext ctxt, float *flatness)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentflat");
    _DPSWrapResult(&wrap_, res_, 0, dps_tFloat, -1, flatness);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "currentgray" and gets gray. */
void
DPScurrentgray(DPSContext ctxt, float *gray)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentgray");
    _DPSWrapResult(&wrap_, res_, 0, dps_tFloat, -1, gray);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "gst currentgstate". */
void
DPScurrentgstate(DPSContext ctxt, int gst)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, gst);
    _DPSWrapName(&wrap_, "currentgstate");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "currenthalftone". */
void
DPScurrenthalftone(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currenthalftone");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "currenthalftonephase" and gets x and y. */
void
DPScurrenthalftonephase(DPSContext ctxt, float *x, float *y)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[2];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currenthalftonephase");
    _DPSWrapResult(&wrap_, res_, 1, dps_tFloat, -1, y);
    _DPSWrapResult(&wrap_, res_, 0, dps_tFloat, -1, x);
    _DPSWrapEnd(&wrap_, res_, 2);
}

/* Sends "currenthsbcolor" and gets h, s and b. */
void
DPScurrenthsbcolor(DPSContext ctxt, float *h, float *s, float *b)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[3];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currenthsbcolor");
    _DPSWrapResult(&wrap_, res_, 2, dps_tFloat, -1, b);
    _DPSWrapResult(&wrap_, res_, 1, dps_tFloat, -1, s);
    _DPSWrapResult(&wrap_, res_, 0, dps_tFloat, -1, h);
    _DPSWrapEnd(&wrap_, res_, 3);
}

/* Sends "currentlinecap" and gets linecap. */
void
DPScurrentlinecap(DPSContext ctxt, int *linecap)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentlinecap");
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, linecap);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "currentlinejoin" and gets linejoin. */
void
DPScurrentlinejoin(DPSContext ctxt, int *linejoin)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentlinejoin");
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, linejoin);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "currentlinewidth" and gets width. */
void
DPScurrentlinewidth(DPSContext ctxt, float *width)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentlinewidth");
    _DPSWrapResult(&wrap_, res_, 0, dps_tFloat, -1, width);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "currentmatrix". */
void
DPScurrentmatrix(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentmatrix");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "currentmiterlimit" and gets limit. */
void
DPScurrentmiterlimit(DPSContext ctxt, float *limit)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentmiterlimit");
    _DPSWrapResult(&wrap_, res_, 0, dps_tFloat, -1, limit);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "currentpoint" and gets x and y. */
void
DPScurrentpoint(DPSContext ctxt, float *x, float *y)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[2];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentpoint");
    _DPSWrapResult(&wrap_, res_, 1, dps_tFloat, -1, y);
    _DPSWrapResult(&wrap_, res_, 0, dps_tFloat, -1, x);
    _DPSWrapEnd(&wrap_, res_, 2);
}

/* Sends "currentrgbcolor" and gets r, g and b. */
void
DPScurrentrgbcolor(DPSContext ctxt, float *r, float *g, float *b)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[3];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentrgbcolor");
    _DPSWrapResult(&wrap_, res_, 2, dps_tFloat, -1, b);
    _DPSWrapResult(&wrap_, res_, 1, dps_tFloat, -1, g);
    _DPSWrapResult(&wrap_, res_, 0, dps_tFloat, -1, r);
    _DPSWrapEnd(&wrap_, res_, 3);
}

/* Sends "currentscreen". */
void
DPScurrentscreen(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentscreen");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "currentstrokeadjust" and gets b. */
void
DPScurrentstrokeadjust(DPSContext ctxt, int *b)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentstrokeadjust");
    _DPSWrapResult(&wrap_, res_, 0, dps_tBoolean, -1, b);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "currenttransfer". */
void
DPScurrenttransfer(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currenttransfer");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "defaultmatrix". */
void
DPSdefaultmatrix(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "defaultmatrix");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "grestore". */
void
DPSgrestore(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "grestore");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "grestoreall". */
void
DPSgrestoreall(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "grestoreall");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "gsave". */
void
DPSgsave(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "gsave");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "gstate". */
void
DPSgstate(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "gstate");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "initgraphics". */
void
DPSinitgraphics(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "initgraphics");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "initmatrix". */
void
DPSinitmatrix(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "initmatrix");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "angle rotate". */
void
DPSrotate(DPSContext ctxt, float angle)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, angle);
    _DPSWrapName(&wrap_, "rotate");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "x y scale". */
void
DPSscale(DPSContext ctxt, float x, float y)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapName(&wrap_, "scale");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "pat offset setdash". */
void
DPSsetdash(DPSContext ctxt, const float pat[], int size, float offset)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapFloatArray(&wrap_, pat, size);
    _DPSWrapReal(&wrap_, offset);
    _DPSWrapName(&wrap_, "setdash");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "flatness setflat". */
void
DPSsetflat(DPSContext ctxt, float flatness)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, flatness);
    _DPSWrapName(&wrap_, "setflat");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "gray setgray". */
void
DPSsetgray(DPSContext ctxt, float gray)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, gray);
    _DPSWrapName(&wrap_, "setgray");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "gst setgstate". */
void
DPSsetgstate(DPSContext ctxt, int gst)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, gst);
    _DPSWrapName(&wrap_, "setgstate");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "sethalftone". */
void
DPSsethalftone(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "sethalftone");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "x y sethalftonephase". */
void
DPSsethalftonephase(DPSContext ctxt, float x, float y)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapName(&wrap_, "sethalftonephase");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "h s b sethsbcolor". */
void
DPSsethsbcolor(DPSContext ctxt, float h, float s, float b)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, h);
    _DPSWrapReal(&wrap_, s);
    _DPSWrapReal(&wrap_, b);
    _DPSWrapName(&wrap_, "sethsbcolor");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "linecap setlinecap". */
void
DPSsetlinecap(DPSContext ctxt, int linecap)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, linecap);
    _DPSWrapName(&wrap_, "setlinecap");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "linejoin setlinejoin". */
void
DPSsetlinejoin(DPSContext ctxt, int linejoin)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, linejoin);
    _DPSWrapName(&wrap_, "setlinejoin");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "width setlinewidth". */
void
DPSsetlinewidth(DPSContext ctxt, float width)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, width);
    _DPSWrapName(&wrap_, "setlinewidth");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "setmatrix". */
void
DPSsetmatrix(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "setmatrix");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "limit setmiterlimit". */
void
DPSsetmiterlimit(DPSContext ctxt, float limit)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, limit);
    _DPSWrapName(&wrap_, "setmiterlimit");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "r g b setrgbcolor". */
void
DPSsetrgbcolor(DPSContext ctxt, float r, float g, float b)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, r);
    _DPSWrapReal(&wrap_, g);
    _DPSWrapReal(&wrap_, b);
    _DPSWrapName(&wrap_, "setrgbcolor");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "setscreen". */
void
DPSsetscreen(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "setscreen");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "b setstrokeadjust". */
void
DPSsetstrokeadjust(DPSContext ctxt, int b)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapBool(&wrap_, b);
    _DPSWrapName(&wrap_, "setstrokeadjust");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "settransfer". */
void
DPSsettransfer(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "settransfer");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "x y translate". */
void
DPStranslate(DPSContext ctxt, float x, float y)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapName(&wrap_, "translate");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "equals". */
void
DPSequals(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "equals");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "equalsequals". */
void
DPSequalsequals(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "equalsequals");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "bytesavailable" and gets n. */
void
DPSbytesavailable(DPSContext ctxt, int *n)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "bytesavailable");
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, n);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "closefile". */
void
DPSclosefile(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "closefile");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "currentfile". */
void
DPScurrentfile(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentfile");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "filename deletefile". */
void
DPSdeletefile(DPSContext ctxt, const char *filename)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapCString(&wrap_, filename);
    _DPSWrapName(&wrap_, "deletefile");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "b echo". */
void
DPSecho(DPSContext ctxt, int b)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapBool(&wrap_, b);
    _DPSWrapName(&wrap_, "echo");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "name access file". */
void
DPSfile(DPSContext ctxt, const char *name, const char *access)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapCString(&wrap_, name);
    _DPSWrapCString(&wrap_, access);
    _DPSWrapName(&wrap_, "file");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "filenameforall". */
void
DPSfilenameforall(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "filenameforall");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "fileposition" and gets pos. */
void
DPSfileposition(DPSContext ctxt, int *pos)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "fileposition");
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, pos);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "flush". */
void
DPSflush(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "flush");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "flushfile". */
void
DPSflushfile(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "flushfile");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "print". */
void
DPSprint(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "print");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "tag printobject". */
void
DPSprintobject(DPSContext ctxt, int tag)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, tag);
    _DPSWrapName(&wrap_, "printobject");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "pstack". */
void
DPSpstack(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "pstack");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "read" and gets b. */
void
DPSread(DPSContext ctxt, int *b)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "read");
    _DPSWrapResult(&wrap_, res_, 0, dps_tBoolean, -1, b);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "readhexstring" and gets b. */
void
DPSreadhexstring(DPSContext ctxt, int *b)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "readhexstring");
    _DPSWrapResult(&wrap_, res_, 0, dps_tBoolean, -1, b);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "readline" and gets b. */
void
DPSreadline(DPSContext ctxt, int *b)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "readline");
    _DPSWrapResult(&wrap_, res_, 0, dps_tBoolean, -1, b);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "readstring" and gets b. */
void
DPSreadstring(DPSContext ctxt, int *b)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "readstring");
    _DPSWrapResult(&wrap_, res_, 0, dps_tBoolean, -1, b);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "old new renamefile". */
void
DPSrenamefile(DPSContext ctxt, const char *old, const char *new)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapCString(&wrap_, old);
    _DPSWrapCString(&wrap_, new);
    _DPSWrapName(&wrap_, "renamefile");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "resetfile". */
void
DPSresetfile(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "resetfile");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "pos setfileposition". */
void
DPSsetfileposition(DPSContext ctxt, int pos)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, pos);
    _DPSWrapName(&wrap_, "setfileposition");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "stack". */
void
DPSstack(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "stack");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "status" and gets b. */
void
DPSstatus(DPSContext ctxt, int *b)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "status");
    _DPSWrapResult(&wrap_, res_, 0, dps_tBoolean, -1, b);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "token" and gets b. */
void
DPStoken(DPSContext ctxt, int *b)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "token");
    _DPSWrapResult(&wrap_, res_, 0, dps_tBoolean, -1, b);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "write". */
void
DPSwrite(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "write");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "writehexstring". */
void
DPSwritehexstring(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "writehexstring");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "tag writeobject". */
void
DPSwriteobject(DPSContext ctxt, int tag)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, tag);
    _DPSWrapName(&wrap_, "writeobject");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "writestring". */
void
DPSwritestring(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "writestring");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "abs". */
void
DPSabs(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "abs");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "add". */
void
DPSadd(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "add");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "and". */
void
DPSand(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "and");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "atan". */
void
DPSatan(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "atan");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "shift bitshift". */
void
DPSbitshift(DPSContext ctxt, int shift)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, shift);
    _DPSWrapName(&wrap_, "bitshift");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "ceiling". */
void
DPSceiling(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "ceiling");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "cos". */
void
DPScos(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "cos");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "div". */
void
DPSdiv(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "div");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "exp". */
void
DPSexp(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "exp");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "floor". */
void
DPSfloor(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "floor");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "idiv". */
void
DPSidiv(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "idiv");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "ln". */
void
DPSln(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "ln");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "log". */
void
DPSlog(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "log");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "mod". */
void
DPSmod(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "mod");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "mul". */
void
DPSmul(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "mul");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "neg". */
void
DPSneg(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "neg");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "round". */
void
DPSround(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "round");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "sin". */
void
DPSsin(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "sin");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "sqrt". */
void
DPSsqrt(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "sqrt");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "sub". */
void
DPSsub(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "sub");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "truncate". */
void
DPStruncate(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "truncate");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "xor". */
void
DPSxor(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "xor");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "concatmatrix". */
void
DPSconcatmatrix(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "concatmatrix");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "x1 y1 dtransform" and gets x2 and y2. */
void
DPSdtransform(DPSContext ctxt, float x1, float y1, float *x2, float *y2)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[2];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x1);
    _DPSWrapReal(&wrap_, y1);
    _DPSWrapName(&wrap_, "dtransform");
    _DPSWrapResult(&wrap_, res_, 1, dps_tFloat, -1, y2);
    _DPSWrapResult(&wrap_, res_, 0, dps_tFloat, -1, x2);
    _DPSWrapEnd(&wrap_, res_, 2);
}

/* Sends "identmatrix". */
void
DPSidentmatrix(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "identmatrix");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "x1 y1 idtransform" and gets x2 and y2. */
void
DPSidtransform(DPSContext ctxt, float x1, float y1, float *x2, float *y2)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[2];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x1);
    _DPSWrapReal(&wrap_, y1);
    _DPSWrapName(&wrap_, "idtransform");
    _DPSWrapResult(&wrap_, res_, 1, dps_tFloat, -1, y2);
    _DPSWrapResult(&wrap_, res_, 0, dps_tFloat, -1, x2);
    _DPSWrapEnd(&wrap_, res_, 2);
}

/* Sends "invertmatrix". */
void
DPSinvertmatrix(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "invertmatrix");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "x1 y1 itransform" and gets x2 and y2. */
void
DPSitransform(DPSContext ctxt, float x1, float y1, float *x2, float *y2)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[2];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x1);
    _DPSWrapReal(&wrap_, y1);
    _DPSWrapName(&wrap_, "itransform");
    _DPSWrapResult(&wrap_, res_, 1, dps_tFloat, -1, y2);
    _DPSWrapResult(&wrap_, res_, 0, dps_tFloat, -1, x2);
    _DPSWrapEnd(&wrap_, res_, 2);
}

/* Sends "x1 y1 transform" and gets x2 and y2. */
void
DPStransform(DPSContext ctxt, float x1, float y1, float *x2, float *y2)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[2];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x1);
    _DPSWrapReal(&wrap_, y1);
    _DPSWrapName(&wrap_, "transform");
    _DPSWrapResult(&wrap_, res_, 1, dps_tFloat, -1, y2);
    _DPSWrapResult(&wrap_, res_, 0, dps_tFloat, -1, x2);
    _DPSWrapEnd(&wrap_, res_, 2);
}

/* Sends "banddevice". */
void
DPSbanddevice(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "banddevice");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "framedevice". */
void
DPSframedevice(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "framedevice");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "nulldevice". */
void
DPSnulldevice(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "nulldevice");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "renderbands". */
void
DPSrenderbands(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "renderbands");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends nothing and gets it. */
void
DPSgetboolean(DPSContext ctxt, int *it)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, it);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends nothing and gets s. */
void
DPSgetchararray(DPSContext ctxt, int size, char s[])
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapResult(&wrap_, res_, 0, dps_tChar, size, s);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends nothing and gets it. */
void
DPSgetfloat(DPSContext ctxt, float *it)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapResult(&wrap_, res_, 0, dps_tFloat, -1, it);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends nothing and gets a. */
void
DPSgetfloatarray(DPSContext ctxt, int size, float a[])
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapResult(&wrap_, res_, 0, dps_tFloat, size, a);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends nothing and gets it. */
void
DPSgetint(DPSContext ctxt, int *it)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, it);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends nothing and gets a. */
void
DPSgetintarray(DPSContext ctxt, int size, int a[])
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, size, a);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends nothing and gets s. */
void
DPSgetstring(DPSContext ctxt, char *s)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapResult(&wrap_, res_, 0, dps_tChar, 0x7fffffff, s);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "it". */
void
DPSsendboolean(DPSContext ctxt, int it)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapBool(&wrap_, it);
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "s". */
void
DPSsendchararray(DPSContext ctxt, const char s[], int size)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapString(&wrap_, s, size);
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "it". */
void
DPSsendfloat(DPSContext ctxt, float it)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, it);
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "a". */
void
DPSsendfloatarray(DPSContext ctxt, const float a[], int size)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapFloatArray(&wrap_, a, size);
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "it". */
void
DPSsendint(DPSContext ctxt, int it)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, it);
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "a". */
void
DPSsendintarray(DPSContext ctxt, const int a[], int size)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapIntArray(&wrap_, a, size);
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "s". */
void
DPSsendstring(DPSContext ctxt, const char *s)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapCString(&wrap_, s);
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "x y s ashow". */
void
DPSashow(DPSContext ctxt, float x, float y, const char *s)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapCString(&wrap_, s);
    _DPSWrapName(&wrap_, "ashow");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "cx cy c ax ay s awidthshow". */
void
DPSawidthshow(DPSContext ctxt, float cx, float cy, int c, float ax, float ay, const char *s)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, cx);
    _DPSWrapReal(&wrap_, cy);
    _DPSWrapInt(&wrap_, c);
    _DPSWrapReal(&wrap_, ax);
    _DPSWrapReal(&wrap_, ay);
    _DPSWrapCString(&wrap_, s);
    _DPSWrapName(&wrap_, "awidthshow");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "copypage". */
void
DPScopypage(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "copypage");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "eofill". */
void
DPSeofill(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "eofill");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "erasepage". */
void
DPSerasepage(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "erasepage");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "fill". */
void
DPSfill(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "fill");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "image". */
void
DPSimage(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "image");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "imagemask". */
void
DPSimagemask(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "imagemask");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "s kshow". */
void
DPSkshow(DPSContext ctxt, const char *s)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapCString(&wrap_, s);
    _DPSWrapName(&wrap_, "kshow");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "x y w h rectfill". */
void
DPSrectfill(DPSContext ctxt, float x, float y, float w, float h)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapReal(&wrap_, w);
    _DPSWrapReal(&wrap_, h);
    _DPSWrapName(&wrap_, "rectfill");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "x y w h rectstroke". */
void
DPSrectstroke(DPSContext ctxt, float x, float y, float w, float h)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapReal(&wrap_, w);
    _DPSWrapReal(&wrap_, h);
    _DPSWrapName(&wrap_, "rectstroke");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "s show". */
void
DPSshow(DPSContext ctxt, const char *s)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapCString(&wrap_, s);
    _DPSWrapName(&wrap_, "show");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "showpage". */
void
DPSshowpage(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "showpage");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "stroke". */
void
DPSstroke(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "stroke");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "strokepath". */
void
DPSstrokepath(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "strokepath");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "[ nums ops ] ueofill". */
void
DPSueofill(DPSContext ctxt, const char nums[], int n, const char ops[], int l)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "[");
    _DPSWrapString(&wrap_, nums, n);
    _DPSWrapString(&wrap_, ops, l);
    _DPSWrapName(&wrap_, "]");
    _DPSWrapName(&wrap_, "ueofill");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "[ nums ops ] ufill". */
void
DPSufill(DPSContext ctxt, const char nums[], int n, const char ops[], int l)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "[");
    _DPSWrapString(&wrap_, nums, n);
    _DPSWrapString(&wrap_, ops, l);
    _DPSWrapName(&wrap_, "]");
    _DPSWrapName(&wrap_, "ufill");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "[ nums ops ] ustroke". */
void
DPSustroke(DPSContext ctxt, const char nums[], int n, const char ops[], int l)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "[");
    _DPSWrapString(&wrap_, nums, n);
    _DPSWrapString(&wrap_, ops, l);
    _DPSWrapName(&wrap_, "]");
    _DPSWrapName(&wrap_, "ustroke");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "[ nums ops ] ustrokepath". */
void
DPSustrokepath(DPSContext ctxt, const char nums[], int n, const char ops[], int l)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "[");
    _DPSWrapString(&wrap_, nums, n);
    _DPSWrapString(&wrap_, ops, l);
    _DPSWrapName(&wrap_, "]");
    _DPSWrapName(&wrap_, "ustrokepath");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "x y c s widthshow". */
void
DPSwidthshow(DPSContext ctxt, float x, float y, int c, const char *s)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapInt(&wrap_, c);
    _DPSWrapCString(&wrap_, s);
    _DPSWrapName(&wrap_, "widthshow");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "s numarray xshow". */
void
DPSxshow(DPSContext ctxt, const char *s, const float numarray[], int size)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapCString(&wrap_, s);
    _DPSWrapFloatArray(&wrap_, numarray, size);
    _DPSWrapName(&wrap_, "xshow");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "s numarray xyshow". */
void
DPSxyshow(DPSContext ctxt, const char *s, const float numarray[], int size)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapCString(&wrap_, s);
    _DPSWrapFloatArray(&wrap_, numarray, size);
    _DPSWrapName(&wrap_, "xyshow");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "s numarray yshow". */
void
DPSyshow(DPSContext ctxt, const char *s, const float numarray[], int size)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapCString(&wrap_, s);
    _DPSWrapFloatArray(&wrap_, numarray, size);
    _DPSWrapName(&wrap_, "yshow");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "x y r angle1 angle2 arc". */
void
DPSarc(DPSContext ctxt, float x, float y, float r, float angle1, float angle2)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapReal(&wrap_, r);
    _DPSWrapReal(&wrap_, angle1);
    _DPSWrapReal(&wrap_, angle2);
    _DPSWrapName(&wrap_, "arc");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "x y r angle1 angle2 arcn". */
void
DPSarcn(DPSContext ctxt, float x, float y, float r, float angle1, float angle2)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapReal(&wrap_, r);
    _DPSWrapReal(&wrap_, angle1);
    _DPSWrapReal(&wrap_, angle2);
    _DPSWrapName(&wrap_, "arcn");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "x1 y1 x2 y2 r arct". */
void
DPSarct(DPSContext ctxt, float x1, float y1, float x2, float y2, float r)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x1);
    _DPSWrapReal(&wrap_, y1);
    _DPSWrapReal(&wrap_, x2);
    _DPSWrapReal(&wrap_, y2);
    _DPSWrapReal(&wrap_, r);
    _DPSWrapName(&wrap_, "arct");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "x1 y1 x2 y2 r arcto" and gets xt1, yt1, xt2 and yt2. */
void
DPSarcto(DPSContext ctxt, float x1, float y1, float x2, float y2, float r, float *xt1, float *yt1, float *xt2, float *yt2)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[4];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x1);
    _DPSWrapReal(&wrap_, y1);
    _DPSWrapReal(&wrap_, x2);
    _DPSWrapReal(&wrap_, y2);
    _DPSWrapReal(&wrap_, r);
    _DPSWrapName(&wrap_, "arcto");
    _DPSWrapResult(&wrap_, res_, 3, dps_tFloat, -1, yt2);
    _DPSWrapResult(&wrap_, res_, 2, dps_tFloat, -1, xt2);
    _DPSWrapResult(&wrap_, res_, 1, dps_tFloat, -1, yt1);
    _DPSWrapResult(&wrap_, res_, 0, dps_tFloat, -1, xt1);
    _DPSWrapEnd(&wrap_, res_, 4);
}

/* Sends "s b charpath". */
void
DPScharpath(DPSContext ctxt, const char *s, int b)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapCString(&wrap_, s);
    _DPSWrapBool(&wrap_, b);
    _DPSWrapName(&wrap_, "charpath");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "clip". */
void
DPSclip(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "clip");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "clippath". */
void
DPSclippath(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "clippath");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "closepath". */
void
DPSclosepath(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "closepath");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "x1 y1 x2 y2 x3 y3 curveto". */
void
DPScurveto(DPSContext ctxt, float x1, float y1, float x2, float y2, float x3, float y3)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x1);
    _DPSWrapReal(&wrap_, y1);
    _DPSWrapReal(&wrap_, x2);
    _DPSWrapReal(&wrap_, y2);
    _DPSWrapReal(&wrap_, x3);
    _DPSWrapReal(&wrap_, y3);
    _DPSWrapName(&wrap_, "curveto");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "eoclip". */
void
DPSeoclip(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "eoclip");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "eoviewclip". */
void
DPSeoviewclip(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "eoviewclip");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "flattenpath". */
void
DPSflattenpath(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "flattenpath");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "initclip". */
void
DPSinitclip(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "initclip");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "initviewclip". */
void
DPSinitviewclip(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "initviewclip");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "x y lineto". */
void
DPSlineto(DPSContext ctxt, float x, float y)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapName(&wrap_, "lineto");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "x y moveto". */
void
DPSmoveto(DPSContext ctxt, float x, float y)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapName(&wrap_, "moveto");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "newpath". */
void
DPSnewpath(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "newpath");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "pathbbox" and gets llx, lly, urx and ury. */
void
DPSpathbbox(DPSContext ctxt, float *llx, float *lly, float *urx, float *ury)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[4];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "pathbbox");
    _DPSWrapResult(&wrap_, res_, 3, dps_tFloat, -1, ury);
    _DPSWrapResult(&wrap_, res_, 2, dps_tFloat, -1, urx);
    _DPSWrapResult(&wrap_, res_, 1, dps_tFloat, -1, lly);
    _DPSWrapResult(&wrap_, res_, 0, dps_tFloat, -1, llx);
    _DPSWrapEnd(&wrap_, res_, 4);
}

/* Sends "pathforall". */
void
DPSpathforall(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "pathforall");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "x1 y1 x2 y2 x3 y3 rcurveto". */
void
DPSrcurveto(DPSContext ctxt, float x1, float y1, float x2, float y2, float x3, float y3)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x1);
    _DPSWrapReal(&wrap_, y1);
    _DPSWrapReal(&wrap_, x2);
    _DPSWrapReal(&wrap_, y2);
    _DPSWrapReal(&wrap_, x3);
    _DPSWrapReal(&wrap_, y3);
    _DPSWrapName(&wrap_, "rcurveto");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "x y w h rectclip". */
void
DPSrectclip(DPSContext ctxt, float x, float y, float w, float h)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapReal(&wrap_, w);
    _DPSWrapReal(&wrap_, h);
    _DPSWrapName(&wrap_, "rectclip");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "x y w h rectviewclip". */
void
DPSrectviewclip(DPSContext ctxt, float x, float y, float w, float h)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapReal(&wrap_, w);
    _DPSWrapReal(&wrap_, h);
    _DPSWrapName(&wrap_, "rectviewclip");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "reversepath". */
void
DPSreversepath(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "reversepath");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "x y rlineto". */
void
DPSrlineto(DPSContext ctxt, float x, float y)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapName(&wrap_, "rlineto");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "x y rmoveto". */
void
DPSrmoveto(DPSContext ctxt, float x, float y)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapName(&wrap_, "rmoveto");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "llx lly urx ury setbbox". */
void
DPSsetbbox(DPSContext ctxt, float llx, float lly, float urx, float ury)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, llx);
    _DPSWrapReal(&wrap_, lly);
    _DPSWrapReal(&wrap_, urx);
    _DPSWrapReal(&wrap_, ury);
    _DPSWrapName(&wrap_, "setbbox");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "setucacheparams". */
void
DPSsetucacheparams(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "setucacheparams");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "[ nums ops ] uappend". */
void
DPSuappend(DPSContext ctxt, const char nums[], int n, const char ops[], int l)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "[");
    _DPSWrapString(&wrap_, nums, n);
    _DPSWrapString(&wrap_, ops, l);
    _DPSWrapName(&wrap_, "]");
    _DPSWrapName(&wrap_, "uappend");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "ucache". */
void
DPSucache(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "ucache");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "ucachestatus". */
void
DPSucachestatus(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "ucachestatus");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "b upath". */
void
DPSupath(DPSContext ctxt, int b)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapBool(&wrap_, b);
    _DPSWrapName(&wrap_, "upath");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "viewclip". */
void
DPSviewclip(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "viewclip");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "viewclippath". */
void
DPSviewclippath(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "viewclippath");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "bind". */
void
DPSbind(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "bind");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "countdictstack" and gets n. */
void
DPScountdictstack(DPSContext ctxt, int *n)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "countdictstack");
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, n);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "countexecstack" and gets n. */
void
DPScountexecstack(DPSContext ctxt, int *n)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "countexecstack");
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, n);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "currentdict". */
void
DPScurrentdict(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentdict");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "currentpacking" and gets b. */
void
DPScurrentpacking(DPSContext ctxt, int *b)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentpacking");
    _DPSWrapResult(&wrap_, res_, 0, dps_tBoolean, -1, b);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "currentshared" and gets b. */
void
DPScurrentshared(DPSContext ctxt, int *b)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentshared");
    _DPSWrapResult(&wrap_, res_, 0, dps_tBoolean, -1, b);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "deviceinfo". */
void
DPSdeviceinfo(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "deviceinfo");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "errordict". */
void
DPSerrordict(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "errordict");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "exec". */
void
DPSexec(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "exec");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "prompt". */
void
DPSprompt(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "prompt");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "quit". */
void
DPSquit(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "quit");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "rand". */
void
DPSrand(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "rand");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "realtime" and gets i. */
void
DPSrealtime(DPSContext ctxt, int *i)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "realtime");
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, i);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "restore". */
void
DPSrestore(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "restore");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "rrand". */
void
DPSrrand(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "rrand");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "filename run". */
void
DPSrun(DPSContext ctxt, const char *filename)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapCString(&wrap_, filename);
    _DPSWrapName(&wrap_, "run");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "save". */
void
DPSsave(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "save");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "b setpacking". */
void
DPSsetpacking(DPSContext ctxt, int b)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapBool(&wrap_, b);
    _DPSWrapName(&wrap_, "setpacking");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "b setshared". */
void
DPSsetshared(DPSContext ctxt, int b)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapBool(&wrap_, b);
    _DPSWrapName(&wrap_, "setshared");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "srand". */
void
DPSsrand(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "srand");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "start". */
void
DPSstart(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "start");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "type". */
void
DPStype(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "type");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "name undef". */
void
DPSundef(DPSContext ctxt, const char *name)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapLitName(&wrap_, name);
    _DPSWrapName(&wrap_, "undef");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "usertime" and gets milliseconds. */
void
DPSusertime(DPSContext ctxt, int *milliseconds)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "usertime");
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, milliseconds);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "version" and gets buf. */
void
DPSversion(DPSContext ctxt, int bufsize, char buf[])
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "version");
    _DPSWrapResult(&wrap_, res_, 0, dps_tChar, bufsize, buf);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "code vmreclaim". */
void
DPSvmreclaim(DPSContext ctxt, int code)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, code);
    _DPSWrapName(&wrap_, "vmreclaim");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "vmstatus" and gets level, used and maximum. */
void
DPSvmstatus(DPSContext ctxt, int *level, int *used, int *maximum)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[3];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "vmstatus");
    _DPSWrapResult(&wrap_, res_, 2, dps_tInt, -1, maximum);
    _DPSWrapResult(&wrap_, res_, 1, dps_tInt, -1, used);
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, level);
    _DPSWrapEnd(&wrap_, res_, 3);
}

/* Sends "x y ineofill" and gets b. */
void
DPSineofill(DPSContext ctxt, float x, float y, int *b)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapName(&wrap_, "ineofill");
    _DPSWrapResult(&wrap_, res_, 0, dps_tBoolean, -1, b);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "x y infill" and gets b. */
void
DPSinfill(DPSContext ctxt, float x, float y, int *b)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapName(&wrap_, "infill");
    _DPSWrapResult(&wrap_, res_, 0, dps_tBoolean, -1, b);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "x y instroke" and gets b. */
void
DPSinstroke(DPSContext ctxt, float x, float y, int *b)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapName(&wrap_, "instroke");
    _DPSWrapResult(&wrap_, res_, 0, dps_tBoolean, -1, b);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "x y [ nums ops ] inueofill" and gets b. */
void
DPSinueofill(DPSContext ctxt, float x, float y, const char nums[], int n, const char ops[], int l, int *b)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapName(&wrap_, "[");
    _DPSWrapString(&wrap_, nums, n);
    _DPSWrapString(&wrap_, ops, l);
    _DPSWrapName(&wrap_, "]");
    _DPSWrapName(&wrap_, "inueofill");
    _DPSWrapResult(&wrap_, res_, 0, dps_tBoolean, -1, b);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "x y [ nums ops ] inufill" and gets b. */
void
DPSinufill(DPSContext ctxt, float x, float y, const char nums[], int n, const char ops[], int l, int *b)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapName(&wrap_, "[");
    _DPSWrapString(&wrap_, nums, n);
    _DPSWrapString(&wrap_, ops, l);
    _DPSWrapName(&wrap_, "]");
    _DPSWrapName(&wrap_, "inufill");
    _DPSWrapResult(&wrap_, res_, 0, dps_tBoolean, -1, b);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "x y [ nums ops ] inustroke" and gets b. */
void
DPSinustroke(DPSContext ctxt, float x, float y, const char nums[], int n, const char ops[], int l, int *b)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapReal(&wrap_, x);
    _DPSWrapReal(&wrap_, y);
    _DPSWrapName(&wrap_, "[");
    _DPSWrapString(&wrap_, nums, n);
    _DPSWrapString(&wrap_, ops, l);
    _DPSWrapName(&wrap_, "]");
    _DPSWrapName(&wrap_, "inustroke");
    _DPSWrapResult(&wrap_, res_, 0, dps_tBoolean, -1, b);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "wtranslation" and gets x and y. */
void
DPSwtranslation(DPSContext ctxt, float *x, float *y)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[2];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "wtranslation");
    _DPSWrapResult(&wrap_, res_, 1, dps_tFloat, -1, y);
    _DPSWrapResult(&wrap_, res_, 0, dps_tFloat, -1, x);
    _DPSWrapEnd(&wrap_, res_, 2);
}

/* Sends "leftbracket". */
void
DPSleftbracket(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "leftbracket");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "rightbracket". */
void
DPSrightbracket(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "rightbracket");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "leftleft". */
void
DPSleftleft(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "leftleft");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "rightright". */
void
DPSrightright(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "rightright");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "s cshow". */
void
DPScshow(DPSContext ctxt, const char *s)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapCString(&wrap_, s);
    _DPSWrapName(&wrap_, "cshow");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "currentcolor". */
void
DPScurrentcolor(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentcolor");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "currentcolorrendering". */
void
DPScurrentcolorrendering(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentcolorrendering");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "currentcolorspace". */
void
DPScurrentcolorspace(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentcolorspace");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "dev currentdevparams". */
void
DPScurrentdevparams(DPSContext ctxt, const char *dev)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapCString(&wrap_, dev);
    _DPSWrapName(&wrap_, "currentdevparams");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "currentglobal" and gets b. */
void
DPScurrentglobal(DPSContext ctxt, int *b)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentglobal");
    _DPSWrapResult(&wrap_, res_, 0, dps_tBoolean, -1, b);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "currentoverprint" and gets b. */
void
DPScurrentoverprint(DPSContext ctxt, int *b)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentoverprint");
    _DPSWrapResult(&wrap_, res_, 0, dps_tBoolean, -1, b);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "currentpagedevice". */
void
DPScurrentpagedevice(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentpagedevice");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "currentsystemparams". */
void
DPScurrentsystemparams(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentsystemparams");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "currentuserparams". */
void
DPScurrentuserparams(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "currentuserparams");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "category defineresource". */
void
DPSdefineresource(DPSContext ctxt, const char *category)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapLitName(&wrap_, category);
    _DPSWrapName(&wrap_, "defineresource");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "execform". */
void
DPSexecform(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "execform");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "filter". */
void
DPSfilter(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "filter");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "key findencoding". */
void
DPSfindencoding(DPSContext ctxt, const char *key)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapLitName(&wrap_, key);
    _DPSWrapName(&wrap_, "findencoding");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "key category findresource". */
void
DPSfindresource(DPSContext ctxt, const char *key, const char *category)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapLitName(&wrap_, key);
    _DPSWrapLitName(&wrap_, category);
    _DPSWrapName(&wrap_, "findresource");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "gcheck" and gets b. */
void
DPSgcheck(DPSContext ctxt, int *b)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "gcheck");
    _DPSWrapResult(&wrap_, res_, 0, dps_tBoolean, -1, b);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "globaldict". */
void
DPSglobaldict(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "globaldict");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "GlobalFontDirectory". */
void
DPSGlobalFontDirectory(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "GlobalFontDirectory");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "name glyphshow". */
void
DPSglyphshow(DPSContext ctxt, const char *name)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapLitName(&wrap_, name);
    _DPSWrapName(&wrap_, "glyphshow");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "languagelevel" and gets n. */
void
DPSlanguagelevel(DPSContext ctxt, int *n)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "languagelevel");
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, n);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "makepattern". */
void
DPSmakepattern(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "makepattern");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "product". */
void
DPSproduct(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "product");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "category resourceforall". */
void
DPSresourceforall(DPSContext ctxt, const char *category)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapLitName(&wrap_, category);
    _DPSWrapName(&wrap_, "resourceforall");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "key category resourcestatus" and gets b. */
void
DPSresourcestatus(DPSContext ctxt, const char *key, const char *category, int *b)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapLitName(&wrap_, key);
    _DPSWrapLitName(&wrap_, category);
    _DPSWrapName(&wrap_, "resourcestatus");
    _DPSWrapResult(&wrap_, res_, 0, dps_tBoolean, -1, b);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "revision" and gets n. */
void
DPSrevision(DPSContext ctxt, int *n)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "revision");
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, n);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "rootfont". */
void
DPSrootfont(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "rootfont");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "serialnumber" and gets n. */
void
DPSserialnumber(DPSContext ctxt, int *n)
{
    _DPSWrap wrap_;
    DPSResultsRec res_[1];
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "serialnumber");
    _DPSWrapResult(&wrap_, res_, 0, dps_tInt, -1, n);
    _DPSWrapEnd(&wrap_, res_, 1);
}

/* Sends "setcolor". */
void
DPSsetcolor(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "setcolor");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "setcolorrendering". */
void
DPSsetcolorrendering(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "setcolorrendering");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "setcolorspace". */
void
DPSsetcolorspace(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "setcolorspace");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "setdevparams". */
void
DPSsetdevparams(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "setdevparams");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "b setglobal". */
void
DPSsetglobal(DPSContext ctxt, int b)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapBool(&wrap_, b);
    _DPSWrapName(&wrap_, "setglobal");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "b setoverprint". */
void
DPSsetoverprint(DPSContext ctxt, int b)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapBool(&wrap_, b);
    _DPSWrapName(&wrap_, "setoverprint");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "setpagedevice". */
void
DPSsetpagedevice(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "setpagedevice");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "patternDict setpattern". */
void
DPSsetpattern(DPSContext ctxt, int patternDict)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapInt(&wrap_, patternDict);
    _DPSWrapName(&wrap_, "setpattern");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "setsystemparams". */
void
DPSsetsystemparams(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "setsystemparams");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "setuserparams". */
void
DPSsetuserparams(DPSContext ctxt)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapName(&wrap_, "setuserparams");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "b password startjob". */
void
DPSstartjob(DPSContext ctxt, int b, const char *password)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapBool(&wrap_, b);
    _DPSWrapCString(&wrap_, password);
    _DPSWrapName(&wrap_, "startjob");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

/* Sends "key category undefineresource". */
void
DPSundefineresource(DPSContext ctxt, const char *key, const char *category)
{
    _DPSWrap wrap_;
    if (!_DPSWrapBegin(&wrap_, ctxt))
        return;
    _DPSWrapLitName(&wrap_, key);
    _DPSWrapLitName(&wrap_, category);
    _DPSWrapName(&wrap_, "undefineresource");
    _DPSWrapEnd(&wrap_, NULL, 0);
}

