#ifndef COLUMN_H
#define COLUMN_H

#include <cglm/types.h>

typedef enum {
    MACH_TABLE_COLUMN_TYPE_DOLLARS,
    MACH_TABLE_COLUMN_TYPE_BOOL,
    MACH_TABLE_COLUMN_TYPE_TEXT
} mach_table_column_type_t;

typedef struct mach_table_column_t mach_table_column_t;
typedef struct mach_font_t mach_font_t;
typedef struct mach_renderer_t mach_renderer_t;
typedef struct mach_logger_t mach_logger_t;

mach_table_column_t *mach_table_column_create(const char *name,
        mach_table_column_type_t type, mach_font_t *font,
        const char *formula, int init_row_count, int x, int y,
        mach_renderer_t *renderer, mach_logger_t *logger);
void mach_table_column_update(mach_table_column_t *self, const char *name,
        mach_table_column_type_t type, const char *formula);
void mach_table_column_new_row(mach_table_column_t *self,
        mach_renderer_t *renderer, mach_logger_t *logger);
void mach_table_column_render(mach_table_column_t *self, mat4 projection);
void mach_table_column_destroy(mach_table_column_t *self);

#endif

