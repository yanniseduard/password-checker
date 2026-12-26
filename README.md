# Password strength checker

A small C program that scores a password from 0 to 8 and explains how to make it stronger. It is a beginner cybersecurity project.

The password is never saved or sent anywhere. It is visible on the screen while you type, so test with made-up passwords, not your real ones.

## Build and run

You need a C compiler. These commands use GCC. Open a terminal in this folder.

On Windows:

```
gcc -Wall -Wextra password_checker.c -o password_checker.exe
.\password_checker.exe
```

On Linux or macOS:

```
gcc -Wall -Wextra password_checker.c -o password_checker
./password_checker
```

`-Wall -Wextra` asks the compiler to warn you about likely mistakes.

## Example

```
Enter a password to test (it will be visible): Sunny7Day

Length: 9
Score:  4 out of 8
Result: MEDIUM

How to improve it:
- Make it longer. 16 or more characters is best.
- Add a symbol, such as ! or ?, or a space.
```

## How the score works

| Check | Points |
| --- | --- |
| 8 or more characters | +1 |
| 12 or more characters | +1 more |
| 16 or more characters | +2 more |
| Has an uppercase letter | +1 |
| Has a lowercase letter | +1 |
| Has a number | +1 |
| Has a symbol or space | +1 |
| Has a pattern such as `aaa`, `abc` or `123` | -2 |
| Shorter than 8 characters | score is at most 2 |
| On the list of common passwords | score is 0 |

A score of 0 to 3 is weak, 4 to 5 is medium, and 6 to 8 is strong.

## The security ideas behind it

- **Length matters most.** Every extra character multiplies the number of passwords an attacker has to try.
- **Common passwords fail first.** Attackers start with lists of leaked passwords, so `Password123` is weak even though it mixes letters and numbers.
- **Patterns are easy to guess.** Cracking tools try sequences and repeated characters early.
- **Input can be dangerous.** The program reads with `fgets`, which has a size limit. `scanf("%s", ...)` has none, so a long input could write past the end of the array. That bug is called a buffer overflow.

## Limits

- The points are simple rules chosen for learning. A "strong" result is not a guarantee.
- The common password list has only 20 entries. Real lists have millions.
- It does not recognise famous phrases or personal details such as birthdays.
- Letters with accents, such as `ș` or `ă`, count as symbols, and one letter may count as two characters.

## Ideas for next steps

1. Add more entries to `common_passwords`.
2. Detect patterns that go down, such as `321` or `cba`.
3. Load the common passwords from a text file.
4. Hide the password while it is typed.
