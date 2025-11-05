#include <stdio.h>
#include <stdlib.h>

int main(void){
    int n,m;
    printf("Processes: "); if(scanf("%d",&n)!=1) return 0;
    printf("Resource types: "); scanf("%d",&m);
    int alloc[n][m], max[n][m], avail[m];
    printf("Enter Allocation matrix (%d x %d):\n", n, m);
    for(int i=0;i<n;i++) for(int j=0;j<m;j++) scanf("%d",&alloc[i][j]);
    printf("Enter Max matrix:\n");
    for(int i=0;i<n;i++) for(int j=0;j<m;j++) scanf("%d",&max[i][j]);
    printf("Enter Available vector:\n");
    for(int j=0;j<m;j++) scanf("%d",&avail[j]);
    int need[n][m];
    for(int i=0;i<n;i++) for(int j=0;j<m;j++) need[i][j] = max[i][j] - alloc[i][j];
    int finish[n]; for(int i=0;i<n;i++) finish[i]=0;
    int safeSeq[n], idx=0;
    int changed;
    do {
        changed = 0;
        for(int i=0;i<n;i++){
            if(!finish[i]){
                int ok=1;
                for(int j=0;j<m;j++) if(need[i][j] > avail[j]) { ok=0; break; }
                if(ok){
                    for(int j=0;j<m;j++) avail[j] += alloc[i][j];
                    safeSeq[idx++] = i;
                    finish[i]=1; changed=1;
                }
            }
        }
    } while(changed);
    int all=1; for(int i=0;i<n;i++) if(!finish[i]) all=0;
    if(all){
        printf("System is in safe state. Safe sequence: ");
        for(int i=0;i<idx;i++) printf("P%d ", safeSeq[i]);
        printf("\n");
    } else printf("System is NOT in safe state.\n");
    return 0;
}
