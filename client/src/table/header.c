#include <stdlib.h>

#include <logger.h>
#include <renderer.h>
#include <rectangle.h>
#include <font_lib.h>
#include <font.h>

#include "include/header.h"
#include "include/cell.h"

#define HEADER_UI_MARGIN 5

struct mach_table_header_t {
    mach_table_column_t **columns;
    mach_font_t *font;

    int num_columns;
    size_t columns_arr_size;

    /* used for drawing the UI */
    int current_x;
};

mach_table_header_t *mach_table_header_create(mach_logger_t *logger,
        mach_renderer_t *renderer, mach_font_lib_t *font_lib) {
    mach_table_header_t *header = malloc(sizeof(mach_table_header_t));

    header->num_columns = 0;
    header->columns_arr_size = 2;
    header->columns = malloc(header->columns_arr_size * sizeof(void*));
    header->font = mach_font_create(font_lib, logger, renderer,
            "res/fonts/Arial.ttf", 28);

    header->current_x = HEADER_UI_MARGIN;

    /* create the default columns */
    mach_table_header_new_column(header, "Column 1",
            MACH_TABLE_COLUMN_TYPE_TEXT, "",
            logger, renderer);
    mach_table_header_new_column(header, "Column 2",
            MACH_TABLE_COLUMN_TYPE_TEXT, "",
            logger, renderer);
    mach_table_header_new_column(header, "Column 3",
            MACH_TABLE_COLUMN_TYPE_TEXT, "",
            logger, renderer);


    return header;
}

void mach_table_header_new_column(mach_table_header_t *self,
        const char *col_name, mach_table_column_type_t col_type,
        const char *col_formula, mach_logger_t *logger,
        mach_renderer_t *renderer) {
    /* resize the array if needed */
    if (self->num_columns >= self->columns_arr_size) {
        self->columns_arr_size *= 2;
        mach_table_column_t **temp = realloc(self->columns,
                self->columns_arr_size * sizeof(void*));

        if (temp) {
            self->columns = temp;
        }
    }

    /* add the column */
    self->columns[self->num_columns++] =
        mach_table_column_create(col_name, col_type,
                self->font, col_formula, 3,
                self->current_x, HEADER_UI_MARGIN, renderer, logger);

    /* now advance the current_x "pointer" */
    self->current_x += TABLE_CELL_WIDTH + TABLE_CELL_PADDING;
}

/* renders all of the text and other misc rendering items every frame */
void mach_table_header_render(mach_table_header_t *self,
        mach_renderer_t *renderer) {
    for (int col = 0; col < self->num_columns; col++) {
        mach_table_column_render(self->columns[col],
                mach_renderer_get_projection(renderer));
    }
}

void mach_table_header_destroy(mach_table_header_t *self) {
    if (self) {
        free(self->columns);
        free(self);
    }
}

