#include "oled.h"

// font.c中的字模/图片数组已通过oled.h中的extern声明

/*******************OLED 屏发送 1byte 数据**************
**形参：u8 data,-- 数据
** u8 cmd -- 0 写命令，1 写数据
******************************************************/

void OLED_SPI_ReadWriteOneByte(uint8_t data,uint8_t cmd)
{
    uint8_t i;
    if(cmd) OLED_DC(1);
    else    OLED_DC(0);
    
    OLED_CS(0);  // 片选拉低，选中OLED
    OLED_SCK(0);
    for(i=0;i<8;i++)
    {
        OLED_SCK(0);
        if(data & 0x80) OLED_MOSI(1);
        else            OLED_MOSI(0);
        OLED_SCK(1);
        data <<= 1;
    }
    OLED_CS(1);
    OLED_SCK(0);
}



/**
 * @brief  设置OLED显示坐标
 * @param  x: 列地址 0~127
 * @param  y: 页地址 0~7（每页8行像素）
 */
void OLED_SetPos(uint8_t x, uint8_t y)
{
    OLED_SPI_ReadWriteOneByte(0xB0 + y, OLED_CMD);        // 设置页地址
    OLED_SPI_ReadWriteOneByte(((x & 0xF0) >> 4) | 0x10, OLED_CMD); // 列地址高4位
    OLED_SPI_ReadWriteOneByte(x & 0x0F, OLED_CMD);        // 列地址低4位
}

/**
 * @brief  OLED全屏清屏
 */
void OLED_Clear(void)
{
    uint8_t page, col;
    for(page = 0; page < 4; page++)  // 遍历4页（32行）
    {
        OLED_SetPos(0, page);
        for(col = 0; col < 128; col++) // 遍历128列
        {
            OLED_SPI_ReadWriteOneByte(0x00, OLED_DAT);
        }
    }
}

/**
 * @brief  显示图片
 * @param  x     : 起始列坐标 0~127
 * @param  y     : 起始页坐标 0~7
 * @param  width : 图片宽度（像素）
 * @param  height: 图片高度（像素）
 * @param  p     : 图片数据指针（行列式、逆向低位在前、阴码）
 */
void OLED_ShowImage(uint8_t x, uint8_t y, uint8_t width, uint8_t height, const uint8_t *p)
{
    uint8_t page, col;
    uint8_t page_num = (height + 7) / 8;  // 计算占几页

    for(page = 0; page < page_num; page++)
    {
        OLED_SetPos(x, y + page);
        for(col = 0; col < width; col++)
        {
            // 行列式：数据按页排列，每页width个字节
            OLED_SPI_ReadWriteOneByte(p[page * width + col], OLED_DAT);
        }
    }
}

/**
 * @brief  显示单个16×16点阵汉字
 * @param  x    : 起始列坐标 0~127
 * @param  y    : 起始页坐标 0~7（汉字高16像素，占2页）
 * @param  index: 字模数组的索引
 */
void OLED_ShowChinese16x16(uint8_t x, uint8_t y, uint8_t index)
{
    uint8_t page, col;

    // 遍历2页（16像素高度 = 2页 × 每页8行）
    for(page = 0; page < 2; page++)
    {
        OLED_SetPos(x, y + page);
        // 遍历当前页的16列
        for(col = 0; col < 16; col++)
        {
            OLED_SPI_ReadWriteOneByte(font_16_16[index][page * 16 + col], OLED_DAT);
        }
    }
}

/**
 * @brief  OLED硬件初始化（SSD1306控制器）
 */
void OLED_Init(void)
{
    // 1. 硬件复位
    OLED_RES(0);
    HAL_Delay(20);
    OLED_RES(1);
    HAL_Delay(20);

    // 2. SSD1306 初始化命令序列
    OLED_SPI_ReadWriteOneByte(0xAE, OLED_CMD);   // 关闭显示
    OLED_SPI_ReadWriteOneByte(0xD5, OLED_CMD);   // 设置时钟分频因子、振荡频率
    OLED_SPI_ReadWriteOneByte(0x80, OLED_CMD);
    OLED_SPI_ReadWriteOneByte(0xA8, OLED_CMD);   // 设置驱动路数
    OLED_SPI_ReadWriteOneByte(0x1F, OLED_CMD);   // 1/32占空比（适配128*32屏幕；64行屏幕改为0x3F）
    OLED_SPI_ReadWriteOneByte(0xD3, OLED_CMD);   // 设置显示偏移
    OLED_SPI_ReadWriteOneByte(0x00, OLED_CMD);
    OLED_SPI_ReadWriteOneByte(0x40, OLED_CMD);   // 设置显示起始行
    OLED_SPI_ReadWriteOneByte(0x8D, OLED_CMD);   // 电荷泵设置
    OLED_SPI_ReadWriteOneByte(0x14, OLED_CMD);   // 开启电荷泵（必须开启，否则屏幕不亮）
    OLED_SPI_ReadWriteOneByte(0x20, OLED_CMD);   // 设置内存寻址模式
    OLED_SPI_ReadWriteOneByte(0x02, OLED_CMD);   // 页地址模式
    OLED_SPI_ReadWriteOneByte(0xA1, OLED_CMD);   // 段重映射：左右正常方向
    OLED_SPI_ReadWriteOneByte(0xC8, OLED_CMD);   // COM扫描方向：上下正常方向
    OLED_SPI_ReadWriteOneByte(0xDA, OLED_CMD);   // 设置COM引脚配置
    OLED_SPI_ReadWriteOneByte(0x02, OLED_CMD);   // 32行屏幕配置；64行屏幕改为0x12
    OLED_SPI_ReadWriteOneByte(0x81, OLED_CMD);   // 对比度设置
    OLED_SPI_ReadWriteOneByte(0xCF, OLED_CMD);
    OLED_SPI_ReadWriteOneByte(0xD9, OLED_CMD);   // 设置预充电周期
    OLED_SPI_ReadWriteOneByte(0xF1, OLED_CMD);
    OLED_SPI_ReadWriteOneByte(0xDB, OLED_CMD);   // 设置VCOMH电压
    OLED_SPI_ReadWriteOneByte(0x30, OLED_CMD);
    OLED_SPI_ReadWriteOneByte(0xA4, OLED_CMD);   // 全局显示跟随GDDRAM
    OLED_SPI_ReadWriteOneByte(0xA6, OLED_CMD);   // 正常显示（非反色）
    OLED_SPI_ReadWriteOneByte(0xAF, OLED_CMD);   // 开启显示

    OLED_Clear(); // 初始化后清屏，避免上电乱码
}

/**
 * @brief  显示单个24×24点阵汉字
 * @param  x    : 起始列坐标 0~127
 * @param  y    : 起始页坐标 0~7（汉字高24像素，占3页）
 * @param  index: 字模数组的索引
 *               0=物  1=联  2=网  3=工  4=程
 */
void OLED_ShowChinese24x24(uint8_t x, uint8_t y, uint8_t index)
{
    uint8_t page, col;
    
    // 遍历3页（24像素高度 = 3页 × 每页8行）
    for(page = 0; page < 3; page++)
    {
        OLED_SetPos(x, y + page);  // 设置当前页的起始列地址
        // 遍历当前页的24列
        for(col = 0; col < 24; col++)
        {
            // 正确二维数组访问：第index个汉字，第page页第col列对应的字节
            uint8_t dat = font_24_24[index][page * 24 + col];
            // 发送数据到OLED
            OLED_SPI_ReadWriteOneByte(dat, OLED_DAT);
        }
    }
}