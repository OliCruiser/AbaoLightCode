#include "Max7219.h"
#include "disp_data.h"

// #define DIN1_Pin GPIO_PIN_4
// #define DIN1_GPIO_Port GPIOA
// #define CS1_Pin GPIO_PIN_5
// #define CS1_GPIO_Port GPIOA
// #define CLK1_Pin GPIO_PIN_6
// #define CLK1_GPIO_Port GPIOA

// uint8_t disp1_1_num = sizeof(disp1_1) / sizeof(disp1_1[0]);
// uint8_t disp1_2_num = sizeof(disp1_2) / sizeof(disp1_2[0]);
/**
 * 向MAX7219(U3)写入字节
 * @param data
 */
void Max7219_1_WriteByte(uint8_t data)
{
    HAL_GPIO_WritePin(CS1_GPIO_Port, CS1_Pin, GPIO_PIN_RESET);
    for (int i = 8; i >= 1; i--)
    {
        HAL_GPIO_WritePin(CLK1_GPIO_Port, CLK1_Pin, GPIO_PIN_RESET);
        if (data & 0x80)
        {
            HAL_GPIO_WritePin(DIN1_GPIO_Port, DIN1_Pin, GPIO_PIN_SET);
        }
        else
        {
            HAL_GPIO_WritePin(DIN1_GPIO_Port, DIN1_Pin, GPIO_PIN_RESET);
        }
        data = data << 1;
        HAL_GPIO_WritePin(CLK1_GPIO_Port, CLK1_Pin, GPIO_PIN_SET);
    }
}
void Max7219_2_WriteByte(uint8_t data)
{
    HAL_GPIO_WritePin(CS2_GPIO_Port, CS2_Pin, GPIO_PIN_RESET);
    for (int i = 8; i >= 1; i--)
    {
        HAL_GPIO_WritePin(CLK2_GPIO_Port, CLK2_Pin, GPIO_PIN_RESET);
        if (data & 0x80)
        {
            HAL_GPIO_WritePin(DIN2_GPIO_Port, DIN2_Pin, GPIO_PIN_SET);
        }
        else
        {
            HAL_GPIO_WritePin(DIN2_GPIO_Port, DIN2_Pin, GPIO_PIN_RESET);
        }
        data = data << 1;
        HAL_GPIO_WritePin(CLK2_GPIO_Port, CLK2_Pin, GPIO_PIN_SET);
    }
}
/**
 * 向MAX7219写入数据
 * @param address 地址
 * @param data 数据
 */
void Max7219_1_WriteData(uint8_t address, uint8_t data)
{
    HAL_GPIO_WritePin(CS1_GPIO_Port, CS1_Pin, GPIO_PIN_RESET);
    Max7219_1_WriteByte(address);
    Max7219_1_WriteByte(data);
    HAL_GPIO_WritePin(CS1_GPIO_Port, CS1_Pin, GPIO_PIN_SET);
}
void Max7219_2_WriteData(uint8_t address, uint8_t data)
{
    HAL_GPIO_WritePin(CS2_GPIO_Port, CS2_Pin, GPIO_PIN_RESET);
    Max7219_2_WriteByte(address);
    Max7219_2_WriteByte(data);
    HAL_GPIO_WritePin(CS2_GPIO_Port, CS2_Pin, GPIO_PIN_SET);
}

/**MAX7219初始化
 *
 */
void Max7219_Init(void)
{
    Max7219_1_WriteData(0x09, 0x00); // 译码方式：BCD码
    Max7219_1_WriteData(0x0a, 0x03); // 亮度
    Max7219_1_WriteData(0x0b, 0x07); // 扫描界限；8个数码管显示
    Max7219_1_WriteData(0x0c, 0x01); // 掉电模式：0，普通模式：1
    Max7219_1_WriteData(0x0f, 0x00); // 显示测试：1；测试结束，正常显示：0

    Max7219_2_WriteData(0x09, 0x00); // 译码方式：BCD码
    Max7219_2_WriteData(0x0a, 0x03); // 亮度
    Max7219_2_WriteData(0x0b, 0x07); // 扫描界限；8个数码管显示
    Max7219_2_WriteData(0x0c, 0x01); // 掉电模式：0，普通模式：1
    Max7219_2_WriteData(0x0f, 0x00); // 显示测试：1；测试结束，正常显示：0
}

void Max7219_Display(unsigned int mode, unsigned int i)
{
    for (int j = 1; j <= 8; j++)
    {
        if (mode == 1)
        {
            Max7219_1_WriteData(j, disp1_1[i][j - 1]);
            Max7219_2_WriteData(j, disp1_2[i][j - 1]);
        }
    }
}
 unsigned int Max7219_DisplayCount(unsigned int mode)
{
     if (mode == 1)
     {
         return ((disp1_1_num > disp1_2_num) ? disp1_2_num : disp1_1_num);
     }
		return 0;
 }

void Max7219_Digit(uint8_t ID, uint8_t column, uint8_t data)
{
    if (ID == 1)
        Max7219_1_WriteData(column + 1, data);
    if (ID == 2)
        Max7219_2_WriteData(column + 1, data);
}

