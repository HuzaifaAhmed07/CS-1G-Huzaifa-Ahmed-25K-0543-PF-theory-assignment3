#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_CAPACITY 2
#define MAX_LINE_LENGTH 1024

typedef struct {
    char **lines;
    int size;
    int capacity;
} TextEditor;

TextEditor createEditor() {
    TextEditor editor;
    editor.lines = (char**)malloc(INITIAL_CAPACITY * sizeof(char*));
    if (!editor.lines) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(1);
    }
    editor.size = 0;
    editor.capacity = INITIAL_CAPACITY;
    return editor;
}

void insertLine(TextEditor *editor, int index, const char *text) {
    if (index < 0 || index > editor->size) return;

    if (editor->size == editor->capacity) {
        int newCapacity = editor->capacity * 2;
        char **temp = (char**)realloc(editor->lines, newCapacity * sizeof(char*));
        if (!temp) {
            fprintf(stderr, "Reallocation failed.\n");
            return;
        }
        editor->lines = temp;
        editor->capacity = newCapacity;
    }

    for (int i = editor->size; i > index; i--) {
        editor->lines[i] = editor->lines[i-1];
    }

    editor->lines[index] = (char*)malloc(strlen(text) + 1);
    if (!editor->lines[index]) {
        fprintf(stderr, "Memory allocation failed for line.\n");
        return;
    }
    strcpy(editor->lines[index], text);
    editor->size++;
}

void deleteLine(TextEditor *editor, int index) {
    if (index < 0 || index >= editor->size) return;

    free(editor->lines[index]);

    for (int i = index; i < editor->size - 1; i++) {
        editor->lines[i] = editor->lines[i+1];
    }
    editor->size--;
}

void printAllLines(TextEditor editor) {
    for (int i = 0; i < editor.size; i++) {
        printf("%d: %s\n", i, editor.lines[i]);
    }
}

void freeAll(TextEditor editor) {
    for (int i = 0; i < editor.size; i++) {
        free(editor.lines[i]);
    }
    free(editor.lines);
}

void shrinkToFit(TextEditor *editor) {
    if (editor->size == 0) return;
    char **temp = (char**)realloc(editor->lines, editor->size * sizeof(char*));
    if (temp) {
        editor->lines = temp;
        editor->capacity = editor->size;
    }
}

void saveToFile(TextEditor editor, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) return;
    for (int i = 0; i < editor.size; i++) {
        fprintf(fp, "%s\n", editor.lines[i]);
    }
    fclose(fp);
}

void loadFromFile(TextEditor *editor, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) return;

    for (int i = 0; i < editor->size; i++) free(editor->lines[i]);
    editor->size = 0;

    char buffer[MAX_LINE_LENGTH];
    while (fgets(buffer, MAX_LINE_LENGTH, fp)) {
        buffer[strcspn(buffer, "\n")] = '\0';
        insertLine(editor, editor->size, buffer);
    }
    fclose(fp);
}

int main() {
    TextEditor editor = createEditor();

    insertLine(&editor, 0, "Hello World");
    insertLine(&editor, 1, "Second line");
    insertLine(&editor, 1, "Inserted line");

    printf("All lines:\n");
    printAllLines(editor);

    printf("\nAfter deleting line 1:\n");
    deleteLine(&editor, 1);
    printAllLines(editor);

    printf("\nShrinking to fit...\n");
    shrinkToFit(&editor);

    printf("\nSaving to file 'output.txt'\n");
    saveToFile(editor, "output.txt");

    freeAll(editor);
    return 0;
}