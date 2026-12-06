#ifndef TABLE_CELL_H
#define TABLE_CELL_H

#define TABLE_CELL_PADDING 3
#define TABLE_CELL_WIDTH 300
#define TABLE_CELL_HEIGHT 80
#define TABLE_CELL_MAX_LEN 511

#include <cglm/types.h>

typedef struct mach_table_cell_t mach_table_cell_t;
typedef struct mach_font_t mach_font_t;

mach_table_cell_t *mach_table_cell_create(mach_font_t *font, int x, int y, const char *value);
void mach_table_cell_render_text(mach_table_cell_t *self, unsigned int color,
        mat4 projection);
char *mach_table_cell_get_value(mach_table_cell_t *self);
void mach_table_cell_set_value(mach_table_cell_t *self, char *value);
void mach_table_cell_destroy(mach_table_cell_t *self);

#endif

