#include <stdio.h>
#include <string.h>

#include "appliance.h"
#include "config.h"
#include "file_handler.h"
#include "report.h"
#include "validation.h"

#define TRIES 3 /* how many times we ask again after a wrong answer */

/* Shows the question and reads one line typed by the user.
 * Returns 1 on success and 0 when there is no more input (Ctrl+D). */
static int readLine(const char *question, char *text, int size)
{
    int ch;

    printf("%s", question);
    if (fgets(text, size, stdin) == NULL) {
        return 0;
    }

    if (strchr(text, '\n') != NULL) {
        text[strcspn(text, "\n")] = '\0'; /* remove the newline */
    } else {
        /* The line was too long: throw the rest away and make the text empty
         * so that it is rejected as invalid. */
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
        text[0] = '\0';
    }
    return 1;
}

/* ---- The four "ask" functions return 1 when a valid value was typed ---- */

static int askName(char *name, int size)
{
    int attempt;

    for (attempt = 0; attempt < TRIES; attempt++) {
        if (!readLine("Appliance name: ", name, size)) {
            return 0;
        }
        if (isValidName(name)) {
            return 1;
        }
        printf("  Use 1 to %d characters, without commas.\n", NAME_SIZE - 1);
    }
    return 0;
}

static int askPower(double *watts)
{
    char line[LINE_SIZE];
    int attempt;

    for (attempt = 0; attempt < TRIES; attempt++) {
        if (!readLine("Power in watts: ", line, sizeof(line))) {
            return 0;
        }
        if (toDouble(line, watts) && isValidPower(*watts)) {
            return 1;
        }
        printf("  Enter a number above 0 and up to %.0f.\n", MAX_POWER);
    }
    return 0;
}

static int askHours(double *hours)
{
    char line[LINE_SIZE];
    int attempt;

    for (attempt = 0; attempt < TRIES; attempt++) {
        if (!readLine("Hours used per day: ", line, sizeof(line))) {
            return 0;
        }
        if (toDouble(line, hours) && isValidHours(*hours)) {
            return 1;
        }
        printf("  Enter a number above 0 and up to %.0f.\n", MAX_HOURS);
    }
    return 0;
}

static int askQuantity(int *quantity)
{
    char line[LINE_SIZE];
    int attempt;

    for (attempt = 0; attempt < TRIES; attempt++) {
        if (!readLine("How many pieces: ", line, sizeof(line))) {
            return 0;
        }
        if (toInt(line, quantity) && isValidQuantity(*quantity)) {
            return 1;
        }
        printf("  Enter a whole number from %d to %d.\n", MIN_QUANTITY,
               MAX_QUANTITY);
    }
    return 0;
}

/* Prints a message that explains a result code. */
static void showResult(const char *action, int result)
{
    printf("%s: ", action);
    switch (result) {
    case RESULT_OK:
        printf("done.\n");
        break;
    case RESULT_INVALID:
        printf("failed, a value is not valid.\n");
        break;
    case RESULT_DUPLICATE:
        printf("failed, this appliance is already in the list.\n");
        break;
    case RESULT_FULL:
        printf("failed, the list is full (%d appliances).\n", MAX_APPLIANCES);
        break;
    case RESULT_NOT_FOUND:
        printf("failed, no appliance with this name.\n");
        break;
    case RESULT_FILE:
        printf("failed, the file could not be opened or written.\n");
        break;
    case RESULT_EMPTY:
        printf("there are no appliances yet. Add some first.\n");
        break;
    default:
        printf("failed.\n");
        break;
    }
}

/* ---- One function for each menu option ---- */

/* Returns 1 if the list was changed. */
static int addFromUser(ApplianceList *list)
{
    char name[NAME_SIZE];
    double watts;
    double hours;
    int quantity;
    int result;

    if (!askName(name, sizeof(name)) || !askPower(&watts) ||
        !askHours(&hours) || !askQuantity(&quantity)) {
        printf("Add appliance: cancelled.\n");
        return 0;
    }

    result = addAppliance(list, name, watts, hours, quantity);
    showResult("Add appliance", result);
    return result == RESULT_OK;
}

