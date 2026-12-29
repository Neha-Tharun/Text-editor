
#include "text_ops.h"

static char *clipboard = NULL;

void insertText(TextEditor *editor, const char *text)
{
    if (editor->cursor == NULL || text == NULL)
        return;

    Node *current = editor->cursor;

    int oldLength = strlen(current->text);
    int insertLength = strlen(text);

    if (editor->cursorPos < 0 || editor->cursorPos > oldLength)
        return;

    char *newText = malloc(oldLength + insertLength + 1);

    if (newText == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }

    strncpy(newText, current->text, editor->cursorPos);
    newText[editor->cursorPos] = '\0';

    strcat(newText, text);
    strcat(newText, current->text + editor->cursorPos);

    free(current->text);
    current->text = newText;

    editor->cursorPos += insertLength;

    printf("Text inserted successfully.\n");
}

void deleteCharacters(TextEditor *editor, int numChars)
{
    if (editor->cursor == NULL)
        return;

    Node *current = editor->cursor;
    int length = strlen(current->text);

    if (numChars <= 0 || editor->cursorPos < 0 ||
        editor->cursorPos > length)
    {
        printf("Invalid deletion request.\n");
        return;
    }

    if (numChars > editor->cursorPos)
    {
        printf("Not enough characters before cursor.\n");
        return;
    }

    memmove(current->text + editor->cursorPos - numChars,
            current->text + editor->cursorPos,
            length - editor->cursorPos + 1);

    editor->cursorPos -= numChars;

    printf("Characters deleted successfully.\n");
}

void deleteLine(TextEditor *editor)
{
    if (editor->cursor == NULL)
        return;

    Node *current = editor->cursor;
    Node *nextNode = current->next;
    Node *prevNode = current->prev;

    if (prevNode != NULL)
        prevNode->next = nextNode;
    else
        editor->head = nextNode;

    if (nextNode != NULL)
        nextNode->prev = prevNode;
    else
        editor->tail = prevNode;

    free(current->text);
    free(current);

    if (nextNode != NULL)
        editor->cursor = nextNode;
    else if (prevNode != NULL)
        editor->cursor = prevNode;
    else
    {
        Node *newNode = malloc(sizeof(Node));

        if (newNode == NULL)
        {
            editor->head = NULL;
            editor->tail = NULL;
            editor->cursor = NULL;
            editor->cursorLine = 0;
            editor->cursorPos = 0;
            printf("Memory allocation failed\n");
            return;
        }

        newNode->text = malloc(1);

        if (newNode->text == NULL)
        {
            free(newNode);
            editor->head = NULL;
            editor->tail = NULL;
            editor->cursor = NULL;
            editor->cursorLine = 0;
            editor->cursorPos = 0;
            printf("Memory allocation failed\n");
            return;
        }

        newNode->text[0] = '\0';
        newNode->prev = NULL;
        newNode->next = NULL;

        editor->head = newNode;
        editor->tail = newNode;
        editor->cursor = newNode;
    }

    editor->cursorPos = 0;
    editor->cursorLine = 1;

    Node *temp = editor->head;

    while (temp != editor->cursor)
    {
        editor->cursorLine++;
        temp = temp->next;
    }

    printf("Line deleted successfully.\n");
}

void insertNewLine(TextEditor *editor)
{
    if (editor->cursor == NULL)
        return;

    Node *current = editor->cursor;

    int length = strlen(current->text);
    int position = editor->cursorPos;

    if (position < 0 || position > length)
        return;

    Node *newNode = malloc(sizeof(Node));

    if (newNode == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }

    int remainingLength = length - position;

    newNode->text = malloc(remainingLength + 1);

    if (newNode->text == NULL)
    {
        free(newNode);
        printf("Memory allocation failed\n");
        return;
    }

    strcpy(newNode->text, current->text + position);

    current->text[position] = '\0';

    newNode->prev = current;
    newNode->next = current->next;

    if (current->next != NULL)
        current->next->prev = newNode;
    else
        editor->tail = newNode;

    current->next = newNode;

    editor->cursor = newNode;
    editor->cursorLine++;
    editor->cursorPos = 0;

    printf("New line inserted successfully.\n");
}

void copyText(TextEditor *editor, int start, int length)
{
    if (editor->cursor == NULL || start < 0 || length <= 0)
    {
        printf("Invalid copy selection.\n");
        return;
    }

    int lineLength = strlen(editor->cursor->text);

    if (start + length > lineLength)
    {
        printf("Selection exceeds line length.\n");
        return;
    }

    char *newClipboard = malloc(length + 1);

    if (newClipboard == NULL)
    {
        printf("Memory allocation failed.\n");
        return;
    }

    memcpy(newClipboard, editor->cursor->text + start, length);
    newClipboard[length] = '\0';

    free(clipboard);
    clipboard = newClipboard;

    printf("Text copied successfully.\n");
}

void cutText(TextEditor *editor, int start, int length)
{
    if (editor->cursor == NULL || start < 0 || length <= 0)
    {
        printf("Invalid cut selection.\n");
        return;
    }

    int lineLength = strlen(editor->cursor->text);

    if (start + length > lineLength)
    {
        printf("Selection exceeds line length.\n");
        return;
    }

    char *newClipboard = malloc(length + 1);

    if (newClipboard == NULL)
    {
        printf("Memory allocation failed.\n");
        return;
    }

    memcpy(newClipboard, editor->cursor->text + start, length);
    newClipboard[length] = '\0';

    free(clipboard);
    clipboard = newClipboard;

    memmove(editor->cursor->text + start,
            editor->cursor->text + start + length,
            lineLength - start - length + 1);

    if (editor->cursorPos > start + length)
        editor->cursorPos -= length;
    else if (editor->cursorPos > start)
        editor->cursorPos = start;

    printf("Text cut successfully.\n");
}

void pasteText(TextEditor *editor)
{
    if (clipboard == NULL)
    {
        printf("Clipboard is empty.\n");
        return;
    }

    insertText(editor, clipboard);

    printf("Paste operation completed.\n");
}
