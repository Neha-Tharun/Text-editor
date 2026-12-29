
#include "text_editor.h"
#include "text_ops.h"
#include "cursor_navigations.h"
#include "display_search.h"
#include "file_ops.h"
#include "redo_undo.h"

#include <stdlib.h>

void clearInputBuffer()
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}

int getNumber()
{
    char input[100];

    if (fgets(input, sizeof(input), stdin) == NULL)
        return 0;

    return atoi(input);
}

void getString(char *text, int size)
{
    if (fgets(text, size, stdin) != NULL)
    {
        text[strcspn(text, "\n")] = '\0';
    }
}

void displayMenu()
{
    printf("\n========== TEXT EDITOR MENU ==========\n");
    printf("1. Insert Text\n");
    printf("2. Insert New Line\n");
    printf("3. Delete Characters\n");
    printf("4. Delete Current Line\n");
    printf("5. Move Cursor Left\n");
    printf("6. Move Cursor Right\n");
    printf("7. Move Cursor Up\n");
    printf("8. Move Cursor Down\n");
    printf("9. Jump to Start of Line\n");
    printf("10. Jump to End of Line\n");
    printf("11. Undo\n");
    printf("12. Redo\n");
    printf("13. Display Text\n");
    printf("14. Show Cursor Position\n");
    printf("15. Open File\n");
    printf("16. Save File\n");
    printf("17. Close File\n");
    printf("18. Search Text\n");
    printf("19. Replace Text\n");
    printf("20. Copy Text\n");
    printf("21. Cut Text\n");
    printf("22. Paste Text\n");
    printf("0. Exit\n");
    printf("======================================\n");
    printf("Enter your choice: ");
}

int main()
{
    TextEditor editor;

    DynamicArrayStack undoStack;
    DynamicArrayStack redoStack;

    int choice;
    int number;
    int start;
    int length;

    char text[1024];
    char filename[256];
    char searchText[256];
    char replaceWith[256];

    initEditor(&editor);

    initializeStack(&undoStack);
    initializeStack(&redoStack);

    pushSnapshot(&undoStack, &editor);

    printf("\nText Editor Started Successfully!\n");

    while (1)
    {
        displayMenu();

        choice = getNumber();

        switch (choice)
        {
            case 1:
                printf("Enter text: ");
                getString(text, sizeof(text));

                recordState(&editor, &undoStack, &redoStack);
                insertText(&editor, text);
                break;

            case 2:
                recordState(&editor, &undoStack, &redoStack);
                insertNewLine(&editor);
                break;

            case 3:
                printf("Enter number of characters to delete: ");
                number = getNumber();

                if (number > 0 && number <= editor.cursorPos)
                {
                    recordState(&editor, &undoStack, &redoStack);
                    deleteCharacters(&editor, number);
                }
                else
                {
                    printf("Invalid number of characters.\n");
                }
                break;

            case 4:
                recordState(&editor, &undoStack, &redoStack);
                deleteLine(&editor);
                break;

            case 5:
                moveCursorLeft(&editor);
                break;

            case 6:
                moveCursorRight(&editor);
                break;

            case 7:
                moveCursorUp(&editor);
                break;

            case 8:
                moveCursorDown(&editor);
                break;

            case 9:
                jumpToStartOfLine(&editor);
                break;

            case 10:
                jumpToEndOfLine(&editor);
                break;

            case 11:
                performUndo(&editor, &undoStack, &redoStack);
                break;

            case 12:
                performRedo(&editor, &undoStack, &redoStack);
                break;

            case 13:
                displayText(&editor);
                break;

            case 14:
                showCursorPosition(&editor);
                break;

            case 15:
                printf("Enter filename to open: ");
                getString(filename, sizeof(filename));

                if (openFile(&editor, filename))
                {
                    clearStack(&undoStack);
                    clearStack(&redoStack);
                    pushSnapshot(&undoStack, &editor);
                }
                break;

            case 16:
                printf("Enter filename to save: ");
                getString(filename, sizeof(filename));

                saveFile(&editor, filename);
                break;

            case 17:
                closeFile(&editor);

                clearStack(&undoStack);
                clearStack(&redoStack);
                pushSnapshot(&undoStack, &editor);
                break;

            case 18:
                printf("Enter text to search: ");
                getString(searchText, sizeof(searchText));

                findText(&editor, searchText);
                break;

            case 19:
                printf("Enter text to find: ");
                getString(searchText, sizeof(searchText));

                printf("Enter replacement text: ");
                getString(replaceWith, sizeof(replaceWith));

                recordState(&editor, &undoStack, &redoStack);

                replaceText(&editor, searchText, replaceWith);
                break;

            case 20:
                printf("Enter starting position: ");
                start = getNumber();

                printf("Enter selection length: ");
                length = getNumber();

                copyText(&editor, start, length);
                break;

            case 21:
                printf("Enter starting position: ");
                start = getNumber();

                printf("Enter selection length: ");
                length = getNumber();

                recordState(&editor, &undoStack, &redoStack);
                cutText(&editor, start, length);
                break;

            case 22:
                recordState(&editor, &undoStack, &redoStack);
                pasteText(&editor);
                break;

            case 0:
                printf("\nExiting Text Editor...\n");

                freeStack(&undoStack);
                freeStack(&redoStack);

                destroyEditor(&editor);

                return 0;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}
