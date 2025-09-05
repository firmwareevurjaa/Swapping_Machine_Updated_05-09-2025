################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/CANSPI.c \
../Core/Src/Kiosk_CAN.c \
../Core/Src/Kiosk_GPIO.c \
../Core/Src/Kiosk_HTTP.c \
../Core/Src/Kiosk_JSON.c \
../Core/Src/Kiosk_MODEM.c \
../Core/Src/Kiosk_Process.c \
../Core/Src/Kiosk_RFID.c \
../Core/Src/Kiosk_Swap.c \
../Core/Src/Kiosk_TempI2C.c \
../Core/Src/Kiosk_UART.c \
../Core/Src/Kiosk_WS2812.c \
../Core/Src/MCP2515.c \
../Core/Src/adc.c \
../Core/Src/can.c \
../Core/Src/dma.c \
../Core/Src/gpio.c \
../Core/Src/i2c.c \
../Core/Src/iwdg.c \
../Core/Src/main.c \
../Core/Src/spi.c \
../Core/Src/stm32f4xx_hal_msp.c \
../Core/Src/stm32f4xx_it.c \
../Core/Src/syscalls.c \
../Core/Src/sysmem.c \
../Core/Src/system_stm32f4xx.c \
../Core/Src/tim.c \
../Core/Src/usart.c 

OBJS += \
./Core/Src/CANSPI.o \
./Core/Src/Kiosk_CAN.o \
./Core/Src/Kiosk_GPIO.o \
./Core/Src/Kiosk_HTTP.o \
./Core/Src/Kiosk_JSON.o \
./Core/Src/Kiosk_MODEM.o \
./Core/Src/Kiosk_Process.o \
./Core/Src/Kiosk_RFID.o \
./Core/Src/Kiosk_Swap.o \
./Core/Src/Kiosk_TempI2C.o \
./Core/Src/Kiosk_UART.o \
./Core/Src/Kiosk_WS2812.o \
./Core/Src/MCP2515.o \
./Core/Src/adc.o \
./Core/Src/can.o \
./Core/Src/dma.o \
./Core/Src/gpio.o \
./Core/Src/i2c.o \
./Core/Src/iwdg.o \
./Core/Src/main.o \
./Core/Src/spi.o \
./Core/Src/stm32f4xx_hal_msp.o \
./Core/Src/stm32f4xx_it.o \
./Core/Src/syscalls.o \
./Core/Src/sysmem.o \
./Core/Src/system_stm32f4xx.o \
./Core/Src/tim.o \
./Core/Src/usart.o 

C_DEPS += \
./Core/Src/CANSPI.d \
./Core/Src/Kiosk_CAN.d \
./Core/Src/Kiosk_GPIO.d \
./Core/Src/Kiosk_HTTP.d \
./Core/Src/Kiosk_JSON.d \
./Core/Src/Kiosk_MODEM.d \
./Core/Src/Kiosk_Process.d \
./Core/Src/Kiosk_RFID.d \
./Core/Src/Kiosk_Swap.d \
./Core/Src/Kiosk_TempI2C.d \
./Core/Src/Kiosk_UART.d \
./Core/Src/Kiosk_WS2812.d \
./Core/Src/MCP2515.d \
./Core/Src/adc.d \
./Core/Src/can.d \
./Core/Src/dma.d \
./Core/Src/gpio.d \
./Core/Src/i2c.d \
./Core/Src/iwdg.d \
./Core/Src/main.d \
./Core/Src/spi.d \
./Core/Src/stm32f4xx_hal_msp.d \
./Core/Src/stm32f4xx_it.d \
./Core/Src/syscalls.d \
./Core/Src/sysmem.d \
./Core/Src/system_stm32f4xx.d \
./Core/Src/tim.d \
./Core/Src/usart.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/%.o Core/Src/%.su Core/Src/%.cyclo: ../Core/Src/%.c Core/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F407xx -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src

