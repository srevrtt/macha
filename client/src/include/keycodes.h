#ifndef KEYCODES_H
#define KEYCODES_H

#define MACH_KC_ENTER 0x0A
#define MACH_KC_BACKSPACE 0x7F

/* use when there isn't an ASCII-equivalent to a key press (e.g. left arrow) */
typedef enum {
    MACH_KC_NONE,
    MACH_KC_UNKNOWN,
    MACH_KC_LEFT_ARROW,
    MACH_KC_RIGHT_ARROW,
    MACH_KC_UP_ARROW,
    MACH_KC_DOWN_ARROW,
} mach_keycode_t;

#endif

