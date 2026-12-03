/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The global data of the Application Kit: the application, the drawing
 * state, the pasteboard types and names, the file types and the port
 * names of the Workspace Manager. */
#include <appkit/Application.h>
#include <appkit/Listener.h>
#include <appkit/NXDataLink.h>
#include <appkit/NXSelection.h>
#include <appkit/Pasteboard.h>
#include <appkit/View.h>
#include <appkit/workspaceRequest.h>

id NXApp = nil;
int NXProcessID = 0;
int NXNullObject = 0;
const char *const NXSystemDomainName = "System";

short NXDrawingStatus = NX_DRAWING;
BOOL NXScreenDump = NO;

NXAtom NXAsciiPboardType = "NeXT plain ascii pasteboard type";
NXAtom NXPostScriptPboardType = "NeXT Encapsulated PostScript v1.2 pasteboard type";
NXAtom NXTIFFPboardType = "NeXT TIFF v4.0 pasteboard type";
NXAtom NXRTFPboardType = "NeXT Rich Text Format v1.0 pasteboard type";
NXAtom NXFilenamePboardType = "NeXT filename pasteboard type";
NXAtom NXTabularTextPboardType = "NeXT tabular text pasteboard type";
NXAtom NXFontPboardType = "NeXT font pasteboard type";
NXAtom NXRulerPboardType = "NeXT ruler pasteboard type";
NXAtom NXFileContentsPboardType = "NeXT file contents pasteboard type";
NXAtom NXColorPboardType = "NXColor pasteboard type";
NXAtom NXFindPboardType = "NeXT find pasteboard type";
NXAtom NXSelectionPboardType = "NeXT selection pasteboard type";
NXAtom NXDataLinkPboardType = "NeXT datalink pasteboard type";
NXAtom NXDataLinkFilenameExtension = "objlink";

NXAtom NXGeneralPboard = "NXGeneralPboard";
NXAtom NXFontPboard = "NXFontPboard";
NXAtom NXRulerPboard = "NXRulerPboard";
NXAtom NXFindPboard = "NXFindPboard";
NXAtom NXDragPboard = "NXDragPboard";

NXAtom NXPlainFileType = "";
NXAtom NXDirectoryFileType = "\"\"";
NXAtom NXApplicationFileType = "app";
NXAtom NXFilesystemFileType = "'/'";
NXAtom NXShellCommandFileType = "'SH'";

const char *NXWorkspaceName = "NXWorkspace";
const char *const NXWorkspaceReplyName = "NXWorkspaceReply";
