#ifndef APP_FS_H
#define APP_FS_H

#include <stdbool.h>

/* 生成ヘッダ lfs_util.h が -Wsign-conversion 警告を出すため。hal_data.h より先に include した TU でだけ効く */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wsign-conversion"
#include "lfs.h"
#pragma GCC diagnostic pop

/* XSPI0 上の LittleFS をマウントする。マウントできなければ app_config.h の範囲内だけ format する */
bool fs_init(void);

lfs_t * fs_lfs(void);

/* LFS_NO_MALLOC のためキャッシュは静的に1つだけ。同時に開けるのは1ファイル（二重オープンは LFS_ERR_NOMEM） */
int fs_file_open(lfs_file_t * f, const char * path, int flags);
int fs_file_close(lfs_file_t * f);

#endif /* APP_FS_H */
