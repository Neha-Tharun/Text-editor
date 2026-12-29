
#include "display_search.h"

void displayText(TextEditor *editor)
{
    Node *temp = editor->head;
    int lineNumber = 1;

    printf("\n========== TEXT EDITOR ==========\n");

    while (temp != NULL)
    {
        printf("Line %d: %s\n", lineNumber, temp->text);

        temp = temp->next;
        lineNumber++;
    }

    printf("=================================\n");
}

void showCursorPosition(TextEditor *editor)
{
    if (editor->cursor == NULL)
    {
        printf("Cursor: No active line\n");
        return;
    }

    printf("Cursor Position: Line %d, Column %d\n",
           editor->cursorLine, editor->cursorPos);
}

int findText(TextEditor *editor, const char *searchText)
{
    if (searchText == NULL || searchText[0] == '\0')
    {
        printf("Search text cannot be empty.\n");
        return 0;
    }

    Node *temp = editor->head;
    int lineNumber = 1;
    int found = 0;

    while (temp != NULL)
    {
        char *position = temp->text;

        while ((position = strstr(position, searchText)) != NULL)
        {
            printf("Found '%s' at Line %d, Column %ld\n",
                   searchText,
                   lineNumber,
                   (long)(position - temp->text));

            found++;
            position++;
        }

        temp = temp->next;
        lineNumber++;
    }

    if (found == 0)
        printf("Text not found.\n");

    return found;
}

int replaceText(TextEditor *editor, const char *oldText,
                const char *newText)
{
    if (oldText == NULL || oldText[0] == '\0' || newText == NULL)
    {
        printf("Invalid replacement request.\n");
        return 0;
    }

    int oldLength = strlen(oldText);
    int newLength = strlen(newText);
    int replaced = 0;

    Node *temp = editor->head;

    while (temp != NULL)
    {
        char *position = temp->text;

        while ((position = strstr(position, oldText)) != NULL)
        {
            int prefixLength = position - temp->text;
            int suffixLength = strlen(position + oldLength);

            int newTotalLength = prefixLength + newLength + suffixLength;

            char *updatedText = malloc(newTotalLength + 1);

            if (updatedText == NULL)
            {
                printf("Memory allocation failed.\n");
                return replaced;
            }

            memcpy(updatedText, temp->text, prefixLength);
            memcpy(updatedText + prefixLength, newText, newLength);

            strcpy(updatedText + prefixLength + newLength,
                   position + oldLength);

            free(temp->text);
            temp->text = updatedText;

            position = temp->text + prefixLength + newLength;
            replaced++;
        }

        temp = temp->next;
    }

    if (replaced > 0)
        printf("Replaced %d occurrence(s).\n", replaced);
    else
        printf("Text to replace was not found.\n");

    return replaced;
}
