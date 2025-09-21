#include <stdio.h>
#include <stdlib.h>
#include "fs_utils.h"

int main() {
    FILE *fs_image = fopen("vsfs.img", "r+b");
    if (!fs_image) {
        perror("Error opening file system image");
        return 1;
    }

    struct superblock sb;
    if (read_superblock(fs_image, &sb) != 1 || sb.magic_number != MAGIC_NUMBER) {
        printf("Superblock is invalid. Rebuilding...\n");
        rebuild_superblock(fs_image);
    } else {
        printf("Superblock is valid.\n");
    }

    check_inode_bitmap(fs_image);
    check_data_bitmap(fs_image);
    check_inode_table(fs_image);
    check_duplicate_blocks(fs_image);
    check_bad_blocks(fs_image);

    fclose(fs_image);
    return 0;
}

