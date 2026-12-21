#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>

/**
 * @brief  通过联合体判断当前平台是大端还是小端
 * @param  argc 命令行参数个数（本例未使用）
 * @param  argv 命令行参数数组（本例未使用）
 * @return 0 表示程序正常结束
 */
int main(int argc, char **argv)
{
    union {   // 联合体每一个成员共用一个内存
        uint16_t hw16;   // 半字16位长
        uint8_t b8[2];   // 8字节长
    } un;
    // 低字节 0x02 存放在低地址则为小端，反之为大端；联合体让同一内存有两种视图
    un.hw16 = 0x0102;
    if(un.b8[0] == 1 && un.b8[1] == 2) {
        printf("大端模式\n");
    }  else if (un.b8[0] == 2 && un.b8[1] == 1) {
        printf("小端模式\n");
    }  else {
        printf("未知\n");
    }  
    return 0;
}

