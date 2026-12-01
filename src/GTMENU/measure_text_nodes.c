typedef union {
    int raw;
    struct {
        unsigned short width;
        unsigned short height;
    } s;
} TextExtent;

typedef struct {
    unsigned int type;
    int x;
    int y;
    char *text;
} TextCommand;

typedef struct TextNode {
    TextCommand *command;
    struct TextNode *next;
} TextNode;

extern TextExtent measure_text_span(TextExtent, char *);
extern TextExtent measure_text_control(TextExtent, unsigned char);

TextExtent measure_text_nodes(TextNode *list)
{
    TextExtent bounds;
    TextExtent cursor;
    TextNode *node;

    bounds.raw = 0;
    cursor.raw = 0;
    node = list;
    while (node != 0) {
        if (node->command->type == 0x8000)
            cursor = measure_text_span(cursor, node->command->text);
        else
            cursor = measure_text_control(cursor, *(unsigned char *)node->command - 8);
        bounds.s.width = bounds.s.width < cursor.s.width ? cursor.s.width : bounds.s.width;
        node = node->next;
    }
    bounds.s.height += cursor.s.height;
    return bounds;
}
