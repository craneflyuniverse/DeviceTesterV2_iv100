#include <rtthread.h>
#include "rtdevice.h"
#include "board.h"
#include "string.h"
#include <at.h>
#include "x_led.h"

#define CAN_DEV_NAME       "can1"      /* CAN 设备名称 */

#define PIN_CAN_PWR_EN GET_PIN(B,5)

static struct rt_semaphore rx_sem;     /* 用于接收消息的信号量 */
static rt_device_t can_dev;            /* CAN 设备句柄 */
static rt_thread_t thread;             /* CAN 接收处理线程 */


/* 接收数据回调函数 */
static rt_err_t can_rx_call(rt_device_t dev, rt_size_t size)
{
    /* CAN 接收到数据后产生中断，调用此回调函数，然后发送接收信号量 */
    rt_sem_release(&rx_sem);

    return RT_EOK;
}

static void can_rx_thread(void *parameter)
{
    int i;
    struct rt_can_msg rxmsg = {0};

    /* 设置接收回调函数 */
    rt_device_set_rx_indicate(can_dev, can_rx_call);

#ifdef RT_CAN_USING_HDR
    rt_err_t res;
    struct rt_can_filter_item items[5] =
    {
        RT_CAN_FILTER_ITEM_INIT(0x100, 0, 0, 0, 0x700, RT_NULL, RT_NULL), /* std,match ID:0x100~0x1ff，hdr 为 - 1，设置默认过滤表 */
        RT_CAN_FILTER_ITEM_INIT(0x300, 0, 0, 0, 0x700, RT_NULL, RT_NULL), /* std,match ID:0x300~0x3ff，hdr 为 - 1 */
        RT_CAN_FILTER_ITEM_INIT(0x211, 0, 0, 0, 0x7ff, RT_NULL, RT_NULL), /* std,match ID:0x211，hdr 为 - 1 */
        RT_CAN_FILTER_STD_INIT(0x486, RT_NULL, RT_NULL),                  /* std,match ID:0x486，hdr 为 - 1 */
        {0x555, 0, 0, 0, 0x7ff, 7,}                                       /* std,match ID:0x555，hdr 为 7，指定设置 7 号过滤表 */
    };
    struct rt_can_filter_config cfg = {5, 1, items}; /* 一共有 5 个过滤表 */
    /* 设置硬件过滤表 */
    res = rt_device_control(can_dev, RT_CAN_CMD_SET_FILTER, &cfg);
    RT_ASSERT(res == RT_EOK);
    rt_kprintf("Filter :%d", res);
#endif

    while (1)
    {
        /* hdr 值为 - 1，表示直接从 uselist 链表读取数据 */
        rxmsg.hdr = -1;
        /* 阻塞等待接收信号量 */
        rt_sem_take(&rx_sem, RT_WAITING_FOREVER);
        /* 从 CAN 读取一帧数据 */
        rt_device_read(can_dev, 0, &rxmsg, sizeof(rxmsg));
        /* 打印数据 ID 及内容 */
        at_server_printf("+CANRECV:%03X#", rxmsg.id);
        for (i = 0; i < rxmsg.len; i++)
        {
            at_server_printf("%02X", rxmsg.data[i]);
        }
        at_server_printfln("");
        at_server_print_result(AT_RESULT_OK);
    }
}

int x_api_can_baud(int baud) {
    rt_err_t res;

    if (can_dev) {
        /* 设置 CAN 通信的波特率为 500kbit/s*/
        res = rt_device_control(can_dev, RT_CAN_CMD_SET_BAUD, (void *)baud);
        return res;
    }

    return RT_ERROR;

}

static uint8_t hex2dec(char c) {
    if ((c) <= '9' && (c) >= '0') {
        return (c - '0');
    }
    if (c >= 'a' && c <= 'f') {
        return (c - 'a' + 10);
    }
    if (c >= 'A' && c <= 'F') {
        return (c - 'A' + 10);
    }

    return 0;
}

int x_api_can_send(struct rt_can_msg *msg) {
    if (can_dev) {
        rt_size_t  size;

        /* 发送一帧 CAN 数据 */
        size = rt_device_write(can_dev, 0, &msg, sizeof(msg));
        if (size != 0) {
            return RT_EOK;
        }
    }

    rt_kprintf("[BDG] can dev write data failed!\n");
    return RT_ERROR;
}

int x_api_can_close() {
    rt_pin_mode(PIN_CAN_PWR_EN, PIN_MODE_OUTPUT);
    rt_pin_write(PIN_CAN_PWR_EN, PIN_LOW);

    return RT_EOK;
}

