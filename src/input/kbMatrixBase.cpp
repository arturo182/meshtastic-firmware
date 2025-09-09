#include "kbMatrixBase.h"
#include "configuration.h"

#ifdef INPUTBROKER_MATRIX_TYPE

const byte keys_cols[] = KEYS_COLS;
const byte keys_rows[] = KEYS_ROWS;

#define KEY_NONE  0x00
#define KEY_BSPC  0x08
#define KEY_TAB   0x09
#define KEY_ENTER 0x0d
#define KEY_SYM   0x13
#define KEY_SHIFT 0x1a
#define KEY_ESC   0x1b
#define KEY_LEFT  0xb4
#define KEY_UP    0xb5
#define KEY_DOWN  0xb6
#define KEY_RIGHT 0xb7

#if INPUTBROKER_MATRIX_TYPE == 1

#define LAYER_COUNT 3

unsigned char KeyMap[LAYER_COUNT][sizeof(keys_rows)][sizeof(keys_cols)] = {{{' ', '.', 'm', 'n', 'b', KEY_DOWN},
                                                                  {KEY_ENTER, 'l', 'k', 'j', 'h', KEY_LEFT},
                                                                  {'p', 'o', 'i', 'u', 'y', KEY_UP},
                                                                  {KEY_BSPC, 'z', 'x', 'c', 'v', KEY_RIGHT},
                                                                  {'a', 's', 'd', 'f', 'g', 0x09},
                                                                  {'q', 'w', 'e', 'r', 't', KEY_SHIFT}},
                                                                 {// SHIFT
                                                                  {':', ';', 'M', 'N', 'B', KEY_DOWN},
                                                                  {KEY_ENTER, 'L', 'K', 'J', 'H', KEY_LEFT},
                                                                  {'P', 'O', 'I', 'U', 'Y', KEY_UP},
                                                                  {KEY_BSPC, 'Z', 'X', 'C', 'V', KEY_RIGHT},
                                                                  {'A', 'S', 'D', 'F', 'G', 0x09},
                                                                  {'Q', 'W', 'E', 'R', 'T', KEY_SHIFT}},
                                                                 {// SHIFT-SHIFT
                                                                  {'_', ',', '>', '<', '"', '{'},
                                                                  {'~', '-', '*', '&', '+', '['},
                                                                  {'0', '9', '8', '7', '6', '}'},
                                                                  {'=', '(', ')', '?', '/', ']'},
                                                                  {'!', '@', '#', '$', '%', '\\'},
                                                                  {'1', '2', '3', '4', '5', KEY_SHIFT}}};

#elif INPUTBROKER_MATRIX_TYPE == 2

#define LAYER_COUNT 4

unsigned char KeyMap[LAYER_COUNT][sizeof(keys_rows)][sizeof(keys_cols)] = {
    {
        { KEY_ESC,   'q',  'w',  'e',  'r', 't', 'y', 'u', 'i', 'o',      'p',      KEY_BSPC  },
        { KEY_TAB,   'a',  's',  'd',  'f', 'g', 'h', 'j', 'k', 'l',      '\'',     KEY_ENTER },
        { KEY_SHIFT, 'z',  'x',  'c',  'v', 'b', 'n', 'm', '.', '/',      KEY_UP,   KEY_SHIFT },
        { KEY_SYM,   0x00, 0x00, 0x00, ' ', ' ', ' ', ' ', ' ', KEY_LEFT, KEY_DOWN, KEY_RIGHT }
    },
    { // SHIFT

        { KEY_ESC,   'Q',  'W',  'E',  'R', 'T', 'Y', 'U', 'I', 'O',      'P',      KEY_BSPC  },
        { KEY_TAB,   'A',  'S',  'D',  'F', 'G', 'H', 'J', 'K', 'L',      '"',      KEY_ENTER },
        { KEY_SHIFT, 'Z',  'X',  'C',  'V', 'B', 'N', 'M', '>', '?',      KEY_UP,   KEY_SHIFT },
        { KEY_SYM,   0x00, 0x00, 0x00, ' ', ' ', ' ', ' ', ' ', KEY_LEFT, KEY_DOWN, KEY_RIGHT }
    },
    { // SYM

        { '`',       '1',  '2',  '3',  'R', 'T', 'Y', '-', '=',  '[',      ']',      KEY_BSPC  },
        { KEY_TAB,   '4',  '5',  '6',  'F', 'G', 'H', 'J', '\\', ';',      '\'',     KEY_ENTER },
        { KEY_SHIFT, '7',  '8',  '9',  '0', 'B', 'N', ',', '.',  '/',      KEY_UP,   KEY_SHIFT },
        { KEY_SYM,   0x00, 0x00, 0x00, ' ', ' ', ' ', ' ', ' ',  KEY_LEFT, KEY_DOWN, KEY_RIGHT }
    },
    { // SYM + SHIFT

        { '~',       '!',  '@',  '#',  'R', 'T', 'Y', '_', '+', '{',      '}',      KEY_BSPC  },
        { KEY_TAB,   '$',  '%',  '^',  'F', 'G', 'H', 'J', '|', ':',      '"',      KEY_ENTER },
        { KEY_SHIFT, '&',  '*',  '(',  ')', 'B', 'N', '<', '>', '?',      KEY_UP,   KEY_SHIFT },
        { KEY_SYM,   0x00, 0x00, 0x00, ' ', ' ', ' ', ' ', ' ', KEY_LEFT, KEY_DOWN, KEY_RIGHT }
    },
};

#endif

KbMatrixBase::KbMatrixBase(const char *name) : concurrency::OSThread(name)
{
    this->_originName = name;
}

