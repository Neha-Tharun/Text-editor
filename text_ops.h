#ifndef TEXT_OPS_H
#define TEXT_OPS_H

#include "text_editor.h"

void insertText(TextEditor *editor, const char *text);
void deleteCharacters(TextEditor *editor, int numChars);
void deleteLine(TextEditor *editor);
void insertNewLine(TextEditor *editor);

void copyText(TextEditor *editor, int start, int length);
void cutText(TextEditor *editor, int start, int length);
void pasteText(TextEditor *editor);

#endif