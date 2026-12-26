################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/STM32746G-Discovery/stm32746g_discovery.c \
../Drivers/STM32746G-Discovery/stm32746g_discovery_audio.c \
../Drivers/STM32746G-Discovery/stm32746g_discovery_camera.c \
../Drivers/STM32746G-Discovery/stm32746g_discovery_eeprom.c \
../Drivers/STM32746G-Discovery/stm32746g_discovery_lcd.c \
../Drivers/STM32746G-Discovery/stm32746g_discovery_qspi.c \
../Drivers/STM32746G-Discovery/stm32746g_discovery_sd.c \
../Drivers/STM32746G-Discovery/stm32746g_discovery_sdram.c \
../Drivers/STM32746G-Discovery/stm32746g_discovery_ts.c 

OBJS += \
./Drivers/STM32746G-Discovery/stm32746g_discovery.o \
./Drivers/STM32746G-Discovery/stm32746g_discovery_audio.o \
./Drivers/STM32746G-Discovery/stm32746g_discovery_camera.o \
./Drivers/STM32746G-Discovery/stm32746g_discovery_eeprom.o \
./Drivers/STM32746G-Discovery/stm32746g_discovery_lcd.o \
./Drivers/STM32746G-Discovery/stm32746g_discovery_qspi.o \
./Drivers/STM32746G-Discovery/stm32746g_discovery_sd.o \
./Drivers/STM32746G-Discovery/stm32746g_discovery_sdram.o \
./Drivers/STM32746G-Discovery/stm32746g_discovery_ts.o 

C_DEPS += \
./Drivers/STM32746G-Discovery/stm32746g_discovery.d \
./Drivers/STM32746G-Discovery/stm32746g_discovery_audio.d \
./Drivers/STM32746G-Discovery/stm32746g_discovery_camera.d \
./Drivers/STM32746G-Discovery/stm32746g_discovery_eeprom.d \
./Drivers/STM32746G-Discovery/stm32746g_discovery_lcd.d \
./Drivers/STM32746G-Discovery/stm32746g_discovery_qspi.d \
./Drivers/STM32746G-Discovery/stm32746g_discovery_sd.d \
./Drivers/STM32746G-Discovery/stm32746g_discovery_sdram.d \
./Drivers/STM32746G-Discovery/stm32746g_discovery_ts.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/STM32746G-Discovery/%.o Drivers/STM32746G-Discovery/%.su Drivers/STM32746G-Discovery/%.cyclo: ../Drivers/STM32746G-Discovery/%.c Drivers/STM32746G-Discovery/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F746xx -c -I../Core/Inc -I../Drivers/STM32F7xx_HAL_Driver/Inc -I../Drivers/STM32F7xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F7xx/Include -I../Drivers/CMSIS/Include -I../USB_DEVICE/App -I../USB_DEVICE/Target -I../Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I../Middlewares/ST/STM32_USB_Device_Library/Class/HID/Inc -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-STM32746G-2d-Discovery

clean-Drivers-2f-STM32746G-2d-Discovery:
	-$(RM) ./Drivers/STM32746G-Discovery/stm32746g_discovery.cyclo ./Drivers/STM32746G-Discovery/stm32746g_discovery.d ./Drivers/STM32746G-Discovery/stm32746g_discovery.o ./Drivers/STM32746G-Discovery/stm32746g_discovery.su ./Drivers/STM32746G-Discovery/stm32746g_discovery_audio.cyclo ./Drivers/STM32746G-Discovery/stm32746g_discovery_audio.d ./Drivers/STM32746G-Discovery/stm32746g_discovery_audio.o ./Drivers/STM32746G-Discovery/stm32746g_discovery_audio.su ./Drivers/STM32746G-Discovery/stm32746g_discovery_camera.cyclo ./Drivers/STM32746G-Discovery/stm32746g_discovery_camera.d ./Drivers/STM32746G-Discovery/stm32746g_discovery_camera.o ./Drivers/STM32746G-Discovery/stm32746g_discovery_camera.su ./Drivers/STM32746G-Discovery/stm32746g_discovery_eeprom.cyclo ./Drivers/STM32746G-Discovery/stm32746g_discovery_eeprom.d ./Drivers/STM32746G-Discovery/stm32746g_discovery_eeprom.o ./Drivers/STM32746G-Discovery/stm32746g_discovery_eeprom.su ./Drivers/STM32746G-Discovery/stm32746g_discovery_lcd.cyclo ./Drivers/STM32746G-Discovery/stm32746g_discovery_lcd.d ./Drivers/STM32746G-Discovery/stm32746g_discovery_lcd.o ./Drivers/STM32746G-Discovery/stm32746g_discovery_lcd.su ./Drivers/STM32746G-Discovery/stm32746g_discovery_qspi.cyclo ./Drivers/STM32746G-Discovery/stm32746g_discovery_qspi.d ./Drivers/STM32746G-Discovery/stm32746g_discovery_qspi.o ./Drivers/STM32746G-Discovery/stm32746g_discovery_qspi.su ./Drivers/STM32746G-Discovery/stm32746g_discovery_sd.cyclo ./Drivers/STM32746G-Discovery/stm32746g_discovery_sd.d ./Drivers/STM32746G-Discovery/stm32746g_discovery_sd.o ./Drivers/STM32746G-Discovery/stm32746g_discovery_sd.su ./Drivers/STM32746G-Discovery/stm32746g_discovery_sdram.cyclo ./Drivers/STM32746G-Discovery/stm32746g_discovery_sdram.d ./Drivers/STM32746G-Discovery/stm32746g_discovery_sdram.o ./Drivers/STM32746G-Discovery/stm32746g_discovery_sdram.su ./Drivers/STM32746G-Discovery/stm32746g_discovery_ts.cyclo ./Drivers/STM32746G-Discovery/stm32746g_discovery_ts.d ./Drivers/STM32746G-Discovery/stm32746g_discovery_ts.o ./Drivers/STM32746G-Discovery/stm32746g_discovery_ts.su

.PHONY: clean-Drivers-2f-STM32746G-2d-Discovery

