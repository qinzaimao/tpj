#include "my_uart.h"

// 串口配置
struct rt_semaphore rx_sem;
rt_device_t serial;
#define SAMPLE_UART_NAME "uart2"
#define REC_BUF_SIZE 32
unsigned char recibuf[REC_BUF_SIZE];

// 协议配置
#define FRAME_HEADER 0x40 // 你自己的帧头（保留）
#define FRAME_LENGTH 8    // 固定帧长度

// 你自己的结构体（保留，用于存数据）
typedef struct
{
    uint8_t Lfloor_status;
    uint8_t Hfloor_status;
    uint8_t overload_status;
    uint8_t Running_status;
    uint8_t Running_dir;
    uint8_t failure_status;
    uint8_t wait_music;
    uint8_t nextplay;
} elevator;

elevator voice_state;

// 串口接收回调
rt_err_t uart_input(rt_device_t dev, rt_size_t size)
{
    if (size > 0)
        rt_sem_release(&rx_sem);
    return RT_EOK;
}

// 数组比较（协议需要，保留）
bool compareArrays(unsigned char arr1[], unsigned char arr2[], int size)
{
    for (int i = 0; i < size; i++)
    {
        if (arr1[i] != arr2[i])
            return false;
    }
    return true;
}

// CRC 校验（协议需要，保留）
unsigned int crc_check(unsigned char *data, unsigned char length)
{
    int i;
    unsigned crc_result = 0xffff;
    while (length--)
    {
        crc_result ^= *data++;
        for (i = 0; i < 8; i++)
        {
            if (crc_result & 0x01)
                crc_result = (crc_result >> 1) ^ 0xa001;
            else
                crc_result = crc_result >> 1;
        }
    }
    return (crc_result = ((crc_result & 0xff) << 8) | (crc_result >> 8));
}

// ==================== 核心协议解析（只保留框架，你自己重写）====================
void MNKCmdparsing(void)
{
    // 这里只保留最基础的 CRC 校验
    uint8_t crc = 0;
    for (uint8_t i = 0; i < 7; i++)
    {
        rt_kprintf("%02x ", recibuf[i]);
        crc ^= recibuf[i];
    }
    rt_kprintf("\n");
    rt_kprintf("\n");
    rt_kprintf("\n");

    if (recibuf[7] != crc)
    {
        rt_kprintf("recibuf[7]: %0x\n", recibuf[7]);
        rt_kprintf("crc: %0x\n", crc);
        rt_kprintf("CRC error\n");
        return;
    }
    uart_value.uart_recive_flag = true;
    uart_value.arrow = recibuf[1] & ARROW_BIT;
    uart_value.arrow_blink = (recibuf[1] >> ARROW_BLINK_BIT) & 0x01;
    uart_value.overload_status = (recibuf[1] >> OVERLOAD_BIT) & 0x01;
    uart_value.run_status = (recibuf[1] >> RUN_STATUS_BIT) & 0x01;
    uart_value.door_status = (recibuf[1] >> DOOR_STATUS_BIT) & 0x01;
    uart_value.voice_status = (recibuf[5] >> VIOCE_STATUS_BIT) & 0x01;
    // ==================== 楼层解析 ====================
    // 1. 楼层十位：第3字节(recibuf[2]) bit0~bit5 （6位）
    uint8_t floor_ten = recibuf[2] & 0x3F; // 0x3F = 00111111
    // 2. 楼层个位：第3字节bit6+bit7 + 第4字节bit0~bit3 （共6位）
    uint8_t part1 = (recibuf[2] >> 6) & 0x03; // bit6、bit7
    uint8_t part2 = recibuf[3] & 0x0F;        // bit0~bit3
    uint8_t floor_one = (part1 << 4) | part2;

    // 3. 最终楼层
    rt_kprintf("floor_L: %d\n", floor_one);
    rt_kprintf("floor_H: %d\n", floor_ten);
    rt_kprintf("voice_status: %d\n", uart_value.voice_status);
    rt_kprintf("overload_status: %d\n", uart_value.overload_status);
    rt_kprintf("run_status: %s\n", uart_value.run_status ? "stopped" : "running");
    rt_kprintf("door_status: %s\n", uart_value.door_status ? "open" : "close");
}
void uart_thread_entry(void *parameter)
{
    uint8_t ch;
    uint8_t recv_cnt = 0;
    uint16_t recv_timeout = 0; // 接收超时，防乱码
    rt_err_t ret;

    serial = rt_device_find(SAMPLE_UART_NAME);
    if (!serial)
    {
        rt_kprintf("[UART] find uart2 failed!\n");
        return;
    }

    rt_sem_init(&rx_sem, "rx_sem", 0, RT_IPC_FLAG_FIFO);
    ret = rt_device_open(serial, RT_DEVICE_OFLAG_RDWR | RT_DEVICE_FLAG_INT_RX);

    if (ret != RT_EOK)
    {
        rt_kprintf("[UART] open uart2 failed!\n");
        return;
    }

    rt_device_set_rx_indicate(serial, uart_input);
    rt_kprintf("[UART] uart2 init ok\n");

    while (1)
    {
        // 等待信号量（不耗CPU）
        if (rt_sem_take(&rx_sem, RT_WAITING_FOREVER) != RT_EOK)
            continue;

        // 读出所有数据
        while (rt_device_read(serial, -1, &ch, 1) == 1)
        {
            // 超时保护：超过一定时间没收到完整帧 → 重置
            if (recv_timeout++ > 50)
            {
                recv_cnt = 0;
                recv_timeout = 0;
                // rt_kprintf("frame timeout\n");
            }

            // 帧头检测
            if (recv_cnt == 0)
            {
                if (ch != FRAME_HEADER)
                    continue;
                rt_kprintf("接收到帧头\n");
                // 正确帧头，开始接收
                memset(recibuf, 0, sizeof(recibuf));
                recibuf[0] = ch;
                recv_cnt = 1;
                recv_timeout = 0;
            }
            else
            {
                if (recv_cnt < FRAME_LENGTH)
                {
                    recibuf[recv_cnt++] = ch;
                }

                // 收满一帧
                if (recv_cnt == FRAME_LENGTH)
                {
                    MNKCmdparsing();
                    recv_cnt = 0; // 立即准备下一帧
                    recv_timeout = 0;
                }
            }
        }
    }
}
