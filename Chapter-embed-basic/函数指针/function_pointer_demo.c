#include <stdio.h>

/**
 * @brief  返回两个整数中的较大值
 * @param  a 第一个整数
 * @param  b 第二个整数
 * @return 两者中较大的那个整数
 */
int max(int a, int b) {
    return a > b ? a : b; 
}

/**
 * @brief  返回两个整数中的较小值
 * @param  a 第一个整数
 * @param  b 第二个整数
 * @return 两者中较小的那个整数
 */
int min(int a, int b) {
    return a < b ? a : b;
 }

/**
 * @brief 函数指针类型：指向“接收两个 int、返回 int”的函数
 * @note  用统一的类型别名声明回调，便于把不同实现（max/min）作为同一接口传递
 */
typedef int (*Callback)(int a, int b);

/**
 * @brief  演示直接调用与通过函数指针间接调用的区别
 * @param  无
 * @return 0 表示程序正常结束
 */
int main(void) {
    int a = 10, b = 11;

    // 通过具体函数调用
    printf("max(a, b) = %d\n", max(a, b));
    printf("min(a, b) = %d\n", min(a, b));
    
    Callback p;
    
    // 通过函数指针调用函数：同一个变量可指向不同实现，实现运行时多态
    p = &max;
    printf("p(a, b) = %d\n", p(a, b));
    // 函数名本身即地址，取址符 & 可省略
    p = min;
    printf("p(a, b) = %d\n", p(a, b));
    
    return 0;
}