int x_api_can_open() {
    rt_err_t res;

    /* 打开CAN收发器芯片供电 */
    rt_pin_mode(PIN_CAN_PWR_EN, PIN_MODE_OUTPUT);
    rt_pin_write(PIN_CAN_PWR_EN, PIN_HIGH);
    rt_hw_us_delay(200);

    /* 查找 CAN 设备 */
    if (!can_dev) {
        can_dev = rt_device_find(CAN_DEV_NAME);
        if (!can_dev)
        {
            rt_kprintf("[BDG] find %s failed!\n", CAN_DEV_NAME);
            return RT_ERROR;
        }

        /* 初始化 CAN 接收信号量 */
        rt_sem_init(&rx_sem, "rx_sem", 0, RT_IPC_FLAG_FIFO);
    }

    /* 以中断接收及发送方式打开 CAN 设备 */
    res = rt_device_open(can_dev, RT_DEVICE_FLAG_INT_TX | RT_DEVICE_FLAG_INT_RX);
    RT_ASSERT(res == RT_EOK);

    /* 设置 CAN 通信的波特率为 500kbit/s*/
    res = rt_device_control(can_dev, RT_CAN_CMD_SET_BAUD, (void *)CAN500kBaud);
    RT_ASSERT(res == RT_EOK);

    /* 设置 CAN 的工作模式为正常工作模式 */
    res = rt_device_control(can_dev, RT_CAN_CMD_SET_MODE, (void *)RT_CAN_MODE_NORMAL);
    RT_ASSERT(res == RT_EOK);

    /* 获取 CAN 总线设备的状态 */
    // res = rt_device_control(can_dev, RT_CAN_CMD_GET_STATUS, &status);
    // RT_ASSERT(res == RT_EOK);
    // rt_kprintf("open can %d, status %d\n", res, status);

    /* 创建数据接收线程 */
    if (rt_thread_find("can_rx") == RT_NULL) {
        thread = rt_thread_create("can_rx", can_rx_thread, RT_NULL, 1024, 25, 10);
        if (thread != RT_NULL) {
            rt_thread_startup(thread);
        } else {
            rt_kprintf("[BDG] create can_rx thread failed!\n");
        }
    }

    return RT_EOK;
}

int x_api_can_init() {
    return x_api_can_open();
}

INIT_COMPONENT_EXPORT(x_api_can_init);

/*==================== AT CMDS =======================*/

static at_result_t at_cansend_setup(const char *args)
{
    int canid;
    char data[32];
    int len, i;
    rt_size_t size;
    struct rt_can_msg msg = {0};

    /* args 的输入标准格式应为 "=1,2"，"=%d,%d" 为自定义参数解析表达式，解析得到结果存入canid 和 data 变量 */
    if ((rt_strlen(args) <= 25) && (at_req_parse_args(args, "=%X#%s", &canid, &data) > 0)) {
        len = rt_strnlen(data, 16);
        /* 数据解析成功，回显数据到 AT Server 串口设备 */
        // at_server_printfln("canid : %X, data : %s (%d)", canid, data, len);
        /* 判断 Hex Data 长度 */
        if (len % 2 != 0) {
            goto format_err;
        }

        len = len / 2;
        /* 待发送的字节数据 */
        for (i=0; i<len; i++) {
            msg.data[i] = (hex2dec(data[i * 2]) << 4) + (hex2dec(data[i * 2 + 1]));
        }

        msg.ide = msg.id <= 0xFFF? RT_CAN_STDID : RT_CAN_EXTID; /* 标准格式 */
        msg.rtr = RT_CAN_DTR;                                   /* 数据帧 */
        msg.len = len;                                          /* 数据长度为 8 */

        /* 发送一帧 CAN 数据 */
        size = rt_device_write(can_dev, 0, &msg, sizeof(msg));
        if (size == 0) {
            rt_kprintf("[BDG] can dev write data failed!\n");
            // at_server_print_result(AT_RESULT_PARSE_FAILE);
            return AT_RESULT_PARSE_FAILE;
        } else {
            /* 数据解析成功，解析参数的个数大于零，返回执行成功 */
            // at_server_print_result(AT_RESULT_OK);
            return AT_RESULT_OK;
        }
    }

    return AT_RESULT_PARSE_FAILE;

format_err:
    at_server_print_result(AT_RESULT_PARSE_FAILE);
    return 0;
}

static at_result_t at_cansend_exec(void)
{
    at_server_printfln("Start Auto Send!");

    return 0;
}

static at_result_t at_cansend_query(void)
{
    struct rt_can_device *can;

    /* 查询 CAN SEND 的状态 */
    if (!can_dev) {
        at_server_printfln("+CANSEND:0,0");
        return AT_RESULT_FAILE;
    }

    can = (struct rt_can_device *)can_dev;
    at_server_printfln("+CANSEND:%d,%d", can_dev?1:0, can->config.baud_rate);

    return AT_RESULT_OK;
}

/* 导出到 at 命令列表 */
AT_CMD_EXPORT("AT+CANSEND", "=<cmd>", NULL, at_cansend_query, at_cansend_setup, at_cansend_exec);
