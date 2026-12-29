
#ifndef REDO_UNDO_H
#define REDO_UNDO_H

#include "text_editor.h"

typedef struct
{
    char **lines;
    int lineCount;
    int cursorLine;
    int cursorPos;
} EditorState;

typedef struct
{
    EditorState *states;
    int size;
    int capacity;
} DynamicArrayStack;

void initializeStack(DynamicArrayStack *stack);
void pushSnapshot(DynamicArrayStack *stack, TextEditor *editor);
EditorState popSnapshot(DynamicArrayStack *stack);
int isEmpty(DynamicArrayStack *stack);
void freeEditorState(EditorState *state);
void clearStack(DynamicArrayStack *stack);
void freeStack(DynamicArrayStack *stack);

void recordState(TextEditor *editor,
                 DynamicArrayStack *undoStack,
                 DynamicArrayStack *redoStack);

int performUndo(TextEditor *editor,
                DynamicArrayStack *undoStack,
                DynamicArrayStack *redoStack);

int performRedo(TextEditor *editor,
                DynamicArrayStack *undoStack,
                DynamicArrayStack *redoStack);

#endif