/* Returns 1 if the list was changed. */
static int removeFromUser(ApplianceList *list)
{
    char name[LINE_SIZE];
    int result;

    if (!readLine("Name of appliance to remove: ", name, sizeof(name))) {
        return 0;
    }
    result = removeAppliance(list, name);
    showResult("Remove appliance", result);
    return result == RESULT_OK;
}

static void showAppliances(const ApplianceList *list)
{
    ApplianceList sorted = *list; /* sort a copy so the saved order is kept */
    int result;

    sortByKwh(&sorted);
    result = printTable(&sorted, stdout);
    if (result != RESULT_OK) {
        showResult("List appliances", result);
    }
}

static void showBill(const ApplianceList *list)
{
    int result = printBill(list, stdout);

    if (result != RESULT_OK) {
        showResult("Bill estimate", result);
    }
}

/* Returns 1 if the unsaved changes are now saved. */
static int saveData(const ApplianceList *list)
{
    int result = saveToFile(list, DATA_FILE);

    showResult("Save", result);
    return result == RESULT_OK;
}

/* Returns 1 if the saved data was loaded (so nothing is unsaved any more). */
static int reloadData(ApplianceList *list)
{
    int result = loadFromFile(list, DATA_FILE);

    showResult("Reload", result);
    return result == RESULT_OK;
}

/* Loads the saved file, or the sample file the first time.
 * Returns 1 if the loaded data has not been saved yet. */
static int loadStartData(ApplianceList *list)
{
    int result = loadFromFile(list, DATA_FILE);

    if (result == RESULT_OK) {
        printf("Loaded %d appliance(s) from %s\n", list->count, DATA_FILE);
        return 0;
    }
    if (result == RESULT_INVALID) {
        printf("%s has wrong data. Starting with an empty list.\n", DATA_FILE);
        return 0;
    }

    result = loadFromFile(list, SAMPLE_FILE);
    if (result == RESULT_OK) {
        printf("Loaded %d sample appliance(s) from %s\n", list->count,
               SAMPLE_FILE);
        return 1;
    }
    printf("No saved data found. Starting with an empty list.\n");
    return 0;
}

static void showMenu(void)
{
    printf("\n=== Household Energy Analyzer ===\n");
    printf("1. Add appliance\n");
    printf("2. Remove appliance\n");
    printf("3. List appliances\n");
    printf("4. Estimate monthly bill\n");
    printf("5. Save data\n");
    printf("6. Reload saved data\n");
    printf("7. Write report to %s\n", REPORT_FILE);
    printf("0. Exit\n");
}

int main(void)
{
    ApplianceList list;
    char line[LINE_SIZE];
    int choice = -1;
    int unsavedChanges;

    initList(&list);
    unsavedChanges = loadStartData(&list);

    while (choice != 0) {
        showMenu();
        if (!readLine("Choose an option: ", line, sizeof(line))) {
            printf("\nInput ended.\n");
            break;
        }
        if (!toInt(line, &choice) || choice < 0 || choice > 7) {
            printf("Please enter a number from 0 to 7.\n");
            choice = -1;
            continue;
        }

        switch (choice) {
        case 1:
            if (addFromUser(&list)) {
                unsavedChanges = 1;
            }
            break;
        case 2:
            if (removeFromUser(&list)) {
                unsavedChanges = 1;
            }
            break;
        case 3:
            showAppliances(&list);
            break;
        case 4:
            showBill(&list);
            break;
        case 5:
            if (saveData(&list)) {
                unsavedChanges = 0;
            }
            break;
        case 6:
            if (reloadData(&list)) {
                unsavedChanges = 0;
            }
            break;
        case 7:
            showResult("Write report", saveReport(&list, REPORT_FILE));
            break;
        default: /* 0 = exit, the loop ends */
            break;
        }
    }

    if (unsavedChanges) {
        if (saveToFile(&list, DATA_FILE) == RESULT_OK) {
            printf("Changes saved to %s\n", DATA_FILE);
        } else {
            printf("Could not save changes to %s\n", DATA_FILE);
            return 1;
        }
    }
    printf("Goodbye.\n");
    return 0;
}