#include <stdlib.h>
#include <string.h>

#include <font.h>
#include <text.h>
#include <rectangle.h>
#include <renderer.h>

#include "include/column.h"
#include "include/cell.h"

struct mach_table_column_t {
    mach_table_column_type_t type;
    mach_text_t *text;
    mach_font_t *font;
    mach_font_info_t font_info;

    mach_table_cell_t **rows;
    int row_count;
    int rows_size;

    int current_y;
    int xpos;
    int ypos;

    char *formula;
    char *name;
};

mach_table_column_t *mach_table_column_create(const char *name,
        mach_table_column_type_t type, mach_font_t *font,
        const char *formula, int init_row_count, int x, int y,
        mach_renderer_t *renderer, mach_logger_t *logger) {
    mach_table_column_t *column = malloc(sizeof(mach_table_column_t));

    /* initialize the column data */
    // TODO: consider a resizable string for memory usage limitation
    column->formula = malloc(512 * sizeof(char));
    column->name = malloc(128 * sizeof(char));
    column->font = font;
    column->font_info = mach_font_get_info(font);

    column->current_y = y;
    column->xpos = x;
    column->ypos = y;

    /* insert the data */
    mach_table_column_update(column, name, type, formula);

    /* set how many rows we need to draw initially */
    column->rows_size = init_row_count;
    column->row_count = 0;

    /* add the rows (cells) */
    column->rows = malloc(init_row_count * sizeof(void*));

    for (int row = 0; row < init_row_count; row++) {
        mach_table_column_new_row(column, renderer, logger);
    }

    return column;
}

/* note: any argument passed to this function can be NULL (or -1 respectfully),
   except for `self`, in order to control which parameters update rather than
   updating all of them at the same time */
void mach_table_column_update(mach_table_column_t *self, const char *name,
        mach_table_column_type_t type, const char *formula) {
    if (name) {
        /* name can be a maximum of 128 bytes total */
        strncpy(self->name, name, 127);
    }

    if (formula) {
        /* formula can be a maximum of 512 bytes total */
        strncpy(self->formula, formula, 511);
    }

    if (type > -1) {
        self->type = type;
    }
}

void mach_table_column_new_row(mach_table_column_t *self,
        mach_renderer_t *renderer, mach_logger_t *logger) {
    /* resize the array if we're out of space */
    if (self->row_count >= self->rows_size) {
        self->rows_size *= 2;

        void *tmp = realloc(self->rows,
                self->rows_size * sizeof(void*));
        if (tmp) {
            self->rows = tmp;
        }
    }

    /* calculate the text positions (vertical aligned: center; horziontal
       aligned: left, with padding) */
    int y = self->ypos + self->row_count * (TABLE_CELL_HEIGHT +
            TABLE_CELL_PADDING) + (TABLE_CELL_HEIGHT -
            self->font_info.max_bearing_height) / 2;
    int x = self->xpos + y;

    /* add another row */
    mach_table_cell_t *new_cell = mach_table_cell_create(self->font, x,
            y, "");

    /* if we're at the first row (the header row), then set the name of the
       cell to the name of the column */
    if (self->row_count == 0) {
        /* avoid leaking memory by destroying the incorrect cell */
        mach_table_cell_destroy(new_cell);
        new_cell = mach_table_cell_create(self->font, x, y,
                self->name);
    }

    /* create a rectangle to display the row */
    mach_rectangle_t *rect = mach_rectangle_create(self->xpos,
            self->ypos +
                self->row_count * (TABLE_CELL_HEIGHT + TABLE_CELL_PADDING),
            TABLE_CELL_WIDTH, TABLE_CELL_HEIGHT, 4,
            0x181F28);
    mach_renderer_add_rect(renderer, logger, rect);

    /* finally we can add the actual cell to the array */
    self->rows[self->row_count++] = new_cell;
}

void mach_table_column_render(mach_table_column_t *self, mat4 projection) {
    /* render all of the rows */
    for (int row = 0; row < self->row_count; row++) {
        mach_table_cell_render_text(self->rows[row], 0xFFFFFF,
                projection);
    }
}

void mach_table_column_destroy(mach_table_column_t *self) {
    if (self) {
        free(self->formula);
        free(self->name);
        free(self);
        self = NULL;
    }
}

