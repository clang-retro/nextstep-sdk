/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Private interfaces between the Application Kit classes. */
#ifndef APPKITPRIV_H
#define APPKITPRIV_H

#import <appkit/Application.h>
#import <appkit/View.h>
#import <appkit/graphics.h>
#import <appkit/screens.h>
#import <objc/List.h>

/* A 2-D affine transform: x' = a x + c y + tx, y' = b x + d y + ty. */
typedef struct {
    float a, b, c, d, tx, ty;
} _NXMatrix;

/* The identity transform. */
extern const _NXMatrix _NXIdentity;
/* Return m1 after m2: the transform that applies m2, then m1. */
_NXMatrix _NXMatrixConcat(_NXMatrix m1, _NXMatrix m2);
/* Return the inverse of m (the identity if m cannot be inverted). */
_NXMatrix _NXMatrixInvert(_NXMatrix m);
/* Transform a point. */
NXPoint _NXMatrixApply(_NXMatrix m, NXPoint p);
/* Transform a rectangle and return the smallest rectangle around it. */
NXRect _NXMatrixApplyRect(_NXMatrix m, const NXRect *r);

/* The list of all the windows, front to back. */
List *_NXWindowList(void);
/* The views that have the focus (lockFocus), the last one on top. */
List *_NXFocusStack(void);
/* The screen of the program. */
const NXScreen *_NXMainScreen(void);
/* The abort flag (app.m). */
extern BOOL _NXUserAbortFlag;

/* Private methods of the classes. */
@interface View (_NXPrivate)
/* The transform from the bounds of the view to the window base. */
- (_NXMatrix)_baseMatrix;
/* The transform from the bounds of the view to its superview. */
- (_NXMatrix)_superMatrix;
/* Set the superview without the other changes. */
- _setSuperview:aView;
@end

@interface Application (_NXPrivate)
- _setKeyWindow:aWindow;
- _setMainWindow:aWindow;
- (BOOL)_isModalFor:aWindow;
@end

#endif /* APPKITPRIV_H */
