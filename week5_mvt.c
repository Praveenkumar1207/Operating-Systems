#include <stdio.h>
#include <stdlib.h>

typedef struct Block { int start, size; struct Block *next; } Block;

Block* newBlock(int s,int sz){ Block* b = malloc(sizeof(Block)); b->start=s; b->size=sz; b->next=NULL; return b; }

int allocate_best(Block **head, int pid, int req){
    Block *best=NULL, *best_prev=NULL, *prev=NULL, *cur=*head;
    while(cur){
        if(cur->size >= req && (!best || cur->size < best->size)){ best=cur; best_prev=prev; }
        prev=cur; cur=cur->next;
    }
    if(!best) return -1;
    int addr = best->start;
    best->start += req; best->size -= req;
    if(best->size==0){
        if(best_prev) best_prev->next = best->next; else *head = best->next;
        free(best);
    }
    return addr;
}

void deallocate(Block **head, int addr, int size){
    Block *node = newBlock(addr, size);
    // insert sorted by start
    if(!*head || (*head)->start > addr){ node->next = *head; *head = node; return; }
    Block *cur = *head;
    while(cur->next && cur->next->start < addr) cur = cur->next;
    node->next = cur->next; cur->next = node;
    // coalesce
    cur = *head;
    while(cur && cur->next){
        if(cur->start + cur->size == cur->next->start){
            cur->size += cur->next->size;
            Block *tmp = cur->next; cur->next = tmp->next; free(tmp);
        } else cur = cur->next;
    }
}

int main(void){
    int mem;
    printf("Total memory size: "); if(scanf("%d",&mem)!=1) return 0;
    Block *freeList = newBlock(0, mem);
    int choice;
    while(1){
        printf("1)allocate 2)deallocate 3)show free list 4)exit: "); if(scanf("%d",&choice)!=1) break;
        if(choice==1){
            int pid,size; printf("pid size: "); scanf("%d %d",&pid,&size);
            int addr = allocate_best(&freeList, pid, size);
            if(addr==-1) printf("Allocation failed\n"); else printf("Allocated at %d\n", addr);
        } else if(choice==2){
            int addr,size; printf("addr size: "); scanf("%d %d",&addr,&size);
            deallocate(&freeList, addr, size); printf("Deallocated\n");
        } else if(choice==3){
            Block *cur = freeList; printf("Free list: start:size\n");
            while(cur){ printf("%d:%d ", cur->start, cur->size); cur=cur->next; } printf("\n");
        } else break;
    }
    return 0;
}
