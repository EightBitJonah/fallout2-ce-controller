#include "gamepad_keyboard.h"

#include <algorithm>
#include <ctype.h>
#include <string.h>

#include "color.h"
#include "gamepad.h"
#include "input.h"
#include "kb.h"
#include "settings.h"
#include "svga.h"
#include "text_font.h"
#include "window_manager.h"

namespace fallout {

namespace {

    constexpr int kRows = 4;
    constexpr int kColumns = 10;

    // Only characters that fonts and save files handle. The character file
    // prompt accepts fewer (see _isdoschar) and ignores the rest.
    constexpr char kPlain[kRows][kColumns + 1] = {
        "1234567890",
        "qwertyuiop",
        "asdfghjkl'",
        "zxcvbnm,.-",
    };
    constexpr char kShifted[kRows][kColumns + 1] = {
        "!@#$%^&*()",
        "QWERTYUIOP",
        "ASDFGHJKL\"",
        "ZXCVBNM:?_",
    };

    constexpr int kFont = 101;
    constexpr int kKeyWidth = 28;
    constexpr int kKeyHeight = 18;
    constexpr int kMargin = 8;
    constexpr int kHintLineHeight = 13;
    constexpr int kWidth = kColumns * kKeyWidth + kMargin * 2;
    constexpr int kHeight = kRows * kKeyHeight + kHintLineHeight * 2 + kMargin * 2 + 4;

    // Holding a direction or erase repeats, like holding a real key.
    constexpr Uint32 kRepeatDelayMs = 350;
    constexpr Uint32 kRepeatIntervalMs = 90;
    constexpr int kStickPress = 18000;

    enum class Shift {
        Off,
        Once, // the next letter only
        Locked,
    };

    enum Control {
        CONTROL_UP,
        CONTROL_DOWN,
        CONTROL_LEFT,
        CONTROL_RIGHT,
        CONTROL_TYPE,
        CONTROL_ERASE,
        CONTROL_SPACE,
        CONTROL_SHIFT,
        CONTROL_DONE,
        CONTROL_CANCEL,
        CONTROL_COUNT,
    };

    struct ControlState {
        bool held = false;
        Uint32 nextRepeat = 0;
    };

    bool isOpen = false;
    bool isVisible = false;
    int window = -1;
    int row = 0;
    int column = 0;
    Shift shift = Shift::Off;
    ControlState controls[CONTROL_COUNT];

    char keyAt(int keyRow, int keyColumn)
    {
        return (shift == Shift::Off ? kPlain : kShifted)[keyRow][keyColumn];
    }

    void drawText(const char* text, int centerX, int y, Color color)
    {
        const int width = fontGetStringWidth(text);
        fontDrawText(windowGetBuffer(window) + kWidth * y + centerX - width / 2, text, width, kWidth, color);
    }

    void draw()
    {
        // Prompts draw with whatever font is current, so put it back.
        ScopedFont font(kFont);

        windowFill(window, 0, 0, kWidth, kHeight, COLOR_BLACK);
        windowDrawRect(window, 0, 0, kWidth - 1, kHeight - 1, COLOR_DARK_YELLOW);

        const int textOffset = (kKeyHeight - fontGetLineHeight()) / 2;
        for (int keyRow = 0; keyRow < kRows; keyRow++) {
            for (int keyColumn = 0; keyColumn < kColumns; keyColumn++) {
                const bool selected = keyRow == row && keyColumn == column;
                const int x = kMargin + keyColumn * kKeyWidth;
                const int y = kMargin + keyRow * kKeyHeight;
                if (selected) {
                    windowFill(window, x + 1, y + 1, kKeyWidth - 2, kKeyHeight - 2, COLOR_GREEN);
                }
                const char label[] = { keyAt(keyRow, keyColumn), '\0' };
                drawText(label, x + kKeyWidth / 2, y + textOffset, selected ? COLOR_BLACK : COLOR_GREEN);
            }
        }

        const int hintY = kMargin + kRows * kKeyHeight + 4;
        drawText("A Type   B Erase   X Space", kWidth / 2, hintY, COLOR_DARK_YELLOW);
        drawText(shift == Shift::Locked ? "Y CAPS   Start Done   Back Cancel" : "Y Shift   Start Done   Back Cancel",
            kWidth / 2, hintY + kHintLineHeight, COLOR_DARK_YELLOW);

        windowRefresh(window);
    }

    void show()
    {
        isVisible = true;
        draw();
        windowShow(window);
    }

    // Put the keyboard on whichever side of the prompt has more room.
    int chooseY(int promptWindow)
    {
        const int screenHeight = screenGetHeight();
        Rect prompt;
        if (promptWindow == -1 || windowGetRect(promptWindow, &prompt) == -1) {
            return screenHeight - kHeight;
        }

        const int above = prompt.top;
        const int below = screenHeight - prompt.bottom - 1;
        const int y = below >= above
            ? prompt.bottom + 1 + std::min(8, std::max(0, below - kHeight))
            : prompt.top - kHeight - std::min(8, std::max(0, above - kHeight));
        return std::clamp(y, 0, std::max(0, screenHeight - kHeight));
    }

