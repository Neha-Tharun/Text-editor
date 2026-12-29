
#include "redo_undo.h"

void initializeStack(DynamicArrayStack *stack)
{
    stack->size = 0;
    stack->capacity = 2;

    stack->states = malloc(stack->capacity * sizeof(EditorState));

    if (stack->states == NULL)
    {
        printf("Memory allocation failed\n");
        exit(1);
    }
}

int isEmpty(DynamicArrayStack *stack)
{
    return stack->size == 0;
}

void freeEditorState(EditorState *state)
{
    for (int i = 0; i < state->lineCount; i++)
    {
        free(state->lines[i]);
    }

    free(state->lines);

    state->lines = NULL;
    state->lineCount = 0;
}

static int pushState(DynamicArrayStack *stack, EditorState state)
{
    if (stack->size == stack->capacity)
    {
        int newCapacity = stack->capacity * 2;

        EditorState *temp = realloc(stack->states,
                                    newCapacity * sizeof(EditorState));

        if (temp == NULL)
            return 0;

        stack->states = temp;
        stack->capacity = newCapacity;
    }

    stack->states[stack->size] = state;
    stack->size++;

    return 1;
}

EditorState popSnapshot(DynamicArrayStack *stack)
{
    EditorState emptyState = {NULL, 0, 0, 0};

    if (isEmpty(stack))
        return emptyState;

    stack->size--;

    return stack->states[stack->size];
}

void pushSnapshot(DynamicArrayStack *stack, TextEditor *editor)
{
    EditorState state;

    state.lineCount = 0;
    state.lines = NULL;
    state.cursorLine = editor->cursorLine;
    state.cursorPos = editor->cursorPos;

    Node *temp = editor->head;

    while (temp != NULL)
    {
        state.lineCount++;
        temp = temp->next;
    }

    state.lines = malloc(state.lineCount * sizeof(char *));

    if (state.lines == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }

    temp = editor->head;

    for (int i = 0; i < state.lineCount; i++)
    {
        state.lines[i] = malloc(strlen(temp->text) + 1);

        if (state.lines[i] == NULL)
        {
            state.lineCount = i;
            freeEditorState(&state);
            printf("Memory allocation failed\n");
            return;
        }

        strcpy(state.lines[i], temp->text);
        temp = temp->next;
    }

    if (!pushState(stack, state))
    {
        freeEditorState(&state);
        printf("Memory allocation failed\n");
    }
}

void clearStack(DynamicArrayStack *stack)
{
    while (!isEmpty(stack))
    {
        EditorState state = popSnapshot(stack);
        freeEditorState(&state);
    }
}

void freeStack(DynamicArrayStack *stack)
{
    clearStack(stack);

    free(stack->states);

    stack->states = NULL;
    stack->size = 0;
    stack->capacity = 0;
}

static int restoreSnapshot(TextEditor *editor, EditorState *state)
{
    if (state->lines == NULL || state->lineCount <= 0)
        return 0;

    TextEditor newEditor;

    newEditor.head = NULL;
    newEditor.tail = NULL;
    newEditor.cursor = NULL;
    newEditor.cursorLine = 1;
    newEditor.cursorPos = 0;

    Node *previous = NULL;

    for (int i = 0; i < state->lineCount; i++)
    {
        Node *newNode = malloc(sizeof(Node));

        if (newNode == NULL)
            goto allocation_failed;

        newNode->text = malloc(strlen(state->lines[i]) + 1);

        if (newNode->text == NULL)
        {
            free(newNode);
            goto allocation_failed;
        }

        strcpy(newNode->text, state->lines[i]);

        newNode->prev = previous;
        newNode->next = NULL;

        if (previous != NULL)
            previous->next = newNode;
        else
            newEditor.head = newNode;

        previous = newNode;
        newEditor.tail = newNode;

        if (i + 1 == state->cursorLine)
            newEditor.cursor = newNode;
    }

    if (newEditor.cursor == NULL)
        newEditor.cursor = newEditor.head;

    newEditor.cursorLine = state->cursorLine;

    if (newEditor.cursorLine < 1 ||
        newEditor.cursorLine > state->lineCount)
        newEditor.cursorLine = 1;

    int length = strlen(newEditor.cursor->text);

    newEditor.cursorPos = state->cursorPos;

    if (newEditor.cursorPos < 0)
        newEditor.cursorPos = 0;

    if (newEditor.cursorPos > length)
        newEditor.cursorPos = length;

    destroyEditor(editor);
    *editor = newEditor;

    return 1;

allocation_failed:

    while (newEditor.head != NULL)
    {
        Node *next = newEditor.head->next;

        free(newEditor.head->text);
        free(newEditor.head);

        newEditor.head = next;
    }

    return 0;
}

void recordState(TextEditor *editor,
                 DynamicArrayStack *undoStack,
                 DynamicArrayStack *redoStack)
{
    clearStack(redoStack);
    pushSnapshot(undoStack, editor);
}

int performUndo(TextEditor *editor,
                DynamicArrayStack *undoStack,
                DynamicArrayStack *redoStack)
{
    if (isEmpty(undoStack))
    {
        printf("Nothing to undo.\n");
        return 0;
    }

    pushSnapshot(redoStack, editor);

    EditorState previousState = popSnapshot(undoStack);

    if (!restoreSnapshot(editor, &previousState))
    {
        pushState(undoStack, previousState);
        printf("Undo failed.\n");
        return 0;
    }

    freeEditorState(&previousState);

    printf("Undo successful.\n");

    return 1;
}

int performRedo(TextEditor *editor,
                DynamicArrayStack *undoStack,
                DynamicArrayStack *redoStack)
{
    if (isEmpty(redoStack))
    {
        printf("Nothing to redo.\n");
        return 0;
    }

    pushSnapshot(undoStack, editor);

    EditorState nextState = popSnapshot(redoStack);

    if (!restoreSnapshot(editor, &nextState))
    {
        pushState(redoStack, nextState);
        printf("Redo failed.\n");
        return 0;
    }

    freeEditorState(&nextState);

    printf("Redo successful.\n");

    return 1;
}
