#include "file_handler.h"

#include <stdio.h>

/* Returns 1 for an empty line or a comment line (starting with #). */
static int shouldSkip(const char *line)
{
    while (*line == ' ' || *line == '\t') {
        line++;
    }
    return *line == '\0' || *line == '\n' || *line == '\r' || *line == '#';
}

/* Returns 1 if only spaces or a newline are left in the text. */
static int onlySpaceLeft(const char *text)
{
    while (*text == ' ' || *text == '\t' || *text == '\n' || *text == '\r') {
        text++;
    }
    return *text == '\0';
}

int saveToFile(const ApplianceList *list, const char *path)
{
    FILE *file;
    int i;
    int writeFailed;

    if (list == NULL || path == NULL) {
        return RESULT_INVALID;
    }

    file = fopen(path, "w");
    if (file == NULL) {
        return RESULT_FILE;
    }

    fprintf(file, "# name,watts,hoursPerDay,quantity\n");
    for (i = 0; i < list->count; i++) {
        fprintf(file, "%s,%.2f,%.2f,%d\n", list->items[i].name,
                list->items[i].watts, list->items[i].hoursPerDay,
                list->items[i].quantity);
    }

    writeFailed = ferror(file);
    if (fclose(file) != 0 || writeFailed) {
        return RESULT_FILE;
    }
    return RESULT_OK;
}

int loadFromFile(ApplianceList *list, const char *path)
{
    FILE *file;
    ApplianceList loaded; /* filled first, copied to *list only if all is well */
    char line[LINE_SIZE];
    char name[NAME_SIZE];
    double watts;
    double hours;
    int quantity;
    int fieldsRead;
    int charactersUsed;

    if (list == NULL || path == NULL) {
        return RESULT_INVALID;
    }

    file = fopen(path, "r");
    if (file == NULL) {
        return RESULT_FILE;
    }

    initList(&loaded);
    while (fgets(line, sizeof(line), file) != NULL) {
        if (shouldSkip(line)) {
            continue;
        }

        /* %31[^,] reads up to 31 characters that are not commas (the name).
         * %n stores how many characters were used, so we can check that
         * nothing extra is written after the quantity. */
        charactersUsed = 0;
        fieldsRead = sscanf(line, "%31[^,],%lf,%lf,%d%n", name, &watts, &hours,
                            &quantity, &charactersUsed);

        if (fieldsRead != 4 || !onlySpaceLeft(line + charactersUsed) ||
            addAppliance(&loaded, name, watts, hours, quantity) != RESULT_OK) {
            fclose(file);
            return RESULT_INVALID;
        }
    }
    fclose(file);

    *list = loaded;
    return RESULT_OK;
}