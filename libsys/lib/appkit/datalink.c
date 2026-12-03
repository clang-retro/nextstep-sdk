/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The outline of linked data. */
#include <appkit/NXDataLinkManager.h>
#include <dpsclient/psops.h>

#define THICKNESS 2.0f

/* Draw the link outline just outside aRect. */
void
NXFrameLinkRect(const NXRect *aRect, BOOL isDestination)
{
    static const float dash[] = {3.0f, 3.0f};
    float t = THICKNESS;

    if (!aRect)
        return;
    PSgsave();
    PSsetlinewidth(t);
    PSsetgray(isDestination ? NX_DKGRAY : NX_BLACK);
    if (!isDestination)
        PSsetdash(dash, 2, 0.0f);
    PSrectstroke(aRect->origin.x - t / 2, aRect->origin.y - t / 2, aRect->size.width + t,
                 aRect->size.height + t);
    PSgrestore();
}

/* The width of the link outline. */
float
NXLinkFrameThickness(void)
{
    return THICKNESS;
}
