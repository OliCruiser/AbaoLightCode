#ifndef __OLED_H
#define __OLED_H

// 初始化OLED显示屏函数
void OLED_Init(void);

// 清空OLED显示屏函数
void OLED_Clear(void);

// 在指定位置显示字符函数
// Line: 行号，范围0-7
// Column: 列号，范围0-127
// Char: 要显示的字符
void OLED_ShowChar(uint8_t Line, uint8_t Column, char Char);

// 在指定位置显示字符串函数
// Line: 行号，范围0-7
// Column: 列号，范围0-127
// String: 要显示的字符串指针
void OLED_ShowString(uint8_t Line, uint8_t Column, char *String);

// 在指定位置显示无符号整数函数
// Line: 行号，范围0-7
// Column: 列号，范围0-127
// Number: 要显示的无符号整数
// Length: 显示的数字个数，例如Length=3表示显示3位数
void OLED_ShowNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);

// 在指定位置显示有符号整数函数
// Line: 行号，范围0-7
// Column: 列号，范围0-127
// Number: 要显示的有符号整数
// Length: 显示的数字个数，例如Length=3表示显示3位数
void OLED_ShowSignedNum(uint8_t Line, uint8_t Column, int32_t Number, uint8_t Length);

// 在指定位置显示十六进制数函数
// Line: 行号，范围0-7
// Column: 列号，范围0-127
// Number: 要显示的十六进制数
// Length: 显示的数字个数，例如Length=4表示显示4位十六进制数
void OLED_ShowHexNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);

// 在指定位置显示二进制数函数
// Line: 行号，范围0-7
// Column: 列号，范围0-127
// Number: 要显示的二进制数
// Length: 显示的数字个数，例如Length=8表示显示8位二进制数
void OLED_ShowBinNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);

#endif
