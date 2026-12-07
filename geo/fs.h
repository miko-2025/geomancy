#ifndef GEO_FS_H
#define GEO_FS_H
void geo_fs_init();
void geo_fs_sync(int read_from_disk);
char geo_fs_remove(const char *path);
#endif
