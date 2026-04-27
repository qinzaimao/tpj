#ifndef __MY_CARD_H__
#define __MY_CARD_H__

#include "main.h"

#define FLASH_BUFFER_SIZE     (4 * 1024)
#define MAX_VIDEO 8
#define MAX_IMAGES 10
#define MAX_MEDIA 10
#define MAX_NAMELEN 256
#define video_ext_num 4
#define image_ext_num 4
#define MAX_PATH_LEN 100
#define SD_IMAGE_PATH         "/sdcard/"
#define F_OK 0

typedef enum
{
    FORMAT_UNKNOWN,
    FORMAT_JPG,
    FORMAT_PNG,
} ImageFormat;


void card_thread_entry(void *parameter);



#endif /* __MY_CARD_H__ */
