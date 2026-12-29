
#ifndef TEXT_EDITOR_H
#define TEXT_EDITOR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node
{
    char *text;
    struct Node *prev;
    struct Node *next;
} Node;

typedef struct
{
    Node *head;
    Node *tail;
    Node *cursor;

    int cursorLine;
    int cursorPos;

} TextEditor;

void initEditor(TextEditor *editor);
void destroyEditor(TextEditor *editor);

#endif