int32_t KbMatrixBase::runOnce()
{
    if (!INPUTBROKER_MATRIX_TYPE) {
        // Input device is not requested.
        return disable();
    }

    if (firstTime) {
        // This is the first time the OSThread library has called this function, so do port setup
        firstTime = 0;
        for (byte i = 0; i < sizeof(keys_rows); i++) {
            pinMode(keys_rows[i], OUTPUT);
            digitalWrite(keys_rows[i], HIGH);
        }
        for (byte i = 0; i < sizeof(keys_cols); i++) {
            pinMode(keys_cols[i], INPUT_PULLUP);
        }
    }

    key = KEY_NONE;

    if (INPUTBROKER_MATRIX_TYPE == 1) {
        // scan for keypresses
        for (byte i = 0; i < sizeof(keys_rows); i++) {
            digitalWrite(keys_rows[i], LOW);
            for (byte j = 0; j < sizeof(keys_cols); j++) {
                if (digitalRead(keys_cols[j]) == LOW) {
                    key = KeyMap[layer][i][j];
                }
            }
            digitalWrite(keys_rows[i], HIGH);
        }
        // debounce
        if (key != prevkey) {
            if (key != 0) {
                LOG_DEBUG("Key 0x%x pressed", key);
                // reset shift now that we have a keypress
                InputEvent e;
                e.inputEvent = INPUT_BROKER_NONE;
                e.source = this->_originName;
                e.kbchar = 0;
                switch (key) {
                case KEY_ESC:
                    e.inputEvent = INPUT_BROKER_CANCEL;
                    break;
                case KEY_BSPC:
                    e.inputEvent = INPUT_BROKER_BACK;
                    break;
                case KEY_UP:
                    e.inputEvent = INPUT_BROKER_UP;
                    break;
                case KEY_DOWN:
                    e.inputEvent = INPUT_BROKER_DOWN;
                    break;
                case KEY_LEFT:
                    e.inputEvent = INPUT_BROKER_LEFT;
                    break;
                case KEY_RIGHT:
                    e.inputEvent = INPUT_BROKER_RIGHT;
                    break;
                case KEY_ENTER:
                    e.inputEvent = INPUT_BROKER_SELECT;
                    break;
                case KEY_NONE:
                    e.inputEvent = INPUT_BROKER_NONE;
                    break;
                case KEY_SHIFT:
                    layer++;
                    if (layer > LAYER_COUNT - 1) {
                        layer = 0;
                    }
                    break;
                default: // all other keys
                    e.inputEvent = INPUT_BROKER_ANYKEY;
                    e.kbchar = key;
                    break;
                }
                if (e.inputEvent != INPUT_BROKER_NONE) {
                    this->notifyObservers(&e);
                }
            }
            prevkey = key;
        }
    } else if (INPUTBROKER_MATRIX_TYPE == 2) {
        bool shift_pressed = false;

        // scan for keypresses
        for (byte i = 0; i < sizeof(keys_rows); i++) {
            digitalWrite(keys_rows[i], LOW);
            for (byte j = 0; j < sizeof(keys_cols); j++) {
                if (digitalRead(keys_cols[j]) == LOW) {
                    if (KeyMap[layer][i][j] == KEY_SHIFT) {
                        shift_pressed = true;
                    } else {
                        key = KeyMap[layer][i][j];
                    }
                }
            }
            digitalWrite(keys_rows[i], HIGH);
        }

        layer = (symOn ? 2 : 0) + (shift_pressed ? 1 : 0);

        // debounce
        if (key != prevkey) {
            if (key != 0) {
                LOG_DEBUG("Key 0x%x pressed (layer %d, shift_pressed %d, symOn %d)", key, layer, shift_pressed, symOn);
                // reset shift now that we have a keypress
                InputEvent e;
                e.inputEvent = INPUT_BROKER_NONE;
                e.source = this->_originName;
                e.kbchar = 0;
                switch (key) {
                case KEY_ESC:
                    e.inputEvent = INPUT_BROKER_CANCEL;
                    break;
                case KEY_BSPC:
                    e.inputEvent = INPUT_BROKER_BACK;
                    break;
                case KEY_UP:
                    e.inputEvent = INPUT_BROKER_UP;
                    break;
                case KEY_DOWN:
                    e.inputEvent = INPUT_BROKER_DOWN;
                    break;
                case KEY_LEFT:
                    e.inputEvent = INPUT_BROKER_LEFT;
                    break;
                case KEY_RIGHT:
                    e.inputEvent = INPUT_BROKER_RIGHT;
                    break;
                case KEY_ENTER:
                    e.inputEvent = INPUT_BROKER_SELECT;
                    break;
                case KEY_NONE:
                    e.inputEvent = INPUT_BROKER_NONE;
                    break;
                case KEY_SYM:
                    symOn = !symOn;
                    e.inputEvent = INPUT_BROKER_ANYKEY;
                    e.kbchar = symOn ? INPUT_BROKER_MSG_FN_SYMBOL_ON : INPUT_BROKER_MSG_FN_SYMBOL_OFF;
                    break;
                default: // all other keys
                    e.inputEvent = INPUT_BROKER_ANYKEY;
                    e.kbchar = key;
                    break;
                }
                if (e.inputEvent != INPUT_BROKER_NONE) {
                    this->notifyObservers(&e);
                }
            }
            prevkey = key;
        }
    } else {
        LOG_WARN("Unknown kb_model 0x%02x", INPUTBROKER_MATRIX_TYPE);
        return disable();
    }
    return 50; // Keyscan every 50msec to avoid key bounce
}

#endif // INPUTBROKER_MATRIX_TYPE
