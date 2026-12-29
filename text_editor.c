
#include "text_editor.h"

void initEditor(TextEditor *editor)
{
    Node *newNode = malloc(sizeof(Node));

    if (newNode == NULL)
    {
        printf("Memory allocation failed\n");
        exit(1);
    }

    newNode->text = malloc(1);

    if (newNode->text == NULL)
    {
        free(newNode);
        printf("Memory allocation failed\n");
        exit(1);
    }

    newNode->text[0] = '\0';

    newNode->prev = NULL;
    newNode->next = NULL;

    editor->head = newNode;
    editor->tail = newNode;
    editor->cursor = newNode;

    editor->cursorLine = 1;
    editor->cursorPos = 0;
}

void destroyEditor(TextEditor *editor)
{
    Node *temp = editor->head;

    while (temp != NULL)
    {
        Node *nextNode = temp->next;

        free(temp->text);
        free(temp);

        temp = nextNode;
    }

    editor->head = NULL;
    editor->tail = NULL;
    editor->cursor = NULL;

    editor->cursorLine = 0;
    editor->cursorPos = 0;
}
