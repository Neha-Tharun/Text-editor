
#define _POSIX_C_SOURCE 200809L

#include "file_ops.h"
#include "text_ops.h"

int openFile(TextEditor *editor, const char *filename)
{
    FILE *file = fopen(filename, "r");

    if (file == NULL)
    {
        printf("Unable to open file.\n");
        return 0;
    }

    TextEditor newEditor;
    initEditor(&newEditor);

    char *buffer = NULL;
    size_t bufferSize = 0;
    ssize_t length;
    int lastLineEndedWithNewline = 0;
    int lineCount = 0;

    while ((length = getline(&buffer, &bufferSize, file)) != -1)
    {
        lastLineEndedWithNewline =
            (length > 0 && buffer[length - 1] == '\n');

        if (lastLineEndedWithNewline)
            buffer[--length] = '\0';

        if (length > 0 && buffer[length - 1] == '\r')
            buffer[--length] = '\0';

        insertText(&newEditor, buffer);
        lineCount++;

        if (lastLineEndedWithNewline)
            insertNewLine(&newEditor);
    }

    free(buffer);

    if (ferror(file))
    {
        printf("Error reading file.\n");
        fclose(file);
        destroyEditor(&newEditor);
        return 0;
    }

    fclose(file);

    if (lineCount > 1 && lastLineEndedWithNewline)
    {
        Node *last = newEditor.tail;

        newEditor.tail = last->prev;
        newEditor.tail->next = NULL;

        free(last->text);
        free(last);
    }

    destroyEditor(editor);
    *editor = newEditor;

    editor->cursor = editor->head;
    editor->cursorLine = 1;
    editor->cursorPos = 0;

    printf("File opened successfully.\n");

    return 1;
}

int saveFile(TextEditor *editor, const char *filename)
{
    FILE *file = fopen(filename, "w");

    if (file == NULL)
    {
        printf("Unable to save file.\n");
        return 0;
    }

    Node *temp = editor->head;

    while (temp != NULL)
    {
        fprintf(file, "%s", temp->text);

        if (temp->next != NULL)
            fprintf(file, "\n");

        temp = temp->next;
    }

    if (fclose(file) != 0)
    {
        printf("Error saving file.\n");
        return 0;
    }

    printf("File saved successfully.\n");

    return 1;
}

void closeFile(TextEditor *editor)
{
    destroyEditor(editor);
    initEditor(editor);

    printf("File closed successfully.\n");
}
