/*====== 蓝牙控制文件 ========*/
// 使用ESP32 Arduino核心自带的BLE库（兼容ESP32-C3）
#include "BLEDevice.h"
#include "BLEUtils.h"
#include "BLEServer.h"

// 使用与示例相同的UUID（避免冲突）
#define SERVICE_UUID        "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define CHARACTERISTIC_UUID "beb5483e-36e1-4688-b7f5-ea07361b26a8"

// 注意：DisplayStatus 枚举在主文件 sketch_jan18a.ino 中定义
// Arduino 会将所有 .ino 文件合并，所以这里可以直接使用

// 声明外部变量（这些变量在主文件中定义）
extern DisplayStatus currentStatus;  // 当前状态变量（在主文件中定义）
extern int animationFrameIndex;      // 动画帧索引（在主文件中定义）
extern void drawPhysicalLayout();    // 屏幕绘制函数（在主文件中定义）

// 蓝牙回调类 - 基于示例修改
class MyCallbacks: public BLECharacteristicCallbacks {
    void onWrite(BLECharacteristic *pCharacteristic) {
      String value = pCharacteristic->getValue();

      if (value.length() > 0) {
        Serial.println("*********");
        Serial.print("收到蓝牙指令: ");
        Serial.println(value);
        Serial.println("*********");
        
        // 解析并执行指令
        if (value == "MODE1") {
          currentStatus = STATUS_WORKING;
          Serial.println("切换到: 工作中");
          pCharacteristic->setValue("状态已切换: 工作中");
        }
        else if (value == "MODE2") {
          currentStatus = STATUS_ENTERTAINMENT;
          Serial.println("切换到: 娱乐中");
          pCharacteristic->setValue("状态已切换: 娱乐中");
        }
        else if (value == "MODE3") {
          currentStatus = STATUS_SLEEPING;
          Serial.println("切换到: 睡眠中");
          pCharacteristic->setValue("状态已切换: 睡眠中");
        }
        else if (value == "MODE4") {
          currentStatus = STATUS_FREE;
          Serial.println("切换到: 空闲时");
          pCharacteristic->setValue("状态已切换: 空闲时");
        }
        else if (value == "MODE5") {
          currentStatus = STATUS_EMPTY;
          Serial.println("切换到: 无人状态");
          pCharacteristic->setValue("状态已切换: 无人状态");
        }
        else {
          pCharacteristic->setValue("未知指令，请发送: MODE1~MODE5");
        }
        
        // 重置动画帧索引为0（从第一帧开始）
        animationFrameIndex = 0;
        
        // 更新屏幕显示
        drawPhysicalLayout();
      }
    }
};

// 蓝牙初始化函数 - 与示例保持完全一致的结构
void setupBluetooth() {
  Serial.println("正在初始化蓝牙...");
  
  // 与示例相同的初始化方式
  BLEDevice::init("MyRoomStatus");
  BLEServer *pServer = BLEDevice::createServer();

  BLEService *pService = pServer->createService(SERVICE_UUID);

  BLECharacteristic *pCharacteristic = pService->createCharacteristic(
                                         CHARACTERISTIC_UUID,
                                         BLECharacteristic::PROPERTY_READ |
                                         BLECharacteristic::PROPERTY_WRITE
                                       );

  pCharacteristic->setCallbacks(new MyCallbacks());
  pCharacteristic->setValue("门牌状态控制器就绪");
  pService->start();

  BLEAdvertising *pAdvertising = pServer->getAdvertising();
  pAdvertising->start();
  
  Serial.println("蓝牙已启动！设备名: MyRoomStatus");
  Serial.println("可用指令: MODE1(工作中), MODE2(娱乐中), MODE3(睡眠中), MODE4(空闲时), MODE5(无人状态)");
}