    // True on the first frame of a press and then at the repeat rate.
    bool pressed(Control control, bool held, bool repeats)
    {
        ControlState& state = controls[control];
        const Uint32 now = SDL_GetTicks();
        bool fire = false;
        if (held && !state.held) {
            fire = true;
            state.nextRepeat = now + kRepeatDelayMs;
        } else if (held && repeats && SDL_TICKS_PASSED(now, state.nextRepeat)) {
            fire = true;
            state.nextRepeat = now + kRepeatIntervalMs;
        }
        state.held = held;
        return fire;
    }

    void type(char ch)
    {
        enqueueInputEvent(static_cast<unsigned char>(ch));
        if (shift == Shift::Once && isalpha(static_cast<unsigned char>(ch))) {
            shift = Shift::Off;
        }
    }

} // namespace

void gamepadKeyboardOpen(int win, bool capitalize)
{
    if (isOpen || !gamepadIsOpen() || !settings.gamepad.on_screen_keyboard) {
        return;
    }

    window = windowCreate((screenGetWidth() - kWidth) / 2, chooseY(win), kWidth, kHeight, COLOR_BLACK,
        WINDOW_HIDDEN | WINDOW_MOVE_ON_TOP);
    if (window == -1) {
        return;
    }

    isOpen = true;
    isVisible = false;
    row = 1;
    column = 0;
    shift = capitalize ? Shift::Once : Shift::Off;
    for (ControlState& control : controls) {
        control = {};
    }

    // The press that opened the prompt may still be held. Don't type with it.
    gamepadSwallowUntilRelease();

    if (gamepadControlsCursor()) {
        show();
    }
}

void gamepadKeyboardClose()
{
    if (!isOpen) {
        return;
    }

    windowDestroy(window);
    window = -1;
    isOpen = false;
    isVisible = false;

    // Don't let the press that finished the prompt act on the screen behind it.
    gamepadSwallowUntilRelease();
}

bool gamepadKeyboardIsOpen()
{
    return isOpen;
}

void gamepadKeyboardPoll(SDL_GameController* gamepad)
{
    const auto button = [gamepad](SDL_GameControllerButton id) {
        return SDL_GameControllerGetButton(gamepad, id) != 0;
    };
    const int stickX = SDL_GameControllerGetAxis(gamepad, SDL_CONTROLLER_AXIS_LEFTX);
    const int stickY = SDL_GameControllerGetAxis(gamepad, SDL_CONTROLLER_AXIS_LEFTY);
    // One axis at a time, so a slightly diagonal push doesn't skip sideways.
    const bool horizontal = abs(stickX) > abs(stickY);

    const bool up = pressed(CONTROL_UP, button(SDL_CONTROLLER_BUTTON_DPAD_UP) || (!horizontal && stickY < -kStickPress), true);
    const bool down = pressed(CONTROL_DOWN, button(SDL_CONTROLLER_BUTTON_DPAD_DOWN) || (!horizontal && stickY > kStickPress), true);
    const bool left = pressed(CONTROL_LEFT, button(SDL_CONTROLLER_BUTTON_DPAD_LEFT) || (horizontal && stickX < -kStickPress), true);
    const bool right = pressed(CONTROL_RIGHT, button(SDL_CONTROLLER_BUTTON_DPAD_RIGHT) || (horizontal && stickX > kStickPress), true);
    const bool typeKey = pressed(CONTROL_TYPE, button(SDL_CONTROLLER_BUTTON_A), false);
    const bool erase = pressed(CONTROL_ERASE, button(SDL_CONTROLLER_BUTTON_B), true);
    const bool space = pressed(CONTROL_SPACE, button(SDL_CONTROLLER_BUTTON_X), false);
    const bool toggleShift = pressed(CONTROL_SHIFT, button(SDL_CONTROLLER_BUTTON_Y), false);
    const bool done = pressed(CONTROL_DONE, button(SDL_CONTROLLER_BUTTON_START), false);
    const bool cancel = pressed(CONTROL_CANCEL, button(SDL_CONTROLLER_BUTTON_BACK), false);

    if (!(up || down || left || right || typeKey || erase || space || toggleShift || done || cancel)) {
        return;
    }

    // Opened with the mouse: the first press only brings the keyboard up.
    if (!isVisible) {
        show();
        return;
    }

    if (up) row = (row + kRows - 1) % kRows;
    if (down) row = (row + 1) % kRows;
    if (left) column = (column + kColumns - 1) % kColumns;
    if (right) column = (column + 1) % kColumns;
    if (toggleShift) {
        shift = shift == Shift::Off ? Shift::Once : (shift == Shift::Once ? Shift::Locked : Shift::Off);
    }
    if (typeKey) type(keyAt(row, column));
    if (space) enqueueInputEvent(KEY_SPACE);
    if (erase) enqueueInputEvent(KEY_BACKSPACE);
    if (done) enqueueInputEvent(KEY_RETURN);
    if (cancel) enqueueInputEvent(KEY_ESCAPE);

    draw();
}

} // namespace fallout
