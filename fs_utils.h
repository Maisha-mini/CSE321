#ifndef FS_UTILS_H
#define FS_UTILS_H

#define BLOCK_SIZE 4096
#define TOTAL_BLOCKS 64
#define SUPERBLOCK_OFFSET 0
#define MAGIC_NUMBER 0xEF53
#define INODE_SIZE 256
#define NUM_INODE_BLOCKS 5
#define DATA_BLOCK_START 8
#define NUM_DATA_BLOCKS (TOTAL_BLOCKS - DATA_BLOCK_START)
#define INODE_BITMAP_OFFSET 1
#define DATA_BITMAP_OFFSET 2
#define INODE_TABLE_OFFSET 3
#define DATA_BLOCKS_OFFSET 8
#define NUM_INODES (NUM_INODE_BLOCKS * (BLOCK_SIZE / INODE_SIZE))
#define MAX_BLOCKS_PER_INODE 4 

#include <stdio.h>

struct superblock {
    unsigned short magic_number;
    unsigned short block_size;
    unsigned int total_blocks;
    unsigned int total_inodes;
    unsigned int inode_size;
    unsigned int inode_table_start;
    unsigned int data_block_start;
    unsigned int num_data_blocks;
    unsigned int num_inode_blocks;
};

struct inode {
    unsigned int block_pointer;
    unsigned int used;
    unsigned int size;
    unsigned int blocks[4]; 
};

int read_superblock(FILE *fs_image, struct superblock *sb);
void rebuild_superblock(FILE *fs_image);
void check_inode_bitmap(FILE *fs_image);
void check_data_bitmap(FILE *fs_image);
void check_inode_table(FILE *fs_image);
void check_duplicate_blocks(FILE *fs_image);
void check_bad_blocks(FILE *fs_image);

#endif
