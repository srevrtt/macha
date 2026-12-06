#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#include <text.h>

#include "include/cell.h"

struct mach_table_cell_t {
    char *value;
    mach_text_t *ui_text;

    union {
        int dollars;
        char cents; // 1 byte number
        bool boolean;
        char *text;
    } data;
};

mach_table_cell_t *mach_table_cell_create(mach_font_t *font, int x, int y,
        const char *value) {
    mach_table_cell_t *cell = malloc(sizeof(mach_table_cell_t));
    cell->value = malloc(TABLE_CELL_MAX_LEN + 1);
    cell->ui_text = mach_text_create(font, x, y, value);

    return cell;
}

void mach_table_cell_render_text(mach_table_cell_t *self, unsigned int color,
        mat4 projection) {
    mach_text_render(self->ui_text, color, projection);
}

/* returns a copy of the data that's in the cell */
char *mach_table_cell_get_value(mach_table_cell_t *self) {
    char *copy = malloc(strnlen(self->value, TABLE_CELL_MAX_LEN));
    strncpy(copy, self->value, TABLE_CELL_MAX_LEN);

    return copy;
}

/* note that there is a hard limited value of 511 bytes for each cell. this is
   defined by `TABLE_CELL_MAX_LEN` defined in `cell.h` */
void mach_table_cell_set_value(mach_table_cell_t *self, char *value) {
    strncpy(self->value, value, TABLE_CELL_MAX_LEN);
}

void mach_table_cell_destroy(mach_table_cell_t *self) {
    if (self) {
        free(self->value);
        free(self);
        self = NULL;
    }
}

