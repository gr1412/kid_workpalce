#include "xl9555.h"
#include <string.h>

// 定义存储输入值的数组
u8 input_values[8][2]; // 8个芯片，每个芯片2个端口

// 初始化所有XL9555芯片为输入模式
HAL_StatusTypeDef XL9555_Init(I2C_HandleTypeDef* hi2c)
{
    uint8_t config_data[2] = {0xFF, 0xFF}; // 配置为输入模式
    HAL_StatusTypeDef status;

    // 初始化第一个XL9555芯片
    status = HAL_I2C_Mem_Write(hi2c, XL9555_I2C_ADDR_0, XL9555_CFG_PORT0, I2C_MEMADD_SIZE_8BIT, config_data, sizeof(config_data), 1000);
    if (status != HAL_OK) return status;

    // 初始化第二个XL9555芯片
    status = HAL_I2C_Mem_Write(hi2c, XL9555_I2C_ADDR_1, XL9555_CFG_PORT0, I2C_MEMADD_SIZE_8BIT, config_data, sizeof(config_data), 1000);
    if (status != HAL_OK) return status;

    // 初始化第三个XL9555芯片
    status = HAL_I2C_Mem_Write(hi2c, XL9555_I2C_ADDR_2, XL9555_CFG_PORT0, I2C_MEMADD_SIZE_8BIT, config_data, sizeof(config_data), 1000);
    if (status != HAL_OK) return status;

    // 初始化第四个XL9555芯片
    status = HAL_I2C_Mem_Write(hi2c, XL9555_I2C_ADDR_3, XL9555_CFG_PORT0, I2C_MEMADD_SIZE_8BIT, config_data, sizeof(config_data), 1000);
    if (status != HAL_OK) return status;

    // 初始化第五个XL9555芯片
    status = HAL_I2C_Mem_Write(hi2c, XL9555_I2C_ADDR_4, XL9555_CFG_PORT0, I2C_MEMADD_SIZE_8BIT, config_data, sizeof(config_data), 1000);
    if (status != HAL_OK) return status;

    // 初始化第六个XL9555芯片
    status = HAL_I2C_Mem_Write(hi2c, XL9555_I2C_ADDR_5, XL9555_CFG_PORT0, I2C_MEMADD_SIZE_8BIT, config_data, sizeof(config_data), 1000);
    if (status != HAL_OK) return status;

    // 初始化第七个XL9555芯片
    status = HAL_I2C_Mem_Write(hi2c, XL9555_I2C_ADDR_6, XL9555_CFG_PORT0, I2C_MEMADD_SIZE_8BIT, config_data, sizeof(config_data), 1000);
    if (status != HAL_OK) return status;

    // 初始化第八个XL9555芯片
    status = HAL_I2C_Mem_Write(hi2c, XL9555_I2C_ADDR_7, XL9555_CFG_PORT0, I2C_MEMADD_SIZE_8BIT, config_data, sizeof(config_data), 1000);
    if (status != HAL_OK) return status;

    return HAL_OK;
}

// 读取所有XL9555芯片的输入值
HAL_StatusTypeDef XL9555_Read_Input(I2C_HandleTypeDef* hi2c)
{
    uint8_t input_data[2];
    HAL_StatusTypeDef status;

    // 读取第一个XL9555芯片的输入值
    status = HAL_I2C_Mem_Read(hi2c, XL9555_I2C_ADDR_0, XL9555_INPUT_PORT0, I2C_MEMADD_SIZE_8BIT, input_data, sizeof(input_data), 1000);
    if (status != HAL_OK) return status;
    input_values[0][0] = input_data[0];
    input_values[0][1] = input_data[1];

    // 读取第二个XL9555芯片的输入值
    status = HAL_I2C_Mem_Read(hi2c, XL9555_I2C_ADDR_1, XL9555_INPUT_PORT0, I2C_MEMADD_SIZE_8BIT, input_data, sizeof(input_data), 1000);
    if (status != HAL_OK) return status;
    input_values[1][0] = input_data[0];
    input_values[1][1] = input_data[1];

    // 读取第三个XL9555芯片的输入值
    status = HAL_I2C_Mem_Read(hi2c, XL9555_I2C_ADDR_2, XL9555_INPUT_PORT0, I2C_MEMADD_SIZE_8BIT, input_data, sizeof(input_data), 1000);
    if (status != HAL_OK) return status;
    input_values[2][0] = input_data[0];
    input_values[2][1] = input_data[1];

    // 读取第四个XL9555芯片的输入值
    status = HAL_I2C_Mem_Read(hi2c, XL9555_I2C_ADDR_3, XL9555_INPUT_PORT0, I2C_MEMADD_SIZE_8BIT, input_data, sizeof(input_data), 1000);
    if (status != HAL_OK) return status;
    input_values[3][0] = input_data[0];
    input_values[3][1] = input_data[1];

    // 读取第五个XL9555芯片的输入值
    status = HAL_I2C_Mem_Read(hi2c, XL9555_I2C_ADDR_4, XL9555_INPUT_PORT0, I2C_MEMADD_SIZE_8BIT, input_data, sizeof(input_data), 1000);
    if (status != HAL_OK) return status;
    input_values[4][0] = input_data[0];
    input_values[4][1] = input_data[1];

    // 读取第六个XL9555芯片的输入值
    status = HAL_I2C_Mem_Read(hi2c, XL9555_I2C_ADDR_5, XL9555_INPUT_PORT0, I2C_MEMADD_SIZE_8BIT, input_data, sizeof(input_data), 1000);
    if (status != HAL_OK) return status;
    input_values[5][0] = input_data[0];
    input_values[5][1] = input_data[1];

    // 读取第七个XL9555芯片的输入值
    status = HAL_I2C_Mem_Read(hi2c, XL9555_I2C_ADDR_6, XL9555_INPUT_PORT0, I2C_MEMADD_SIZE_8BIT, input_data, sizeof(input_data), 1000);
    if (status != HAL_OK) return status;
    input_values[6][0] = input_data[0];
    input_values[6][1] = input_data[1];

    // 读取第八个XL9555芯片的输入值
    status = HAL_I2C_Mem_Read(hi2c, XL9555_I2C_ADDR_7, XL9555_INPUT_PORT0, I2C_MEMADD_SIZE_8BIT, input_data, sizeof(input_data), 1000);
    if (status != HAL_OK) return status;
    input_values[7][0] = input_data[0];
    input_values[7][1] = input_data[1];

    return HAL_OK;
}
