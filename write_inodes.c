#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 4096
#define INODE_TABLE_OFFSET 3
#define INODE_SIZE 256
#define DATA_BLOCK 8  // Shared block for duplicate test

struct inode {
    unsigned int used;
    unsigned int size;
    unsigned int blocks[4];
};

int main() {
    FILE *fp = fopen("vsfs.img", "r+b");
    if (!fp) {
        perror("fs image");
        return 1;
    }

    struct inode inode1 = {1, 1000, {DATA_BLOCK, 0, 0, 0}};
    struct inode inode2 = {1, 1000, {DATA_BLOCK, 0, 0, 0}};  // duplicate block

    fseek(fp, INODE_TABLE_OFFSET * BLOCK_SIZE, SEEK_SET);
    fwrite(&inode1, sizeof(struct inode), 1, fp);
    fwrite(&inode2, sizeof(struct inode), 1, fp);

    fclose(fp);
    printf("Test inodes written.\n");
    return 0;
}

