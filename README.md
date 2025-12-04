# BluSense-3  
Smart Bluetooth-Controlled Multi-Sensor System (STM32 + HC-05 + Ultrasonic + DHT11 + PWM LED)

BluSense-3 is an embedded IoT-style project built on the **STM32F103 Nucleo-F103RB** board.  
It integrates **Bluetooth communication**, **ultrasonic distance measurement**,  
**temperature + humidity sensing (DHT11)**, and **PWM LED control**.

You can control and query the system wirelessly using any Bluetooth terminal app.

---

## ✨ Features

- **HC-05 Bluetooth control**
- **Ultrasonic (HC-SR04) distance measurement**
- **DHT11 temperature & humidity monitoring**
- **PWM LED brightness control**
- **Command-based interface**
- **Non-blocking UART command parser**
- **DWT-based microsecond timing**
- **TIM2 Input Capture for precise distance measurement**
- **Modular drivers (separate .c / .h files)**

---

## 🛠️ Hardware Used

- **Nucleo-F103RB** development board  
- **HC-05 Bluetooth module**  
- **HC-SR04 ultrasonic sensor**  
- **DHT11 (3-pin module)**  
- **LED (with current limiting resistor)**  
- Breadboard + jumper wires  

---

## 📡 Pin Connections

### **HC-05 Bluetooth**
| HC-05 Pin | STM32 Pin |
|----------|-----------|
| VCC | 5V |
| GND | GND |
| TX | PA10 (USART1_RX) |
| RX | PA9  (USART1_TX) |

---

### **Ultrasonic Sensor (HC-SR04)**  
| Ultrasonic Pin | STM32 Pin | Notes |
|----------------|------------|-------|
| VCC | 5V |
| GND | GND |
| TRIG | **PB1** | GPIO Output |
| ECHO | **PA0** | TIM2_CH1 (Input Capture) <br> ⚠️ **Use a voltage divider!** HC-SR04 echo is 5V. |

**Voltage Divider for Echo (5V → 3.3V):**  

Echo → 10k → PA0
PA0 → 20k → GND


---

### **DHT11 (3-pin module)**  
| DHT11 Pin | STM32 Pin | Notes |
|-----------|------------|-------|
| VCC | **3.3V** |
| GND | GND |
| DATA | **PA1** | Code switches between input/output |

---

### **LED (PWM)**
| LED Pin | STM32 Pin | Notes |
|---------|------------|-------|
| + | **PA6** (TIM3_CH1 PWM) |
| – | GND |

---

## ⚙️ CubeMX Configuration

### **Clock Setup (72 MHz)**  
- HSE: ON  
- HSE Prediv: **/1**  
- PLL Source: HSE  
- PLL MUL: **×9** → 72 MHz  
- APB1 Prescaler: /2 (36 MHz)  
- APB2 Prescaler: /1 (72 MHz)  
- Flash Latency: 2  

---

### **USART1 (Bluetooth)**
- Mode: Asynchronous  
- Baud: **9600**  
- Interrupt enabled  

---

### **TIM3 (PWM - LED)**
- Channel 1: PWM Generation  
- Prescaler: **71**  
- Period: **999**  
- PWM Frequency: **1 kHz**  

---

### **TIM2 (Input Capture - Ultrasonic)**
- Channel 1: Input Capture  
- Polarity: Rising edge  
- Prescaler: **71**  
- Counter frequency: **1 MHz (1 µs resolution)**  
- Interrupt enabled  

---

### **GPIO**
| Pin | Mode |
|-----|------|
| PA0 | AF Input (TIM2_CH1 Echo) |
| PA1 | GPIO Output (DHT11 Data) |
| PB1 | GPIO Output (Ultrasonic Trigger) |
| PA6 | AF_PP (TIM3_CH1 PWM) |
| PA9 | AF_PP (USART1_TX) |
| PA10 | Input (USART1_RX) |

---

## 📱 Bluetooth Commands

### Sensor Queries:
temp?
humidity?
distance?

### LED Control:
led on
led off
led brightness X (0–100)

Examples:
led brightness 50
distance?
temp?

---

## 🧪 How Distance is Measured

- TRIG pin sends a **10 µs** pulse  
- ECHO is captured using **TIM2 Input Capture**  
- Time difference (µs) → converted to distance:

distance_cm = (tim_diff_us * 0.0343) / 2

---

## 🌡️ DHT11 Measurement

Handled using accurate DWT microsecond timing and a non-blocking safe driver.

---

## 🚀 How to Flash / Run

1. Connect sensors and HC-05  
2. Open project in STM32CubeIDE  
3. Build → Run  
4. Pair Bluetooth device:  
   - Name: **HC-05**  
   - PIN: **1234**  
5. Open any Bluetooth Terminal (Serial Bluetooth Terminal recommended)  
6. Send commands like:  
temp?
led on
distance?

---

## 📸 Hardware Setup
![Hardware Setup](images/Full_Setup.jpg)

---


## 📝 License
This project is licensed under the **MIT License** — feel free to use it in your own projects.

---

## 💬 Author
**Nithin Reddy**  
Adaptive Embedded Systems Developer  
Hyderabad, India  

---