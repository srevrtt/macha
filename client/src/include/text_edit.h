#ifndef TEXT_EDIT_H
#define TEXT_EDIT_H

typedef struct mach_text_edit_t mach_text_edit_t;
typedef struct mach_font_t mach_font_t;
typedef struct mach_logger_t mach_logger_t;
typedef struct mach_renderer_t mach_renderer_t;

typedef float vec4[4];
typedef vec4 mat4[4];

#include "keycodes.h"

mach_text_edit_t *mach_text_edit_create(mach_renderer_t *renderer,
                mach_logger_t *logger, mach_font_t *font, int x, int y,
                int multi_line, int max_text_len, int w, int h);
void mach_text_edit_on_keydown(mach_text_edit_t *self, mach_keycode_t kc,
                char c);
void mach_text_edit_update(mach_text_edit_t *self, mat4 projection);
void mach_text_edit_get_content(mach_text_edit_t *self, char *text, int *len);
void mach_text_edit_destroy(mach_text_edit_t *self);

#endif

