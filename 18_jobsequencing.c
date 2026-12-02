#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Job
{
    char id[10];
    int deadline;
    int profit;
};

int compareJobs(const void *a, const void *b)
{
    struct Job *jobA = (struct Job *)a;
    struct Job *jobB = (struct Job *)b;
    return (jobB->profit - jobA->profit);
}

int min(int a, int b)
{
    return (a < b) ? a : b;
}

int main()
{
    int n;

    printf("Enter number of jobs: ");
    scanf("%d", &n);

    if(n <= 0)
    {
        printf("Number of jobs must be positive.\n");
        return 1;
    }

    struct Job *jobs = malloc(n * sizeof(struct Job));

    printf("Enter Job details (ID, Deadline, Profit):\n");
    for(int i = 0; i < n; i++)
    {
        printf("Job %d: ", i + 1);
        scanf("%s %d %d", jobs[i].id, &jobs[i].deadline, &jobs[i].profit);
    }

    qsort(jobs, n, sizeof(struct Job), compareJobs);

    int maxDeadline = 0;
    for(int i = 0; i < n; i++)
    {
        if(jobs[i].deadline > maxDeadline)
            maxDeadline = jobs[i].deadline;
    }

    int *slot = malloc((maxDeadline + 1) * sizeof(int));
    int *jobInSlot = malloc((maxDeadline + 1) * sizeof(int));

    for(int i = 0; i <= maxDeadline; i++)
    {
        slot[i] = 0;
        jobInSlot[i] = -1;
    }

    int totalProfit = 0;
    int scheduledCount = 0;

    for(int i = 0; i < n; i++)
    {
        for(int j = min(maxDeadline, jobs[i].deadline); j >= 1; j--)
        {
            if(slot[j] == 0)
            {
                slot[j] = 1;
                jobInSlot[j] = i;
                totalProfit += jobs[i].profit;
                scheduledCount++;
                break;
            }
        }
    }

    printf("\nJobs sorted by Profit:\n");
    printf("%-10s %-12s %-10s\n", "Job ID", "Deadline", "Profit");
    printf("------------------------------------\n");
    for(int i = 0; i < n; i++)
        printf("%-10s %-12d %-10d\n", jobs[i].id, jobs[i].deadline, jobs[i].profit);

    printf("\n--- Optimal Job Schedule ---\n");
    printf("%-15s %-10s %-10s\n", "Time Slot", "Job ID", "Profit");
    printf("------------------------------------\n");

    for(int i = 1; i <= maxDeadline; i++)
    {
        if(slot[i])
        {
            int jIdx = jobInSlot[i];
            printf("Slot %d-%d       %-10s %-10d\n", i - 1, i, jobs[jIdx].id, jobs[jIdx].profit);
        }
    }

    printf("------------------------------------\n");
    printf("Total Jobs Scheduled = %d / %d\n", scheduledCount, n);
    printf("Maximum Total Profit = %d\n", totalProfit);
    printf("Time Complexity      = O(n^2)\n");
    printf("Space Complexity     = O(maxDeadline)\n");

    free(slot);
    free(jobInSlot);
    free(jobs);

    return 0;
}
