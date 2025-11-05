#include <stdio.h>
#include <stdlib.h>

void fcfs(int n, int at[], int bt[]) {
    int ct=0, wt[n], tat[n];
    for(int i=0;i<n;i++){
        if(ct < at[i]) ct = at[i];
        ct += bt[i];
        tat[i] = ct - at[i];
        wt[i] = tat[i] - bt[i];
    }
    printf("FCFS: P\tAT\tBT\tWT\tTAT\n");
    double sumwt=0,sumtat=0;
    for(int i=0;i<n;i++){ printf("P%d\t%d\t%d\t%d\t%d\n", i+1, at[i], bt[i], wt[i], tat[i]); sumwt+=wt[i]; sumtat+=tat[i]; }
    printf("Avg WT=%.2f, Avg TAT=%.2f\n\n", sumwt/n, sumtat/n);
}

void sjf(int n, int at[], int bt[]) {
    int done=0, time=0;
    int wt[n], tat[n], rem[n], started[n];
    for(int i=0;i<n;i++){ rem[i]=bt[i]; started[i]=0; wt[i]=tat[i]=0;}
    while(done < n){
        int idx=-1, min=1<<30;
        for(int i=0;i<n;i++){
            if(at[i] <= time && rem[i]>0 && rem[i] < min){ min=rem[i]; idx=i; }
        }
        if(idx==-1){ time++; continue; }
        // non-preemptive: run to completion
        time += rem[idx];
        rem[idx]=0; done++;
        tat[idx] = time - at[idx];
        wt[idx] = tat[idx] - bt[idx];
    }
    printf("SJF (non-preemptive): P\tAT\tBT\tWT\tTAT\n");
    double sumwt=0,sumtat=0;
    for(int i=0;i<n;i++){ printf("P%d\t%d\t%d\t%d\t%d\n", i+1, at[i], bt[i], wt[i], tat[i]); sumwt+=wt[i]; sumtat+=tat[i]; }
    printf("Avg WT=%.2f, Avg TAT=%.2f\n\n", sumwt/n, sumtat/n);
}

int main(void){
    int n;
    printf("Enter number of processes: "); if(scanf("%d",&n)!=1) return 0;
    int at[n], bt[n];
    printf("Enter arrival time and burst time for each process:\n");
    for(int i=0;i<n;i++){ printf("P%d: ", i+1); scanf("%d %d", &at[i], &bt[i]); }
    // FCFS: sort by arrival time (stable)
    int idx[n]; for(int i=0;i<n;i++) idx[i]=i;
    for(int i=0;i<n-1;i++) for(int j=i+1;j<n;j++) if(at[idx[i]] > at[idx[j]]){ int t=idx[i]; idx[i]=idx[j]; idx[j]=t; }
    int at2[n], bt2[n];
    for(int i=0;i<n;i++){ at2[i]=at[idx[i]]; bt2[i]=bt[idx[i]]; }
    fcfs(n, at2, bt2);
    // For SJF, use same unsorted lists (simulator handles arrival)
    sjf(n, at, bt);
    return 0;
}
