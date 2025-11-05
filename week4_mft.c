#include <stdio.h>
#include <stdlib.h>

int main(void){
    int p;
    printf("Enter number of fixed partitions: "); if(scanf("%d",&p)!=1) return 0;
    int part[p];
    printf("Enter partition sizes:\n"); for(int i=0;i<p;i++) scanf("%d",&part[i]);
    int n;
    printf("Enter number of processes: "); scanf("%d",&n);
    int pid[n], ps[n];
    printf("Enter process id and size:\n");
    for(int i=0;i<n;i++) scanf("%d %d", &pid[i], &ps[i]);
    int alloc[p]; for(int i=0;i<p;i++) alloc[i]=-1;
    for(int i=0;i<n;i++){
        int chosen=-1;
        for(int j=0;j<p;j++){
            if(alloc[j]==-1 && part[j] >= ps[i]) { chosen=j; break; }
        }
        if(chosen!=-1){ alloc[chosen]=i; printf("Process %d allocated to partition %d\n", pid[i], chosen); }
        else printf("Process %d cannot be allocated\n", pid[i]);
    }
    return 0;
}
