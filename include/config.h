#ifndef CONFIG_H
#define CONFIG_H

/* ---------- Result codes returned by functions ---------- */
#define RESULT_OK 0
#define RESULT_INVALID -1   /* wrong value or NULL pointer       */
#define RESULT_DUPLICATE -2 /* appliance name already exists     */
#define RESULT_FULL -3      /* appliance list is full            */
#define RESULT_NOT_FOUND -4 /* appliance name not in the list    */
#define RESULT_FILE -5      /* file could not be opened / written */
#define RESULT_EMPTY -6     /* there are no appliances yet       */

/* ---------- Sizes ---------- */
#define MAX_APPLIANCES 50
#define NAME_SIZE 32 /* 31 characters + the end-of-string character */
#define LINE_SIZE 100

/* ---------- Valid ranges for appliance data ---------- */
#define MAX_POWER 10000.0 /* watts */
#define MAX_HOURS 24.0    /* hours per day */
#define MIN_QUANTITY 1
#define MAX_QUANTITY 20

/* ---------- Bill calculation ---------- */
#define DAYS_PER_MONTH 30

/* Slab tariff (example rates, Rs per unit). Change them to match your
 * electricity board. Slab 1 is 0-100 units, slab 2 is 100-200 and so on. */
#define SLAB_COUNT 4
#define SLAB1_LIMIT 100.0
#define SLAB2_LIMIT 200.0
#define SLAB3_LIMIT 400.0
#define SLAB4_LIMIT 1.0e12 /* "no limit" */
#define RATE1 3.50
#define RATE2 5.00
#define RATE3 7.00
#define RATE4 8.50
#define FIXED_CHARGE 50.0 /* Rs per month */
#define DUTY_PERCENT 5.0  /* % of the energy charge */

/* ---------- Usage level limits (units per month) ---------- */
#define LOW_LIMIT 100.0
#define MODERATE_LIMIT 200.0
#define HIGH_LIMIT 400.0

/* ---------- Saving tip: reduce the biggest user by this much ---------- */
#define SAVING_PERCENT 10.0

/* ---------- File names ---------- */
#define DATA_FILE "data/appliances.txt"
#define SAMPLE_FILE "data/sample_data.txt"
#define REPORT_FILE "data/report.txt"

#endif /* CONFIG_H */