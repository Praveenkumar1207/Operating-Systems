#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int main(void){
    int frames, n;
    printf("Frames: "); if(scanf("%d",&frames)!=1) return 0;
    printf("Length of reference string: "); scanf("%d",&n);
    int ref[n];
    for(int i=0;i<n;i++) scanf("%d",&ref[i]);
    int *mem = malloc(frames*sizeof(int));
    int *time = malloc(frames*sizeof(int));
    for(int i=0;i<frames;i++){ mem[i]=-1; time[i]=0; }
    int faults=0, t=0;
    for(int i=0;i<n;i++){
        t++;
        int found=-1;
        for(int j=0;j<frames;j++) if(mem[j]==ref[i]) { found=j; time[j]=t; break; }
        if(found==-1){
            // find empty
            int empty=-1;
            for(int j=0;j<frames;j++) if(mem[j]==-1) { empty=j; break; }
            if(empty!=-1){ mem[empty]=ref[i]; time[empty]=t; }
            else {
                // replace LRU
                int lru_idx=0, min=INT_MAX;
                for(int j=0;j<frames;j++) if(time[j] < min){ min=time[j]; lru_idx=j; }
                mem[lru_idx] = ref[i]; time[lru_idx]=t;
            }
            faults++;
        }
        printf("Ref %d: ", ref[i]);
        for(int j=0;j<frames;j++) printf("%d ", mem[j]);
        printf("\n");
    }
    printf("Total faults: %d\n", faults);
    free(mem); free(time);
    return 0;
}
