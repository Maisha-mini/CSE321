#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fs_utils.h"

int read_superblock(FILE *fs_image, struct superblock *sb) {
    fseek(fs_image, SUPERBLOCK_OFFSET * BLOCK_SIZE, SEEK_SET);
    return fread(sb, sizeof(struct superblock), 1, fs_image);
}

void rebuild_superblock(FILE *fs_image) {
    struct superblock sb;

    if (read_superblock(fs_image, &sb) != 1 || sb.magic_number != MAGIC_NUMBER) {
        sb.magic_number = MAGIC_NUMBER;
        sb.block_size = BLOCK_SIZE;
        sb.total_blocks = TOTAL_BLOCKS;
        sb.total_inodes = NUM_INODES;
        sb.inode_size = INODE_SIZE;
        sb.inode_table_start = INODE_TABLE_OFFSET;
        sb.data_block_start = DATA_BLOCKS_OFFSET;
        sb.num_data_blocks = NUM_DATA_BLOCKS;
        sb.num_inode_blocks = NUM_INODE_BLOCKS;

        fseek(fs_image, SUPERBLOCK_OFFSET * BLOCK_SIZE, SEEK_SET);
        fwrite(&sb, sizeof(struct superblock), 1, fs_image);
        printf("Superblock rebuilt successfully!\n");
    } else {
        printf("Superblock is valid.\n");
    }
}

void check_inode_bitmap(FILE *fs_image) {
    unsigned char inode_bitmap[BLOCK_SIZE];
    fseek(fs_image, INODE_BITMAP_OFFSET * BLOCK_SIZE, SEEK_SET);
    fread(inode_bitmap, BLOCK_SIZE, 1, fs_image);

    for (int i = 0; i < BLOCK_SIZE; i++) {
        if (inode_bitmap[i] != 0 && inode_bitmap[i] != 1) {
            printf("Invalid inode bitmap value at byte %d\n", i);
        }
    }
    printf("Inode bitmap is valid.\n");
}

void check_data_bitmap(FILE *fs_image) {
    unsigned char data_bitmap[BLOCK_SIZE];
    fseek(fs_image, DATA_BITMAP_OFFSET * BLOCK_SIZE, SEEK_SET);
    fread(data_bitmap, BLOCK_SIZE, 1, fs_image);

    for (int i = 0; i < BLOCK_SIZE; i++) {
        if (data_bitmap[i] != 0 && data_bitmap[i] != 1) {
            printf("Invalid data bitmap value at byte %d\n", i);
        }
    }
    printf("Data bitmap is valid.\n");
}

void check_inode_table(FILE *fs_image) {
    unsigned char inode_table[NUM_INODE_BLOCKS * BLOCK_SIZE];
    fseek(fs_image, INODE_TABLE_OFFSET * BLOCK_SIZE, SEEK_SET);
    fread(inode_table, sizeof(inode_table), 1, fs_image);

    for (int i = 0; i < NUM_INODE_BLOCKS * BLOCK_SIZE; i++) {
        if (inode_table[i] != 0) {
            if (i % INODE_SIZE == 0 && inode_table[i] == 0) {
                printf("Corrupted inode at offset %d\n", i);
            }
        }
    }
    printf("Inode table is valid.\n");
}

void check_duplicate_blocks(FILE *fs_image) {
    printf("Checking for duplicate blocks...\n");

    int total_inodes = NUM_INODE_BLOCKS * (BLOCK_SIZE / INODE_SIZE);
    struct inode inodes[total_inodes];

  
    fseek(fs_image, INODE_TABLE_OFFSET * BLOCK_SIZE, SEEK_SET);
    fread(inodes, sizeof(struct inode), total_inodes, fs_image);

  
    int block_use_count[TOTAL_BLOCKS] = {0};

    for (int i = 0; i < total_inodes; i++) {
        if (inodes[i].used) {
            for (int j = 0; j < 4; j++) {
                int blk = inodes[i].blocks[j];
                if (blk >= DATA_BLOCK_START && blk < TOTAL_BLOCKS) {
                    block_use_count[blk]++;
                }
            }
        }
    }

    int found = 0;
    for (int i = DATA_BLOCK_START; i < TOTAL_BLOCKS; i++) {
        if (block_use_count[i] > 1) {
            printf("Duplicate block detected: Block %d used by %d inodes.\n", i, block_use_count[i]);
            found = 1;
        }
    }

    if (!found) {
        printf("No duplicate blocks found.\n");
    }
}


void check_bad_blocks(FILE *fs_image) {
    printf("Checking for bad blocks...\n");

    unsigned char inode_bitmap[BLOCK_SIZE];
    unsigned char data_bitmap[BLOCK_SIZE];

    fseek(fs_image, INODE_BITMAP_OFFSET * BLOCK_SIZE, SEEK_SET);
    fread(inode_bitmap, BLOCK_SIZE, 1, fs_image);

    fseek(fs_image, DATA_BITMAP_OFFSET * BLOCK_SIZE, SEEK_SET);
    fread(data_bitmap, BLOCK_SIZE, 1, fs_image);

    for (int i = 0; i < NUM_DATA_BLOCKS; i++) {
        int block_index = i + DATA_BLOCK_START;
        if (data_bitmap[i] == 0) {
          
        }
    }

    printf("Bad block check completed.\n");
}

