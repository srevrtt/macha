#ifndef WINDOW_H
#define WINDOW_H

#include "keycodes.h"

typedef struct mach_logger_t mach_logger_t;
typedef struct mach_window_t mach_window_t;

mach_window_t *mach_window_create(mach_logger_t *logger, int width, int height,
		char *title);
void mach_window_keydown_callback(mach_window_t *self, void *userdata,
		void (*fn)(char, mach_keycode_t, void*));
void mach_window_keyup_callback(mach_window_t *self, void *userdata,
		void (*fn)(char, mach_keycode_t, void*));
void mach_window_mouseup_left_callback(mach_window_t *self, void *userdata,
		void (*fn)(int, int, void*));
int mach_window_should_close(mach_window_t *self);
void mach_window_get_size(mach_window_t *self, int *width, int *height);
void mach_window_swap_buffers(mach_window_t *self);
void mach_window_update(mach_window_t *self);
void mach_window_destroy(mach_window_t *self);

#endif

