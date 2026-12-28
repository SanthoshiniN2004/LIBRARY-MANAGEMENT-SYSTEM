#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include "lms.h"

/* Reads a non-empty line; '|' is replaced because it separates file fields. */
void readText(const char *prompt, char *out, int size)
{
    char line[256];
    for (;;) {
        printf("%s", prompt);
        fflush(stdout);
        if (!fgets(line, sizeof line, stdin)) {     /* input closed */
            saveData();
            exit(0);
        }
        if (!strchr(line, '\n')) {                  /* discard overflow */
            int c;
            while ((c = getchar()) != '\n' && c != EOF) { }
        }
        line[strcspn(line, "\r\n")] = '\0';
        for (char *p = line; *p; p++)
            if (*p == '|') *p = '/';
        if (line[0]) break;
        puts("Input cannot be empty.");
    }
    snprintf(out, size, "%s", line);
}

int readInt(const char *prompt, int min, int max)
{
    char text[32], *end;
    for (;;) {
        readText(prompt, text, sizeof text);
        long value = strtol(text, &end, 10);
        if (*end == '\0' && value >= min && value <= max)
            return (int)value;
        printf("Enter a number from %d to %d.\n", min, max);
    }
}

char readChoice(const char *prompt)
{
    char text[8];
    readText(prompt, text, sizeof text);
    return (char)toupper((unsigned char)text[0]);
}

int containsIgnoreCase(const char *text, const char *part)
{
    size_t n = strlen(part);
    for (; *text; text++) {
        size_t i = 0;
        while (i < n && text[i] &&
               tolower((unsigned char)text[i]) == tolower((unsigned char)part[i]))
            i++;
        if (i == n) return 1;
    }
    return 0;
}

/* Dates are stored at noon so daylight-saving shifts don't change the day. */
time_t today(void)
{
    time_t now = time(NULL);
    struct tm t = *localtime(&now);
    t.tm_hour = 12;
    t.tm_min = t.tm_sec = 0;
    t.tm_isdst = -1;
    return mktime(&t);
}

time_t addDays(time_t date, int days)
{
    struct tm t = *localtime(&date);
    t.tm_mday += days;
    t.tm_isdst = -1;
    return mktime(&t);
}

void formatDate(time_t date, char *out, int size)
{
    if (date == 0) snprintf(out, size, "-");
    else strftime(out, size, "%d-%m-%Y", localtime(&date));
}

int calculateFine(time_t due, time_t returned)
{
    double diff = difftime(returned, due);
    if (diff <= 0) return 0;
    return (int)(diff / 86400.0 + 0.5) * FINE_PER_DAY;
}
