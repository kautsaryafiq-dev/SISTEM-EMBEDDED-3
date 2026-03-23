#include <Arduino.h>

// ESP32 <-> STM32 UART2 wiring
// ESP32 GPIO16 (RX2) <- STM32 PA9  (TX1)
// ESP32 GPIO17 (TX2) -> STM32 PA10 (RX1)
constexpr int RXD2 = 16;
constexpr int TXD2 = 17;
constexpr uint32_t BAUD_RATE = 115200;

static char usb_line[64];
static size_t usb_index = 0;

void forward_usb_command_to_stm32(const char *line)
{
    if (!line || line[0] == '\0')
    {
        return;
    }

    Serial2.print(line);
    Serial2.print("\n");

    Serial.print("[USB->STM32] ");
    Serial.println(line);
}

void setup()
{
    Serial.begin(115200);                             // USB serial to PC (Python GUI)
    Serial2.begin(BAUD_RATE, SERIAL_8N1, RXD2, TXD2); // UART2 to STM32

    delay(200);
    Serial.println("ESP32 USB bridge ready");
    Serial.println("Use commands: LED1_ON, LED1_OFF, LED2_ON, LED2_OFF, STATUS");
}

void loop()
{
    // Read command from USB (PC GUI) line-by-line
    while (Serial.available())
    {
        char ch = static_cast<char>(Serial.read());

        if (ch == '\n' || ch == '\r')
        {
            if (usb_index > 0)
            {
                usb_line[usb_index] = '\0';
                forward_usb_command_to_stm32(usb_line);
                usb_index = 0;
            }
        }
        else if (usb_index < sizeof(usb_line) - 1)
        {
            usb_line[usb_index++] = ch;
        }
        else
        {
            // Protect against overflow
            usb_index = 0;
        }
    }

    // Forward response from STM32 back to USB (PC GUI)
    while (Serial2.available())
    {
        char ch = static_cast<char>(Serial2.read());
        Serial.write(ch);
    }

    delay(2);
}