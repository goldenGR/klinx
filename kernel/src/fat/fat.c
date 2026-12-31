// *****************
// fat/fat.c
// FAT Implementation
// copyright (c) Odysseas Chryssos
// *****************

#include "fat.h"
#include <stdint.h>
#include <stddef.h>
#include <limine.h>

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

void ls(const uint8_t *sector0)
{

}

void readFile(){
    
}

    uint8_t  jump[3];          
    char     oem[8];            
    uint16_t bytes_per_sector;  
    uint8_t  secters_per_cluster;
    uint16_t reserved_sectors_count;
    uint8_t  fat_count;
    uint16_t root_entry_count;
    uint16_t sectors_logical;
    uint8_t  media_description_type;
    uint16_t sectors_perFat;
    uint16_t sectors_perTrack;
    uint16_t heads_on_storage_media;
    uint32_t hidden_sectors;
    uint32_t large_sector; 