#ifndef GAMEPAD_KEYBOARD_H
#define GAMEPAD_KEYBOARD_H

#include <SDL.h>

namespace fallout {

// On-screen keyboard for typing with a controller.
//
// Every in-game text prompt brackets its loop with beginTextInput() and
// endTextInput(), which open and close this keyboard. It only enqueues the same
// key codes a real keyboard would, so the prompts need no changes of their own
// and a real keyboard keeps working next to it.

// Prepare the keyboard for the prompt in window `win`. It appears right away if
// the controller was used last, otherwise on the first controller press.
// `capitalize` starts with Shift on, for prompts that start out empty.
void gamepadKeyboardOpen(int win, bool capitalize);
void gamepadKeyboardClose();

// True while a text prompt owns the controller.
bool gamepadKeyboardIsOpen();

// Read the controller. Called from gamepadPoll() instead of the normal controls.
void gamepadKeyboardPoll(SDL_GameController* gamepad);

} // namespace fallout

#endif /* GAMEPAD_KEYBOARD_H */