clean-Core-2f-Src:
	-$(RM) ./Core/Src/CANSPI.cyclo ./Core/Src/CANSPI.d ./Core/Src/CANSPI.o ./Core/Src/CANSPI.su ./Core/Src/Kiosk_CAN.cyclo ./Core/Src/Kiosk_CAN.d ./Core/Src/Kiosk_CAN.o ./Core/Src/Kiosk_CAN.su ./Core/Src/Kiosk_GPIO.cyclo ./Core/Src/Kiosk_GPIO.d ./Core/Src/Kiosk_GPIO.o ./Core/Src/Kiosk_GPIO.su ./Core/Src/Kiosk_HTTP.cyclo ./Core/Src/Kiosk_HTTP.d ./Core/Src/Kiosk_HTTP.o ./Core/Src/Kiosk_HTTP.su ./Core/Src/Kiosk_JSON.cyclo ./Core/Src/Kiosk_JSON.d ./Core/Src/Kiosk_JSON.o ./Core/Src/Kiosk_JSON.su ./Core/Src/Kiosk_MODEM.cyclo ./Core/Src/Kiosk_MODEM.d ./Core/Src/Kiosk_MODEM.o ./Core/Src/Kiosk_MODEM.su ./Core/Src/Kiosk_Process.cyclo ./Core/Src/Kiosk_Process.d ./Core/Src/Kiosk_Process.o ./Core/Src/Kiosk_Process.su ./Core/Src/Kiosk_RFID.cyclo ./Core/Src/Kiosk_RFID.d ./Core/Src/Kiosk_RFID.o ./Core/Src/Kiosk_RFID.su ./Core/Src/Kiosk_Swap.cyclo ./Core/Src/Kiosk_Swap.d ./Core/Src/Kiosk_Swap.o ./Core/Src/Kiosk_Swap.su ./Core/Src/Kiosk_TempI2C.cyclo ./Core/Src/Kiosk_TempI2C.d ./Core/Src/Kiosk_TempI2C.o ./Core/Src/Kiosk_TempI2C.su ./Core/Src/Kiosk_UART.cyclo ./Core/Src/Kiosk_UART.d ./Core/Src/Kiosk_UART.o ./Core/Src/Kiosk_UART.su ./Core/Src/Kiosk_WS2812.cyclo ./Core/Src/Kiosk_WS2812.d ./Core/Src/Kiosk_WS2812.o ./Core/Src/Kiosk_WS2812.su ./Core/Src/MCP2515.cyclo ./Core/Src/MCP2515.d ./Core/Src/MCP2515.o ./Core/Src/MCP2515.su ./Core/Src/adc.cyclo ./Core/Src/adc.d ./Core/Src/adc.o ./Core/Src/adc.su ./Core/Src/can.cyclo ./Core/Src/can.d ./Core/Src/can.o ./Core/Src/can.su ./Core/Src/dma.cyclo ./Core/Src/dma.d ./Core/Src/dma.o ./Core/Src/dma.su ./Core/Src/gpio.cyclo ./Core/Src/gpio.d ./Core/Src/gpio.o ./Core/Src/gpio.su ./Core/Src/i2c.cyclo ./Core/Src/i2c.d ./Core/Src/i2c.o ./Core/Src/i2c.su ./Core/Src/iwdg.cyclo ./Core/Src/iwdg.d ./Core/Src/iwdg.o ./Core/Src/iwdg.su ./Core/Src/main.cyclo ./Core/Src/main.d ./Core/Src/main.o ./Core/Src/main.su ./Core/Src/spi.cyclo ./Core/Src/spi.d ./Core/Src/spi.o ./Core/Src/spi.su ./Core/Src/stm32f4xx_hal_msp.cyclo ./Core/Src/stm32f4xx_hal_msp.d ./Core/Src/stm32f4xx_hal_msp.o ./Core/Src/stm32f4xx_hal_msp.su ./Core/Src/stm32f4xx_it.cyclo ./Core/Src/stm32f4xx_it.d ./Core/Src/stm32f4xx_it.o ./Core/Src/stm32f4xx_it.su ./Core/Src/syscalls.cyclo ./Core/Src/syscalls.d ./Core/Src/syscalls.o ./Core/Src/syscalls.su ./Core/Src/sysmem.cyclo ./Core/Src/sysmem.d ./Core/Src/sysmem.o ./Core/Src/sysmem.su ./Core/Src/system_stm32f4xx.cyclo ./Core/Src/system_stm32f4xx.d ./Core/Src/system_stm32f4xx.o ./Core/Src/system_stm32f4xx.su ./Core/Src/tim.cyclo ./Core/Src/tim.d ./Core/Src/tim.o ./Core/Src/tim.su ./Core/Src/usart.cyclo ./Core/Src/usart.d ./Core/Src/usart.o ./Core/Src/usart.su

.PHONY: clean-Core-2f-Src

