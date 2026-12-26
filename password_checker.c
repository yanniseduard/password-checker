/*
 * Password strength checker
 *
 * Asks for a password, gives it a score from 0 to 8,
 * and explains how to make it stronger.
 *
 * The password stays in this program's memory while it runs.
 * It is never saved to a file or sent anywhere.
 */

#include <ctype.h>   /* isupper, islower, isdigit, tolower */
#include <stdio.h>   /* printf, fgets */
#include <string.h>  /* strlen, strcmp, strcspn, strchr */

#define MAX_INPUT 130   /* room for 128 characters, the newline and '\0' */
#define MAX_SCORE 8

/* Attackers try passwords like these first. All must be lowercase here. */
const char *common_passwords[] = {
    "password", "password1", "password123", "passw0rd", "passw0rd!",
    "123456", "12345678", "123456789", "1234567890", "qwerty",
    "qwerty123", "qwertyuiop", "letmein", "welcome", "welcome1",
    "admin", "admin123", "iloveyou", "football", "dragon"
};

/* Returns 1 if the password is on the list above, ignoring upper/lower case. */
int is_common(const char *password)
{
    char lower[MAX_INPUT];
    int count = sizeof(common_passwords) / sizeof(common_passwords[0]);
    int i;

    /* Make a lowercase copy, so "PassWord" also matches "password". */
    for (i = 0; password[i] != '\0'; i++) {
        lower[i] = (char)tolower((unsigned char)password[i]);
    }
    lower[i] = '\0';

    for (i = 0; i < count; i++) {
        if (strcmp(lower, common_passwords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

/*
 * Returns 1 if three characters in a row are the same ("aaa")
 * or go up by one ("abc", "123").
 */
int has_easy_pattern(const char *password)
{
    int length = (int)strlen(password);
    int i;

    for (i = 0; i + 2 < length; i++) {
        int step1 = password[i + 1] - password[i];
        int step2 = password[i + 2] - password[i + 1];

        if (step1 == step2 && (step1 == 0 || step1 == 1)) {
            return 1;
        }
    }
    return 0;
}

int main(void)
{
    char password[MAX_INPUT];
    int has_upper = 0, has_lower = 0, has_digit = 0, has_symbol = 0;
    int length, common, pattern;
    int score = 0;
    int i;

    /* Step 1: read the password. */
    printf("Enter a password to test (it will be visible): ");
    fflush(stdout);

    /* fgets never writes past the end of the array. scanf("%s") could. */
    if (fgets(password, sizeof(password), stdin) == NULL) {
        printf("\nNo password was entered.\n");
        return 1;
    }

    /* If the array is full and has no newline, the input was too long. */
    if (strchr(password, '\n') == NULL && strlen(password) == MAX_INPUT - 1) {
        printf("That is too long. Please use at most %d characters.\n",
               MAX_INPUT - 2);
        return 1;
    }

    /* fgets keeps the Enter key as '\n', so cut it off. */
    password[strcspn(password, "\r\n")] = '\0';
    length = (int)strlen(password);

    if (length == 0) {
        printf("No password was entered.\n");
        return 1;
    }

    /* Step 2: find out which kinds of characters it contains. */
    for (i = 0; i < length; i++) {
        unsigned char c = (unsigned char)password[i];

        if (isupper(c)) {
            has_upper = 1;
        } else if (islower(c)) {
            has_lower = 1;
        } else if (isdigit(c)) {
            has_digit = 1;
        } else {
            has_symbol = 1;   /* everything else, including spaces */
        }
    }

    common = is_common(password);
    pattern = has_easy_pattern(password);

    /* Step 3: work out the score. Length can earn up to 4 points. */
    if (length >= 8)  score += 1;
    if (length >= 12) score += 1;
    if (length >= 16) score += 2;

    /* Each kind of character is worth 1 point, because each one is 0 or 1. */
    score += has_upper + has_lower + has_digit + has_symbol;

    if (pattern) score -= 2;
    if (score < 0) score = 0;

    /* These are easy to crack whatever else they contain. */
    if (common) {
        score = 0;
    } else if (length < 8 && score > 2) {
        score = 2;
    }

    /* Step 4: show the result. */
    printf("\nLength: %d\n", length);
    printf("Score:  %d out of %d\n", score, MAX_SCORE);

    if (score <= 3) {
        printf("Result: WEAK\n");
    } else if (score <= 5) {
        printf("Result: MEDIUM\n");
    } else {
        printf("Result: STRONG\n");
    }

    /* Step 5: explain how to improve it. */
    if (score < MAX_SCORE) {
        printf("\nHow to improve it:\n");
        if (common)      printf("- Choose something else. Attackers try this one first.\n");
        if (length < 16) printf("- Make it longer. 16 or more characters is best.\n");
        if (pattern)     printf("- Avoid patterns such as \"aaa\", \"abc\" or \"123\".\n");
        if (!has_upper)  printf("- Add an uppercase letter.\n");
        if (!has_lower)  printf("- Add a lowercase letter.\n");
        if (!has_digit)  printf("- Add a number.\n");
        if (!has_symbol) printf("- Add a symbol, such as ! or ?, or a space.\n");
    }

    return 0;
}
