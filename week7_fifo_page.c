#include <stdio.h>
#include <stdlib.h>

int main(void){
    int frames, n;
    printf("Number of frames: "); if(scanf("%d",&frames)!=1) return 0;
    printf("Length of reference string: "); scanf("%d",&n);
    int ref[n];
    printf("Enter reference string:\n");
    for(int i=0;i<n;i++) scanf("%d",&ref[i]);
    int *mem = malloc(frames * sizeof(int));
    for(int i=0;i<frames;i++) mem[i]=-1;
    int pointer=0, faults=0;
    for(int i=0;i<n;i++){
        int found=0;
        for(int j=0;j<frames;j++) if(mem[j]==ref[i]) { found=1; break; }
        if(!found){
            mem[pointer] = ref[i];
            pointer = (pointer+1)%frames;
            faults++;
        }
        // print current frames
        printf("Ref %d: ", ref[i]);
        for(int j=0;j<frames;j++) printf("%d ", mem[j]);
        printf("\n");
    }
    printf("Total page faults: %d\n", faults);
    free(mem);
    return 0;
}
