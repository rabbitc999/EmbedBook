#include <stdio.h>
#include <stdint.h>

/**
 * @brief  按从高位到低位的顺序打印整数的二进制位，每 4 位插入一个空格
 * @param  bin 待显示的无符号整数
 * @param  Length 需要显示的二进制位数
 * @return 无返回值
 */
void ShowBin(uint64_t bin, uint8_t Length) {
	uint8_t showIndex;
    uint64_t high = 1ULL << (Length - 1);
	for (showIndex = 1; showIndex <= Length; showIndex++) {
		if ((bin & high) != 0) {
			putchar('1');
		} else {
			putchar('0');
		}
		// 左移让下一位进入最高位；每 4 位分组便于对照 16 进制
		bin = bin << 1;
		if (showIndex % 4 == 0) {
			putchar(' ');
		}
	}
}

/**
 * @brief  按 IEEE754 单精度格式拆分并打印符号位、阶码和尾数字段
 * @param  x 待观察的单精度浮点数
 * @return 无返回值
 * @note   联合体让同一内存既可看作 float，也可按位域拆成 S/E/M 三段
 */
void ShowFloatIEEE754(float x) {
    union {
        float Number;
        struct {
            uint32_t M : 23;
            uint32_t E : 8;
            uint32_t S : 1;
        } Pack;
    } Current = { .Number =x };
    
    printf("S="); ShowBin(Current.Pack.S, 1);
    printf(", E="); ShowBin(Current.Pack.E, 8);
    printf(", M=1."); ShowBin(Current.Pack.M, 23);
    putchar('\n');
}

/**
 * @brief  按 IEEE754 双精度格式拆分并打印符号位、阶码和尾数字段
 * @param  x 待观察的双精度浮点数
 * @return 无返回值
 */
void ShowDoubleIEEE754(double x) {
    union {
        double Number;
        struct {
            uint64_t M : 52;
            uint64_t E : 11;
            uint64_t S : 1;
        } Pack;
    } Current = { .Number =x };
    
    printf("S="); ShowBin(Current.Pack.S, 1);
    printf(", E="); ShowBin(Current.Pack.E, 11);
    printf(", M=1."); ShowBin(Current.Pack.M, 52);
    putchar('\n');
}

/**
 * @brief  展示 0.1 + 0.2 与 0.3 的 IEEE754 位模式差异
 * @param  argc 命令行参数个数（本例未使用）
 * @param  argv 命令行参数数组（本例未使用）
 * @return 0 表示程序正常结束
 */
int main(int argc, char **argv) {
    // 二进制浮点数无法精确表示 0.1/0.2，位模式差异解释相加后不相等的现象
    double a = 0.1, b = 0.2, c = 0.3;
    printf("A=%.2f   IEEE754: ", a); ShowDoubleIEEE754(a);
    printf("B=%.2f   IEEE754: ", b); ShowDoubleIEEE754(b);
    printf("C=%.2f   IEEE754: ", c); ShowDoubleIEEE754(c);
    printf("A+B=%.2f IEEE754: ", a + b); ShowDoubleIEEE754(a + b);
	return 0;
}

