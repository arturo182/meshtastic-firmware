// No I2C
#define HAS_WIRE 0

// Display (TFT)
#if HAS_TFT == 0
#define USE_ST7789 // Actually a NV3007
#endif

#define ST7789_NSS -1
#define ST7789_RS 37  // DC
#define ST7789_SDA 36 // MOSI
#define ST7789_SCK 35
#define ST7789_RESET -1
#define ST7789_MISO -1
#define ST7789_BUSY -1
#define VTFT_CTRL -1
#define VTFT_LEDA 38
#define TFT_BACKLIGHT_ON HIGH
#define ST7789_SPI_HOST SPI2_HOST
#define SPI_FREQUENCY 10000000
#define SPI_READ_FREQUENCY 10000000
#define TFT_HEIGHT 142
#define TFT_WIDTH 428
#define TFT_OFFSET_X 0
#define TFT_OFFSET_Y 0
#define TFT_OFFSET_ROTATION 0
#define SCREEN_ROTATE
#define SCREEN_TRANSITION_FRAMERATE 5
#define BRIGHTNESS_DEFAULT 200 // Medium Low Brightnes

// SPI
//#define SPI_INTERFACES_COUNT 2
#define PIN_SPI_MISO 4
#define PIN_SPI_MOSI 2
#define PIN_SPI_SCK 1

// Power - TBD
//#define VEXT_ENABLE 5
//#define VEXT_ON_VALUE HIGH
//#define ADC_CTRL 46
//#define ADC_CTRL_ENABLED HIGH
//#define BATTERY_PIN 6
//#define ADC_CHANNEL ADC1_GPIO6_CHANNEL
//#define ADC_MULTIPLIER 4.9 * 1.03        // Voltage divider is roughly 1:1
//#define ADC_ATTENUATION ADC_ATTEN_DB_2_5 // Voltage divider output is quite high

// LoRa
#define USE_SX1262

#define LORA_RESET 40
#define LORA_DIO1  39 // SX1262 IRQ
#define LORA_DIO2  42 // SX1262 BUSY

#define LORA_SCK  PIN_SPI_SCK
#define LORA_MISO PIN_SPI_MISO
#define LORA_MOSI PIN_SPI_MOSI
#define LORA_CS   41

#define SX126X_CS    LORA_CS
#define SX126X_DIO1  LORA_DIO1
#define SX126X_BUSY  LORA_DIO2
#define SX126X_RESET LORA_RESET

#define SX126X_DIO2_AS_RF_SWITCH
#define SX126X_DIO3_TCXO_VOLTAGE 1.8

// Keeb
#define CANNED_MESSAGE_MODULE_ENABLE 1

#ifndef INPUTDRIVER_MATRIX_TYPE
#define INPUTBROKER_MATRIX_TYPE 2
#endif

#define KEYS_COLS { 11, 12, 13, 14, 15, 17, 16, 18, 33, 10, 7, 5 }
#define KEYS_ROWS { 34, 6, 8, 9 }
