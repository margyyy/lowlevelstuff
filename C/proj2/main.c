//STRUCT BLOCK
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "UUID/uuid.h"
#include <time.h>
#define MAX 3
#define SIZE_TO_FIND 160
struct Block {
    UUIDs id;
    unsigned int size;
    unsigned short flag; // 0 is free, 1 is occupated
};

struct Block* INIT(){
    UUID uuid;
    uuid4(uuid);

    UUIDs hex_string;
    uuids(hex_string, uuid);

    struct Block *b = (struct Block*)malloc(sizeof(struct Block));
    strcpy(b->id,hex_string);
    b->size = rand() % ((999 - 111 + 1) + 111);
    b->flag = rand() % (2);

    return b;
};

struct Block** gen_array_blocks(){
    struct Block **blocks = malloc(MAX * sizeof(struct Block*));
    if (blocks == NULL) {
        return NULL;
    }

    for(int i = 0; i < MAX; i++){
        blocks[i] = INIT();
    }
    return blocks;
}

void printblock(struct Block *b){
    if(b == NULL){
        printf("No block\n");
        return;
    }
    printf("%s %d %d\n", b->id, b->size, b->flag);
}

void occupy_block(struct Block *block){
    block->flag = 1;
}

void release_block(struct Block *block){
    if(block == NULL) return;
    block->flag = 0;
}

struct Block *find_free_block(struct Block **blocks, unsigned int requested_size){
    for(int i = 0; i < MAX; i++){
        if(blocks[i]->size >= requested_size && blocks[i]->flag == 0){
            occupy_block(blocks[i]);
            return blocks[i];
        }
    }
    return NULL;
}

void print_blocks(struct Block **blocks){
    for(int i = 0; i < MAX; i++){
        printf("Block %d >> \n", i+1);
        printblock(blocks[i]);
    }
}

void freeall(struct Block **blocks){
    for(int i = 0; i < MAX; i++){
        free(blocks[i]);
    }
    free(blocks);
}
//let's see the output from valgrind
// ==139040==
// ==139040== HEAP SUMMARY:
// ==139040==     in use at exit: 0 bytes in 0 blocks
// ==139040==   total heap usage: 5 allocs, 5 frees, 1,192 bytes allocated
// ==139040==
// ==139040== All heap blocks were freed -- no leaks are possible
// ==139040==
// ==139040== For lists of detected and suppressed errors, rerun with: -s
// ==139040== ERROR SUMMARY: 0 errors from 0 contexts (suppressed: 0 from 0)
// So now we got 0 memory leak!!



int main(){
    srand(time(NULL));

    struct Block **b = gen_array_blocks();
    print_blocks(b);

    printf("\nBlock with size %d\n", SIZE_TO_FIND);
    struct Block *block_to_find = find_free_block(b, SIZE_TO_FIND);
    printblock(block_to_find);

    release_block(block_to_find);
    print_blocks(b);

    printf("\nBlock with size %d\n", 342);
    printblock(find_free_block(b, 342));

    print_blocks(b);
    freeall(b);

    return 0;
}
