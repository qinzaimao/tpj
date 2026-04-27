#include "my_card.h"
#include <rtthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#include <dirent.h>
#include <dfs_posix.h>

// ====================== 宏定义 ======================
// #define FLASH_BUFFER_SIZE     (4 * 1024)
// #define MAX_IMAGES            20
// #define MAX_NAMELEN           256
// #define image_ext_num         4

static const char *image_ext[] = {"jpg", "JPG", "png", "PNG"};

// 固定图片列表
static const char *fixed_image_list[] = {
    "/sdcard/p0.jpg",
    "/sdcard/p1.jpg",
    "/sdcard/p2.jpg",
};
#define FIXED_IMAGE_COUNT (sizeof(fixed_image_list) / sizeof(fixed_image_list[0]))

static char flash_buffer[FLASH_BUFFER_SIZE];
// int update_pic_cnt = 0;
// extern uint8_t card_inserted;

// ====================== 工具函数 ======================
long safe_get_file_size(FILE *fp)
{
    if (!fp)
        return -1;
    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    return size;
}

bool check_flash_free_space(const char *path, long need_size)
{
    struct statfs fs_info;
    if (dfs_statfs(path, &fs_info) != 0)
        return false;
    return ((unsigned long long)fs_info.f_bfree * fs_info.f_bsize) > need_size;
}

void save_begin(void) {}

// ====================== 图片格式判断 ======================
static bool IsImageFile(const char *filename)
{
    const char *dot = strrchr(filename, '.');
    if (!dot || dot == filename)
    {
        return false;
    }
    const char *ext = dot + 1;
    for (int i = 0; i < image_ext_num; i++)
    {
        if (strcasecmp(ext, image_ext[i]) == 0)
        {
            return true;
        }
    }
    return false;
}

// ====================== 读取固定文件列表 ======================
static int ScanImages(char files[MAX_IMAGES][MAX_NAMELEN], int max)
{
    rt_kprintf("[信息] 检查 SD 卡图片: p0.jpg / p1.jpg / p2.jpg\n");

    int count = 0;
    for (int i = 0; i < FIXED_IMAGE_COUNT && count < max; i++)
    {
        const char *path = fixed_image_list[i];

        // 检查是否存在
        if (access(path, F_OK) != 0)
        {
            rt_kprintf("[信息] %s 不存在，跳过\n", path);
            continue;
        }

        // 检查是否是图片
        if (IsImageFile(path))
        {
            strncpy(files[count], path, MAX_NAMELEN - 1);
            rt_kprintf("[信息] 找到: %s\n", path);
            count++;
        }
    }

    rt_kprintf("[信息] 共找到 %d 张图片\n", count);
    return count;
}

// ====================== 更新到 /data/ ======================
static bool UpdateImages(void)
{
    char files[MAX_IMAGES][MAX_NAMELEN] = {0};
    int count = ScanImages(files, MAX_IMAGES);

    if (count <= 0)
    {
        rt_kprintf("[提示] 未找到任何图片\n");
        return false;
    }
    update_pic_cnt = 0;
    for (int i = 0; i < count; i++)
    {
        char *src = files[i];
        const char *fname = strrchr(src, '/') + 1;
        const char *ext = strrchr(fname, '.');
        if (!ext)
            continue;

        char dst[64];
        snprintf(dst, sizeof(dst), "/data/pic%d%s", i, ext);

        FILE *in = fopen(src, "rb");
        if (!in)
            continue;
        long sz = safe_get_file_size(in);
        if (sz <= 0)
        {
            fclose(in);
            continue;
        }

        // 空间不足则停止
        if (!check_flash_free_space("/data", sz))
        {
            fclose(in);
            rt_kprintf("[错误] 空间不足\n");
            break;
        }

        // 删除旧图
        char temp[64];
        const char *exts[] = {".jpg", ".png"};
        for (int j = 0; j < 2; j++)
        {
            snprintf(temp, sizeof(temp), "/data/pic%d%s", i, exts[j]);
            if (access(temp, F_OK) == 0)
                remove(temp);
        }

        // 写入
        int fd = open(dst, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        FILE *out = fdopen(fd, "wb");

        long total = 0;
        size_t rd;
        while ((rd = fread(flash_buffer, 1, FLASH_BUFFER_SIZE, in)) > 0)
        {
            fwrite(flash_buffer, 1, rd, out);
            total += rd;
        }

        if (total == sz)
        {
            update_pic_cnt = i + 1;
            rt_kprintf("[成功] 拷贝: %s\n", dst);
        }
        else
        {
            remove(dst);
            rt_kprintf("[失败] 拷贝: %s\n", dst);
        }

        fclose(out);
        fclose(in);
    }

    save_begin();
    rt_kprintf("[完成] 图片更新结束，共更新 %d 张\n", update_pic_cnt);
    if (update_pic_cnt > 0)
    {
        update_state = UPDATE_CONNECT;
        img_in_data = true;
    }
    else
        img_in_data = false;
    return true;
}

// ====================== SD卡线程 ======================
static uint8_t updated = 0;

void card_thread_entry(void *parameter)
{
    while (1)
    {
        if (card_inserted)
        {
            if (!updated)
            {
                rt_thread_mdelay(1000); // 等待挂载稳定
                if (card_device_ok)
                {
                    updated = 1;
                    rt_kprintf("\n==== SD 卡已插入，开始更新图片 ====\n");
                    UpdateImages();
                }
                else
                {
                    update_state = UPDATE_RENEW;
                }
            }
        }
        else
        {
            updated = 0;
        }
        rt_thread_mdelay(200);
    }
}
