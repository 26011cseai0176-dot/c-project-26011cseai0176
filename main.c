
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <float.h>

struct SavingsGoal
{
    char goalName[35];
    float targetAmount;
    float savedAmount;
    float monthlyDeposit;
};

struct SavingsGoal *goals = NULL;
int count = 0;
int capacity = 0;

int readLine(const char *message, char *text, int size)
{
    int c;

    printf("%s", message);

    if (fgets(text, size, stdin) == NULL)
        return 0;

    if (strchr(text, '\n') == NULL)
        while ((c = getchar()) != '\n' && c != EOF);

    text[strcspn(text, "\n")] = '\0';
    return 1;
}

int readInt(const char *message)
{
    char line[50], extra;
    int value;

    while (readLine(message, line, sizeof line))
    {
        if (sscanf(line, "%d %c", &value, &extra) == 1)
            return value;

        printf("Invalid input!\n");
    }

    return 0;
}

float readAmount(const char *message)
{
    char line[50], extra;
    float value;

    while (readLine(message, line, sizeof line))
    {
        if (sscanf(line, "%f %c", &value, &extra) == 1 &&
            value >= 0 && value <= FLT_MAX)
            return value;

        printf("Enter a number that is 0 or more.\n");
    }

    return -1;
}

void createGoal()
{
    struct SavingsGoal g;

    if (!readLine("Enter Goal Name: ", g.goalName, sizeof g.goalName))
        return;

    if (g.goalName[0] == '\0')
    {
        printf("Goal name cannot be empty!\n");
        return;
    }

    g.targetAmount = readAmount("Enter Target Amount: ");
    g.savedAmount = readAmount("Enter Amount Already Saved: ");
    g.monthlyDeposit = readAmount("Enter Monthly Deposit: ");

    if (g.targetAmount <= 0 || g.savedAmount < 0 || g.monthlyDeposit < 0)
    {
        printf("Target must be greater than 0. Goal not created.\n");
        return;
    }

    if (count == capacity)
    {
        int newCapacity = (capacity == 0) ? 5 : capacity * 2;
        struct SavingsGoal *temp = realloc(goals, newCapacity * sizeof *goals);

        if (temp == NULL)
        {
            printf("Memory allocation failed!\n");
            return;
        }

        goals = temp;
        capacity = newCapacity;
    }

    goals[count++] = g;
    printf("Savings goal created successfully!\n");
}

void showGoal(int i)
{
    struct SavingsGoal g = goals[i];
    float percent = (g.savedAmount / g.targetAmount) * 100;
    float remaining = g.targetAmount - g.savedAmount;

    long long left = (long long)(remaining * 100.0 + 0.5);
    long long monthly = (long long)(g.monthlyDeposit * 100.0 + 0.5);

    if (percent >= 100 || left <= 0)
    {
        percent = 100;
        remaining = 0;
        left = 0;
    }

    printf("\n%d. %s\n", i + 1, g.goalName);
    printf("Target: %.2f   Saved: %.2f\n", g.targetAmount, g.savedAmount);
    printf("Completion: %.2f%%   Remaining: %.2f\n", percent, remaining);

    if (left == 0)
        printf("Goal reached!\n");
    else if (monthly <= 0)
        printf("Warning: monthly deposit is 0, cannot estimate months.\n");
    else
        printf("Months remaining: %lld\n", (left + monthly - 1) / monthly);
}

void showAll()
{
    int i;

    if (count == 0)
        printf("No goals yet.\n");

    for (i = 0; i < count; i++)
        showGoal(i);
}

void logDeposit()
{
    int i, choice;
    float deposit;

    if (count == 0)
    {
        printf("No goals yet.\n");
        return;
    }

    for (i = 0; i < count; i++)
        printf("%d. %s\n", i + 1, goals[i].goalName);

    choice = readInt("Choose goal number: ");

    if (choice < 1 || choice > count)
    {
        printf("Invalid goal number!\n");
        return;
    }

    deposit = readAmount("Enter Deposit Amount: ");

    if (deposit <= 0)
    {
        printf("Deposit must be greater than 0!\n");
        return;
    }

    goals[choice - 1].savedAmount += deposit;

    printf("Deposit recorded!\n");
    showGoal(choice - 1);
}

int main()
{
    int choice;

    do
    {
        printf("\n===== SAVINGS GOAL SIMULATOR =====\n");
        printf("1. Create Savings Goal\n");
        printf("2. Log a Deposit\n");
        printf("3. View Progress\n");
        printf("4. Exit\n");

        choice = readInt("Enter your choice: ");

        if (feof(stdin))
            break;

        switch (choice)
        {
            case 1:
                createGoal();
                break;

            case 2:
                logDeposit();
                break;

            case 3:
                showAll();
                break;

            case 4:
                printf("Thank you!\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 4);

    free(goals);

    return 0;
}
