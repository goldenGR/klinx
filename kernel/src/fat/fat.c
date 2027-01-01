// *****************
// fat/fat.c
// FAT Implementation
// copyright (c) Odysseas Chryssos
// *****************

#include "fat.h"
#include <stdint.h>
#include <stddef.h>
#include <limine.h>
#include "graphics.h"

struct __attribute__((packed)) bpb
{
    // shared with FAT16 (your fields)
    uint8_t  jump[3];
    char     oem[8];
    uint16_t bytes_per_sector;
    uint8_t  secters_per_cluster;
    uint16_t reserved_sectors_count;
    uint8_t  fat_count;
    uint16_t root_entry_count;       // 0 on FAT32
    uint16_t sectors_logical;        // 0 on FAT32
    uint8_t  media_description_type;
    uint16_t sectors_perFat;         // 0 on FAT32
    uint16_t sectors_perTrack;
    uint16_t heads_on_storage_media;
    uint32_t hidden_sectors;
    uint32_t large_sector;           // total sectors

    // FAT32 only, starts at offset 36
    uint32_t sectors_perFat32;       // use this one
    uint16_t flags;
    uint16_t version;
    uint32_t root_cluster;           // offset 44, usually 2
    uint16_t fsinfo_sector;
    uint16_t backup_boot_sector;
    uint8_t  reserved[12];
    uint8_t  drive_number;
    uint8_t  reserved1;
    uint8_t  boot_signature;
    uint32_t volume_id;
    char     volume_label[11];
    char     fs_type[8];             // "FAT32   "
};

_Static_assert(offsetof(struct bpb, root_cluster) == 44, "bad offset");
_Static_assert(sizeof(struct bpb) == 90, "FAT32 BPB must be 90 bytes");

struct __attribute__((packed)) dir_entry
{
    char     name[11];
    uint8_t  attributes;
    uint8_t  unused[14];      
    uint16_t first_cluster;   
    uint32_t size;     
};

_Static_assert(sizeof(struct dir_entry) == 32, "entry must be 32 bytes");

__attribute__((used, section(".limine_requests")))
static volatile struct limine_module_request module_request = {
    .id = LIMINE_MODULE_REQUEST_ID,
    .revision = 0
};

const uint8_t *createDiskImage(){

    if (module_request.response == NULL || module_request.response->module_count < 1)
        return NULL;

    const uint8_t *image = module_request.response->modules[0]->address;
    return image;
}

uint32_t fat_nextCluster(const uint8_t *sector0, uint32_t cluster){
    const struct bpb *b = (const struct bpb *)sector0;
    int offset = b->reserved_sectors_count;

    uint32_t *fat = (uint32_t *)(sector0 + offset * b->bytes_per_sector);
    return fat[cluster] & 0x0FFFFFFF;
}

int fat_createClusterOfsset(const struct bpb *b, uint32_t cluster){
    int offset = b->reserved_sectors_count + b->fat_count * b->sectors_perFat32;
    offset += b->secters_per_cluster * (cluster - 2);

    return offset;
}

void fat_ls(const uint8_t *sector0, const char *folderPath){
    const struct bpb *b = (const struct bpb *)sector0;
    int offset;
    uint32_t nextCluster;
    int screenOffset = 0;

    if (folderPath == NULL){
        // we are in root now
        nextCluster = b->root_cluster;
    }else{
        // the folder cluster
    }
    
    while (nextCluster != 0x00){
        offset = fat_createClusterOfsset(b, nextCluster);
        const struct dir_entry *cluster = (const struct dir_entry *)(sector0 + offset * b->bytes_per_sector);

        fb_drawString("ls", 0, 0, 255, 0, 100, 2);

        for (int i=0; i < b->secters_per_cluster * b->bytes_per_sector / 32; i++){
            if ((uint8_t)cluster[i].name[0] == 0x00){ // we finished here
                return;
            }
            if ((uint8_t)cluster[i].name[0] == 0xE5 || (uint8_t)cluster[i].attributes == 0x0F || ((uint8_t)cluster[i].attributes & 0x08) != 0){
                continue;
            }
            fb_drawString(cluster[i].name, 0, 0, 255, 0, 150 + (screenOffset * 20), 2);
            screenOffset ++;
        }

        nextCluster = fat_nextCluster(sector0, nextCluster);
    }

    return;
}

void readFile(){
    
}

    // shared with FAT16 (your fields)
    uint8_t  jump[3];
    char     oem[8];
    uint16_t bytes_per_sector;
    uint8_t  secters_per_cluster;
    uint16_t reserved_sectors_count;
    uint8_t  fat_count;
    uint16_t root_entry_count;       // 0 on FAT32
    uint16_t sectors_logical;        // 0 on FAT32
    uint8_t  media_description_type;
    uint16_t sectors_perFat;         // 0 on FAT32
    uint16_t sectors_perTrack;
    uint16_t heads_on_storage_media;
    uint32_t hidden_sectors;
    uint32_t large_sector;           // total sectors

    // FAT32 only, starts at offset 36
    uint32_t sectors_perFat32;       // use this one
    uint16_t flags;
    uint16_t version;
    uint32_t root_cluster;           // offset 44, usually 2
    uint16_t fsinfo_sector;
    uint16_t backup_boot_sector;
    uint8_t  reserved[12];
    uint8_t  drive_number;
    uint8_t  reserved1;
    uint8_t  boot_signature;
    uint32_t volume_id;
    char     volume_label[11];
    char     fs_type[8];             // "FAT32   "