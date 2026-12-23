/**
 * @file syscalls.c
 * @author bit-dots
 * @version 0.1
 * @date 2025-01-01
 * @brief newlib 系统调用桩（retarget）
 *
 * 去除 --specs=nosys.specs 后，newlib 引用的系统调用需在此统一补齐，
 * 以彻底消除 libnosys 桩函数产生的链接警告，并避免未定义引用。
 *
 * _write 已由设备驱动层 drivers/src/drv_uart.c 实现（printf 重定向到串口），
 * 其余系统调用在本文件提供默认行为 / 空实现。
 */


#include <errno.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>


/**
 * @brief 关闭文件
 * @param file: 文件描述符（未使用）
 * @return -1（本工程无文件系统支持）
 */
int _close(int file)
{
    (void)file;
    return -1;
}

/**
 * @brief 获取文件状态
 * @param file: 文件描述符（未使用）
 * @param st: 状态结构体指针
 * @return 0
 * @note 将 fd 统一视为字符设备（S_IFCHR），满足 stdio 初始化需求
 */
int _fstat(int file, struct stat *st)
{
    (void)file;
    st->st_mode = S_IFCHR;
    return 0;
}

/**
 * @brief 判断文件描述符是否为终端
 * @param file: 文件描述符
 * @return 1（标准输入/输出/错误），否则 0
 * @note 返回 1 使 stdout 采用行缓冲，printf 遇到 \n 会立即输出
 */
int _isatty(int file)
{
    return (file >= 0 && file <= 2) ? 1 : 0;
}

/**
 * @brief 移动文件读写指针
 * @param file: 文件描述符（未使用）
 * @param ptr: 偏移量（未使用）
 * @param dir: 基准位置（未使用）
 * @return 0
 */
int _lseek(int file, int ptr, int dir)
{
    (void)file;
    (void)ptr;
    (void)dir;
    return 0;
}

/**
 * @brief 读取文件（标准输入）
 * @param file: 文件描述符（未使用）
 * @param ptr: 读入缓冲区（未使用）
 * @param len: 期望读取字节数（未使用）
 * @return 0（本工程无输入源）
 */
int _read(int file, char *ptr, int len)
{
    (void)file;
    (void)ptr;
    (void)len;
    return 0;
}

/**
 * @brief 扩展进程堆空间
 * @param incr: 期望增加的字节数（未使用）
 * @return (caddr_t)-1（newlib malloc 不可用）
 * @note 本工程使用 FreeRTOS heap_4，请使用 pvPortMalloc 分配内存
 */
caddr_t _sbrk(int incr)
{
    (void)incr;
    errno = ENOMEM;
    return (caddr_t)-1;
}

/**
 * @brief 获取进程 ID
 * @return 1
 */
int _getpid(void)
{
    return 1;
}

/**
 * @brief 向进程发送信号
 * @param pid: 进程 ID（未使用）
 * @param sig: 信号（未使用）
 * @return -1
 */
int _kill(int pid, int sig)
{
    (void)pid;
    (void)sig;
    errno = EINVAL;
    return -1;
}

/**
 * @brief 打开文件
 * @param name: 文件名（未使用）
 * @param flags: 打开标志（未使用）
 * @param mode: 权限（未使用）
 * @return -1（本工程无文件系统支持）
 */
int _open(const char *name, int flags, int mode)
{
    (void)name;
    (void)flags;
    (void)mode;
    return -1;
}

/**
 * @brief 进程退出
 * @param status: 退出状态（未使用）
 * @note 裸机程序无正常退出路径，触发断点并进入死循环
 */
void _exit(int status)
{
    (void)status;
    for (;;)
    {
        __asm volatile("bkpt #0");
    }
}