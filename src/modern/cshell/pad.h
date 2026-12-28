// pad.h -- the controller in the client shell (docs/MODERN.md, M-17).
//
// The engine gives an XInput controller to the bindings as the device
// "##gamepad" (src/engine/client/m17_gamepad.h), so its buttons work as the
// keys do, and the joystick menu can change them. This file adds what the
// bindings cannot do:
//
//   - the default bindings of the buttons, one time (PadLayout 0 gives them
//     again at the next start of the game);
//   - the left stick moves the player: the travel of the stick is the speed;
//   - the right stick turns the view: the travel of the stick is a speed;
//   - the menus: the pad gives the arrow keys, Enter and Escape.
//
// The console variables (the engine saves them in autoexec.cfg):
//   PadLookSpeed     1: three radians in a second to the side, two up and down
//   PadLookCurve     2: the power of the travel (1: linear)
//   PadLookDeadZone  0.2
//   PadMoveDeadZone  0.2
// c_JoyInvert (the joystick menu) turns the up and down of the view over.
//
// Modern build only (KISSSRC_MODERN).

#ifndef __MODERN_PAD_H__
#define __MODERN_PAD_H__

class CClientShell;

// At the start of each frame: reads the pad, and gives its keys to the shell.
void		ModernPadUpdate(CClientShell *pShell);

// The turn of the view in this frame, in radians. Positive is right and down.
void		ModernPadLook(float *pYaw, float *pPitch, float fFrameTime);

// The left stick: right, forward, and the part of the full speed. False if
// the stick is in the middle.
bool		ModernPadMove(float *pRight, float *pForward, float *pSpeed);

#endif  // __MODERN_PAD_H__
