#include <stdio.h>
#define max 40

int d[max], id[max], p[max], n, times[max];

/*
================================================================================
                                ALGORITHM
================================================================================
Algorithm JobSequencing()
// Given global arrays: id[] (Job IDs), d[] (Deadlines), and p[] (Profits) 
// pre-sorted in descending order of their profits. 'n' is the total number of jobs.
// This algorithm schedules jobs in available timeslots to maximize total profit.
{
    // Find maximum deadline value to determine the size of the schedule
    dmax = d[0];
    for i = 1 to n-1 do {
        if (d[i] > dmax) then {
            dmax = d[i];
        }
    }
    
    // Initialize all timeslots as empty (-1)
    for i = 1 to dmax do {
        times[i] = -1;
    }
    
    sump = 0; // Stores maximum accumulated profit
    c = 0;    // Count of scheduled jobs
    
    // Iterate through all sorted jobs to find optimal slots
    for i = 0 to n-1 do {
        // Set the latest possible slot for the current job
        if (d[i] < dmax) then k = d[i];
        else k = dmax;
        
        // Search backwards for the first empty slot
        while (k > 0) do {
            if (times[k] == -1) then {
                times[k] = i; // Assign job index i to slot k
                c = c + 1;
                sump = sump + p[i];
                break; // Job is scheduled, break inner loop
            }
            k = k - 1;
        }
        
        // If all slots are filled up completely, terminate early
        if (c == dmax) then break;
    }
    
    return sump;
}

Algorithm bubble()
// Sorts the global arrays p[], d[], and id[] simultaneously in descending order 
// based on the individual profit parameters stored in p[].
{
    for i = 0 to n-2 do {
        for j = 0 to n-i-2 do {
            if (p[j] < p[j+1]) then {
                // Swap profits
                temp = p[j]; p[j] = p[j+1]; p[j+1] = temp;
                // Swap corresponding deadlines
                temp = d[j]; d[j] = d[j+1]; d[j+1] = temp;
                // Swap corresponding Job IDs
                temp = id[j]; id[j] = id[j+1]; id[j+1] = temp;
            }
        }
    }
}
*/

void bubble() {
    int i, j, temp;
    for(i=0; i<n-1; i++) {
        for(j=0; j<n-i-1; j++) {
            if(p[j]<p[j+1]) {

                temp=p[j];
                p[j]=p[j+1];
                p[j+1]=temp;

                temp=d[j];
                d[j]=d[j+1];
                d[j+1]=temp;

                temp=id[j];
                id[j]=id[j+1];
                id[j+1]=temp;
            }
        }
    }
}

int job() {
    int i,k,sump=0,c=0;
    int dmax=d[0];
    for(i=1;i<n;i++) {
        if(d[i]>dmax) {
            dmax=d[i];
        }
    }
    for(i=1;i<=dmax;i++) {
        times[i]=-1;
    }
    for(i=0;i<n;i++) {
        k = (d[i]<dmax) ? d[i] : dmax;
        while(k>0){
            if(times[k] == -1) {
                times[k] = i;
                c++;
                sump += p[i];
                break;
            }
            k--;
        }
        if(c==dmax) {
            break;
        }
    }
    return sump;
}

int main() {
    int i, ts, dmax = 0;

    printf("Enter the number of jobs: ");
    scanf("%d", &n);

    printf("Enter job IDs: ");
    for(i = 0; i < n; i++) {
        scanf("%d", &id[i]);
    }

    printf("Enter deadlines: ");
    for(i = 0; i < n; i++) {
        scanf("%d", &d[i]);
        if(d[i] > dmax) {
            dmax = d[i];
        }
    }
    printf("Enter profits: ");
    for(i = 0; i < n; i++) {
        scanf("%d", &p[i]);
    }
    
    bubble();
    ts = job();
    
    printf("\nMaximum Profit = %d\n", ts);
    printf("Scheduled Jobs:\n");
    for(i = 1; i <= dmax; i++) {
        if(times[i] != -1) {
            printf("Slot %d -> Job ID %d\n", i, id[times[i]]);
        }
    }

    return 0;
}

/*
================================================================================
                           TIME COMPLEXITY ANALYSIS
================================================================================
Let T(n) be the total time required to process and schedule n jobs. The runtime 
complexity of the program is evaluated phase by phase below:

1. Sorting Phase (Using Bubble Sort):
   To apply the Greedy strategy, the jobs must be arranged in descending order 
   of their profits. Bubble Sort operates via a nested loop framework:
   - Outer loop executes (n - 1) times.
   - Inner loop runs (n - i - 1) times per iteration.
   Total comparisons/swaps = (n - 1) + (n - 2) + ... + 1 = [n * (n - 1)] / 2
   Time requirement = O(n^2)

2. Initialization Phase (Inside job function):
   - Finding the maximum deadline (dmax) takes one single scan of the array: O(n)
   - Setting all slots in the timeline array to -1 takes O(dmax) time.
   Time requirement = O(n + dmax)

3. Greedy Scheduling Loop:
   The algorithm cycles through all n sorted jobs. For every single job, it 
   attempts to place it in its respective deadline slot. If that slot is occupied, 
   it scans backward through the timeline array to find the next open space.
   
   - Worst-case Scenario: Consider when all n jobs have a deadline equal to n 
     (d[i] = n), and they are processed sequentially. The first job takes 1 check, 
     the second takes 2 checks, the third takes 3 checks, and the n-th job requires 
     searching backwards across all n slots.
     Total internal iterations = 1 + 2 + 3 + ... + n = [n * (n + 1)] / 2
   Time requirement = O(n^2) in the worst case (or more precisely, O(n * dmax)).

Total Time Complexity Evaluation:
Summing up the individual runtime components of the program blocks:
T(n) = [Sorting Time] + [Initialization Time] + [Scheduling Loop Time]
T(n) = O(n^2) + O(n + dmax) + O(n * dmax)

Since dmax is constrained by the maximum deadline array bounds (where dmax <= n 
normally holds true in standard scheduling problems), the dominant factor across 
both the sorting and searching loops remains quadratic.

T(n) = O(n^2)

Conclusion:
The overall worst-case time complexity of this Job Sequencing implementation is O(n^2).
================================================================================
*/