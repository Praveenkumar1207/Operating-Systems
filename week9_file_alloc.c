#include <stdio.h>
#include <stdlib.h>

void contiguous(int disk[], int diskSize, int fileSize){
    int start=-1;
    for(int i=0;i<=diskSize-fileSize;i++){
        int ok=1;
        for(int j=0;j<fileSize;j++) if(disk[i+j]) { ok=0; break; }
        if(ok){ start=i; break; }
    }
    if(start==-1) printf("Contiguous allocation failed\n");
    else { printf("Contiguous allocated at start block %d\n", start); for(int j=0;j<fileSize;j++) disk[start+j]=1; }
}

void indexed(int disk[], int diskSize, int fileSize){
    int idx=-1;
    for(int i=0;i<diskSize;i++) if(!disk[i]){ idx=i; break; }
    if(idx==-1){ printf("Indexed allocation failed (no index block)\n"); return; }
    printf("Index block at %d. Blocks: ", idx);
    disk[idx]=1;
    int allocated=0;
    for(int i=0;i<diskSize && allocated<fileSize;i++) if(!disk[i] && i!=idx){ printf("%d ", i); disk[i]=1; allocated++; }
    if(allocated<fileSize) printf("\nIndexed allocation incomplete\n"); else printf("\nIndexed allocation done\n");
}

void linked_alloc(int disk[], int diskSize, int fileSize){
    int allocated=0;
    int prev=-1, head=-1;
    for(int i=0;i<diskSize && allocated<fileSize;i++){
        if(!disk[i]){ if(head==-1) head=i; else printf("%d -> ", prev); printf("%d ", i); if(prev!=-1){} disk[i]=1; prev=i; allocated++; }
    }
    if(allocated<fileSize) printf("\nLinked allocation failed\n"); else printf("\nLinked allocation done\n");
}

int main(void){
    int diskSize;
    printf("Disk blocks: "); if(scanf("%d",&diskSize)!=1) return 0;
    int disk[diskSize]; for(int i=0;i<diskSize;i++) disk[i]=0;
    int fileSize;
    printf("File size (blocks): "); scanf("%d",&fileSize);
    printf("1)Contiguous 2)Indexed 3)Linked: "); int ch; scanf("%d",&ch);
    if(ch==1) contiguous(disk,diskSize,fileSize);
    else if(ch==2) indexed(disk,diskSize,fileSize);
    else linked_alloc(disk,diskSize,fileSize);
    return 0;
}
