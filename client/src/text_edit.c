#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#include "include/renderer.h"
#include "include/rectangle.h"
#include "include/font.h"
#include "include/text.h"
#include "include/text_edit.h"

#include <cglm/cglm.h>

struct mach_text_edit_t {
    mach_font_info_t font_info;

    int x;
    int y;
    int w;
    int h;

    bool multi_line;
    bool selected;
    int max_text_len;

    mach_text_t **lines;
    char **lines_text;
    int *text_len;

    ivec2 cursor_pos;
    mach_rectangle_t *cursor;
    mach_text_size_t current_text_size;
    bool text_update_queue;

    int num_lines;
    int current_line;
    int lines_size;
};

mach_text_edit_t *mach_text_edit_create(mach_renderer_t *renderer,
        mach_logger_t *logger, mach_font_t *font, int x, int y, int multi_line,
        int max_text_len, int w, int h) {
    mach_text_edit_t *self = malloc(sizeof(mach_text_edit_t));
    self->font_info = mach_font_get_info(font);

    self->x = x;
    self->y = y;
    self->w = w;
    self->h = h;
    self->max_text_len = max_text_len;

    self->multi_line = multi_line;
    self->selected = true;
    self->text_update_queue = false;

    self->text_len = 0;
    self->num_lines = 1;
    self->lines_size = 1;
    self->current_line = 0;

    if (multi_line) {
        self->lines_size = 4; // start with 4 lines
    }

    self->lines = malloc(self->lines_size * sizeof(void*));
    self->lines[0] = mach_text_create(font, x, y, "");

    self->lines_text = malloc(self->lines_size * sizeof(void*));
    self->lines_text[0] = malloc(self->max_text_len);
    self->lines_text[0][0] = '\0';

    self->text_len = malloc(self->lines_size * sizeof(int));
    self->text_len[0] = 0;

    /* create the cursor rectangle */
    ivec2 cursor_pos = { x, y + 2 - self->font_info.max_glyph_height };
    self->cursor = mach_rectangle_create(cursor_pos[0], cursor_pos[1],
            3, self->font_info.max_glyph_height + 4, 0, 0xFFFFFF);
    mach_renderer_add_rect(renderer, logger, self->cursor);

    return self;
}

void mach_text_edit_on_keydown(mach_text_edit_t *self, mach_keycode_t kc,
        char c) {
    if (self->selected && kc != MACH_KC_UNKNOWN) {
        int current = self->current_line;

        /* backspace character */
        if (c == MACH_KC_BACKSPACE) {
            if (self->text_len[current] == 0) return;

            self->text_len[current]--;
            self->lines_text[current][self->text_len[current]] = '\0';

            mach_text_change(self->lines[current],
                    self->lines_text[current]);
            self->text_update_queue = true;

            return;
        }

        /* newline */
        if (c == MACH_KC_ENTER && self->multi_line) {
            // TODO

            return;
        }

        /* left arrow key */
        if (kc == MACH_KC_LEFT_ARROW) {
            printf("Left arrow pressed\n");
            return;
        }

        /* make sure the key is indeed a character */
        if (kc != MACH_KC_NONE) {
            return;
        }

        /* first, update the text buffer */
        if (self->text_len[current] < self->max_text_len) {
            self->lines_text[current][self->text_len[current]++] = c;
            self->lines_text[current][self->text_len[current]] = '\0';
        }

        mach_text_change(self->lines[current],
                self->lines_text[current]);
        self->text_update_queue = true;
    }
}

void mach_text_edit_update(mach_text_edit_t *self, mat4 projection) {
    /* render the text */
    self->current_text_size = mach_text_render(self->lines[0],
            0xDDDDDD, projection);

    /* update the cursor if requested */
    if (self->text_update_queue) {
        self->cursor_pos[0] = self->current_text_size.width;

        mach_rectangle_transform(self->cursor, self->cursor_pos[0],
                -1, -1, -1);
        self->text_update_queue = false;
    }
}

/* note: this function does allocate the text buffer passed into it, so it can
   be NULL */
void mach_text_edit_get_content(mach_text_edit_t *self, char *text, int *len) {
    /* if multi-line, stitch the lines together and return that buffer */
    if (self->multi_line) {
        /* make a pass to determine the total length of the string */
        int total_len = self->text_len[0];

        for (int line = 1; line < self->num_lines; line++) {
            /* add space for newline character (hence the +1) */
            total_len += self->text_len[line] + 1;
        }

        *len = total_len;

        /* next, allocate the buffer with space for null terminator */
        int current_len = 0;
        size_t size = (total_len + 1) * sizeof(char);
        text = malloc(size);

        /* finally, copy the first line, then make passes to copy the rest */
        strncpy(text, self->lines_text[0], self->text_len[0]);

        for (int line = 0; line < self->num_lines; line++) {
            strncat(text, self->lines_text[line], self->text_len[line]);

            /* add newline and the null terminator */
            current_len += self->text_len[line];
            text[current_len] = '\n';
            text[current_len++] = '\0';
        }

        return;
    }

    /* if we're just copying one line, it's a lot simpler... */
    *len = self->text_len[0];
    text = malloc(*len);
    strncpy(text, self->lines_text[0], *len);
}

void mach_text_edit_destroy(mach_text_edit_t *self) {
    if (self) {
        free(self);
    }
}

