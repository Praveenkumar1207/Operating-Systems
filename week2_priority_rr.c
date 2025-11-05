#include <stdio.h>
#include <stdlib.h>

void priority_nonpreemptive(int n, int at[], int bt[], int pr[]){
    int done=0, time=0, wt[n], tat[n], rem[n];
    for(int i=0;i<n;i++){ rem[i]=bt[i]; wt[i]=tat[i]=0; }
    while(done<n){
        int idx=-1, minpr=1<<30;
        for(int i=0;i<n;i++){
            if(at[i] <= time && rem[i]>0 && pr[i] < minpr){ minpr = pr[i]; idx = i; }
        }
        if(idx==-1){ time++; continue; }
        time += rem[idx];
        rem[idx]=0; done++;
        tat[idx] = time - at[idx];
        wt[idx] = tat[idx] - bt[idx];
    }
    printf("Priority (non-preemptive): P\tAT\tBT\tPR\tWT\tTAT\n");
    double sw=0,st=0;
    for(int i=0;i<n;i++){ printf("P%d\t%d\t%d\t%d\t%d\t%d\n", i+1, at[i], bt[i], pr[i], wt[i], tat[i]); sw+=wt[i]; st+=tat[i]; }
    printf("Avg WT=%.2f, Avg TAT=%.2f\n\n", sw/n, st/n);
}

void round_robin(int n,int at[], int bt[], int tq){
    int time=0, rem[n], wt[n], tat[n], done=0;
    for(int i=0;i<n;i++){ rem[i]=bt[i]; wt[i]=tat[i]=0; }
    int all_done;
    while(done < n){
        all_done = 1;
        for(int i=0;i<n;i++){
            if(at[i] > time) continue;
            if(rem[i] > 0){
                all_done = 0;
                int run = rem[i] > tq ? tq : rem[i];
                rem[i] -= run; time += run;
                if(rem[i]==0){ done++; tat[i] = time - at[i]; wt[i] = tat[i] - bt[i]; }
            }
        }
        if(all_done){
            // find next arrival
            int next = 1<<30;
            for(int i=0;i<n;i++) if(rem[i]>0 && at[i] < next) next = at[i];
            if(next != (1<<30)) time = next;
            else break;
        }
    }
    printf("Round Robin (TQ=%d): P\tAT\tBT\tWT\tTAT\n", tq);
    double sw=0,st=0;
    for(int i=0;i<n;i++){ printf("P%d\t%d\t%d\t%d\t%d\n", i+1, at[i], bt[i], wt[i], tat[i]); sw+=wt[i]; st+=tat[i]; }
    printf("Avg WT=%.2f, Avg TAT=%.2f\n\n", sw/n, st/n);
}

int main(void){
    int n;
    printf("Enter number of processes: "); if(scanf("%d",&n)!=1) return 0;
    int at[n], bt[n], pr[n];
    printf("Enter AT BT PR for each process:\n");
    for(int i=0;i<n;i++) scanf("%d %d %d", &at[i], &bt[i], &pr[i]);
    priority_nonpreemptive(n, at, bt, pr);
    int tq; printf("Enter time quantum for RR: "); scanf("%d",&tq);
    round_robin(n, at, bt, tq);
    return 0;
}
