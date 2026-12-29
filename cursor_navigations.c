
#include "cursor_navigations.h"

void moveCursorLeft(TextEditor *editor)
{
    if (editor->cursorPos > 0)
    {
        editor->cursorPos--;
    }
    else if (editor->cursor->prev != NULL)
    {
        editor->cursor = editor->cursor->prev;
        editor->cursorLine--;
        editor->cursorPos = strlen(editor->cursor->text);
    }
}

void moveCursorRight(TextEditor *editor)
{
    int length = strlen(editor->cursor->text);

    if (editor->cursorPos < length)
    {
        editor->cursorPos++;
    }
    else if (editor->cursor->next != NULL)
    {
        editor->cursor = editor->cursor->next;
        editor->cursorLine++;
        editor->cursorPos = 0;
    }
}

void moveCursorUp(TextEditor *editor)
{
    if (editor->cursor->prev != NULL)
    {
        editor->cursor = editor->cursor->prev;
        editor->cursorLine--;

        int length = strlen(editor->cursor->text);

        if (editor->cursorPos > length)
        {
            editor->cursorPos = length;
        }
    }
}

void moveCursorDown(TextEditor *editor)
{
    if (editor->cursor->next != NULL)
    {
        editor->cursor = editor->cursor->next;
        editor->cursorLine++;

        int length = strlen(editor->cursor->text);

        if (editor->cursorPos > length)
        {
            editor->cursorPos = length;
        }
    }
}

void jumpToStartOfLine(TextEditor *editor)
{
    editor->cursorPos = 0;
}

void jumpToEndOfLine(TextEditor *editor)
{
    editor->cursorPos = strlen(editor->cursor->text);
}

void jumpToStartOfFile(TextEditor *editor)
{
    editor->cursor = editor->head;
    editor->cursorLine = 1;
    editor->cursorPos = 0;
}

void jumpToEndOfFile(TextEditor *editor)
{
    editor->cursor = editor->tail;
    editor->cursorLine = 1;

    Node *temp = editor->head;

    while (temp != editor->tail)
    {
        editor->cursorLine++;
        temp = temp->next;
    }

    editor->cursorPos = strlen(editor->cursor->text);
}
