// This sketch was designed and tested to be used on a 2014 Polaris RZR XP1000
//  Hardware used in this sketch
//  1. Waveshare ESP32-S3-LCD-TOUCH-7"
//      https://www.amazon.com/ESP32-S3-7inch-Capacitive-Development-LCD/dp/B0D6XSY476/ref=sr_1_2?crid=2G5IYRIMORB3R&dib=eyJ2IjoiMSJ9.HXPxu76bjdzapDZVQapyzSpKbIZlrrfIO9xZpEuOdCVZ5qrp7bKTdNU_PldMjc0X8KaBoFIMADVRF6D0y1PnfTnuFO89lnw1SFvMiu3kcjpvJnZzSpRyaUwcR1dfk35Lf5nPsnr5njrB8SsOCsNZJlnBtSkf2nZipHh7NEEZhPbj5WdgFLw9sYTM8aTvbnmBm6gtuD3NMxVGfavkg2vkajWn1lf417WwgBehsy3YlwI.OMAM2E7jrNhfICv_Sntf8hfPvyZu03AcbwfbECOKatA&dib_tag=se&keywords=waveshare+esp32-s3-touch-lcd-7&qid=1797775589&sprefix=Waveshare+esp32-s3%2Caps%2C232&sr=8-2
//      Waveshare ESP32-S3 7inch Capacitive Touch Screen Development Board 800×480 Resolution 7 inch 65K RGB LCD Disply,5-Point Touch,Supports WiFi & Bluetooth
//          a. Flashing via UART1 Port.  Ensure switch is at UART1.  NOTE : CAN prevents flashing on the USB-C port
//          b. CAN resistor to NC setting
//          c. Ensure the I2C voltage is set to 3.3V
//  2. MLX90614 Infrared temperature sensor to measure belt or clutch temperature
//      https://www.amazon.com/EC-Buying-Non-Contact-Temperature-Acquisition/dp/B0B63K5V7T/ref=sr_1_3_pp?crid=3SVJQGGVZ3E1X&dib=eyJ2IjoiMSJ9.fSLSm0LuA4HgkWGOM6Tc_zxcu0bYRVAB5jearxK258_7_7uMnQ2yzh5S9E5yrExCXIOZqnMCbjMuPjPdNCnVdztuCeogP1xBz9LbNlWuKDc01O5Kvsh4i7DDCoTopJFzeu9iUCOi02fMcnxfiPpbnpK4xqKFyhQrA410b96236mvwNNlYvhaBji1qlAxZO5jbVRD-TQL8RwSIqUMcbmx6Thd-OfjETn-BA0YK9fMj3U.9hm64w38KvKWGsS3lMDFNdR7KNTXZlvf-MgqMtWowsY&dib_tag=se&keywords=MLX90614&qid=1797775555&sprefix=mlx90614%2Caps%2C278&sr=8-3
//  3. LTC4311 - I2C signal conditioner.  Maybe not needed but I2C run back to belt/clutch is longer than spec, so good installing to help signal quality
//      https://www.amazon.com/Extender-Industrial-operates-environments-automation/dp/B0HMSBLZNL/ref=sr_1_2?sr=8-2
//  4.  BNO085 - Motion Control sensor.  Used to get pitch and roll angles.
//      https://www.amazon.com/Teyleten-Robot-BNO085-Accuracy-Nine-Axis/dp/B0CL26J81F/ref=sr_1_3_pp?crid=1I3X2MUGYB302&dib=eyJ2IjoiMSJ9.XYTU67RiiWAt3REqmDwaVKnSb99wecgm5fjgY_8EHd31FYERiyPjmjQGWLCuMqjcuOyKtYtgEJzirD8pRjxEQIw_KcWnb4ZWwXP4NIZTloN-J0R8TUe7v8vEZuumitOEfL0MotB5Sk0C_bvsG0L63QpyM1bx2XjeN4ifG_2DeHFCdArRePIUWlT7Ikli9YvuyGKKST9AFyj2syzAmSA6NZ70--i88uoDIqFrVvknpoE.sqQTagKBIkWDH5g7q1ycgJ-ILNZ3woL9-sr7ztn3NzU&dib_tag=se&keywords=BNO085&qid=1797775505&sprefix=bno0%2Caps%2C251&sr=8-3
//  5. RTC - Real Time Clock - Only used to get date into SD Card file.
//      https://www.amazon.com/AT24C32-Replace-Arduino-Batteries-Included/dp/B07Q7NZTQS/ref=sr_1_6?sr=8-6
//  6. MCP23008 - 8 Bit I/O Expander - Used to automatically turn Reverse lights on via CAN signal from range select
//      https://www.amazon.com/Juried-Engineering-Microchip-MCP23008-Breadboard-Friendly/dp/B08JNKSRKR/ref=sr_1_3?sr=8-3
//      a. MOSFET - IRLB8721 - or similar - from project box.
//      b. Diode - 1N4004 - or similar - from project box.
//      c. Relay - already in RZR from switch
//      d. 220 ohm resistor - project box
//      c. 10k ohm resistor - project box
//  7. 12V - 5V Power Supply - to power the Waveshare Screen
//      https://www.amazon.com/dp/B07Y2V1F8V?amp=
//  8. RZR Diag Port Connector - Project side
//      Delphi/Aptiv GT 150 sealed connector
//      https://www.prowireusa.com/gt150-08m-1816
//      Blank Cavity seals - https://www.prowireusa.com/p-3899-metri-pack-gt-150-cavity-plug.html
//  9. RZR Diag Port Connector - Vehicle side harness - Reference dont need
//      Used to connect the Waveshare screen to Electronics box with sensors
//      https://www.prowireusa.com/polaris-diagnostic-connector
//  10. Deutsch electrical connector used to connect box to MLX sensor
//      https://www.amazon.com/Connectors-Waterproof-Electrical-Construction-Agriculture/dp/B09V7VZX47/ref=sr_1_3?nsdOptOutParam=true&s=automotive&sr=1-3
//  11. 3D print housing for the Waveshare 7"
//      Add link when uploaded
//  12. 3D Print houisng for electronics under dash
//      Add link when uploaded.

// --- CONFIGURATION ---
const bool TEST_MODE = true; // Set to true to enable the sweeping animation
                             // false for normal run in RZR

// this flag enables the inner arc of the temperare gauge. This protects if we add a 2nd MLX sensor
const bool SHOW_COOLANT_ARC = true; // Set to false to hide the inner Coolant arc gauge

#include <Arduino.h>
#include <esp_display_panel.hpp>
#include <esp_err.h>
#include <lvgl.h>
#include "esp_lv_adapter_arduino.h"

// SD Card, CAN & NVS
#include <driver/twai.h>
#include <driver/i2c.h>
#include <SPI.h>
#include <SD.h>
#include <Preferences.h>

// microSD SPI pins on Waveshare ESP32-S3-Touch-LCD-7 (CS is EXIO4 on CH422G)
#define SD_MOSI 11
#define SD_CLK  12
#define SD_MISO 13
#define SD_EXIO_CS 4

Preferences prefs;
uint32_t session_id = 1;
bool sd_ready = false;
bool rtc_ready = false;
String sd_buffer = "";
int sd_buffered_rows = 0;
char current_log_path[32] = "/00000000_RZR_Log.csv";
int current_log_day = -1;

// --- DS3231 RTC DRIVER (Uses existing I2C_NUM_0 at 0x68, no Wire conflict) ---
#define DS3231_ADDR 0x68

struct RtcDateTime {
    uint16_t year;
    uint8_t month;
    uint8_t day;
    uint8_t hour;
    uint8_t minute;
    uint8_t second;
    bool valid;
};

uint8_t bcd2dec(uint8_t val) { return (val / 16 * 10) + (val % 16); }
uint8_t dec2bcd(uint8_t val) { return (val / 10 * 16) + (val % 10); }

void set_ds3231_time(uint16_t year, uint8_t month, uint8_t day, uint8_t hour, uint8_t minute, uint8_t second) {
    uint8_t payload[8] = {
        0x00, // Start at Seconds register
        dec2bcd(second),
        dec2bcd(minute),
        dec2bcd(hour),   // 24-hour mode
        0x01,            // Day of week (unused)
        dec2bcd(day),
        dec2bcd(month),
        dec2bcd((uint8_t)(year - 2000))
    };
    i2c_master_write_to_device(I2C_NUM_0, DS3231_ADDR, payload, sizeof(payload), pdMS_TO_TICKS(50));
}

void set_ds3231_to_compile_time() {
    const char *months = "JanFebMarAprMayJunJulAugSepOctNovDec";
    char m_str[4] = {0};
    int day = 1, year = 2026, hour = 0, min = 0, sec = 0;
    sscanf(__DATE__, "%3s %d %d", m_str, &day, &year);
    sscanf(__TIME__, "%d:%d:%d", &hour, &min, &sec);
    uint8_t month = (uint8_t)((strstr(months, m_str) - months) / 3 + 1);
    set_ds3231_time((uint16_t)year, month, (uint8_t)day, (uint8_t)hour, (uint8_t)min, (uint8_t)sec);
}

RtcDateTime read_ds3231() {
    RtcDateTime dt = {2000, 1, 1, 0, 0, 0, false};
    uint8_t reg = 0x00;
    uint8_t data[7] = {0};

    if (i2c_master_write_read_device(I2C_NUM_0, DS3231_ADDR, &reg, 1, data, 7, pdMS_TO_TICKS(50)) != ESP_OK) {
        return dt;
    }

    dt.second = bcd2dec(data[0] & 0x7F);
    dt.minute = bcd2dec(data[1] & 0x7F);
    dt.hour   = bcd2dec(data[2] & 0x3F); // 24-hour format
    dt.day    = bcd2dec(data[4] & 0x3F);
    dt.month  = bcd2dec(data[5] & 0x1F);
    dt.year   = 2000 + bcd2dec(data[6]);
    dt.valid  = (dt.year >= 2024 && dt.month >= 1 && dt.month <= 12 && dt.day >= 1 && dt.day <= 31);
    return dt;
}

bool init_ds3231() {
    uint8_t status_reg = 0x0F;
    uint8_t status = 0;
    if (i2c_master_write_read_device(I2C_NUM_0, DS3231_ADDR, &status_reg, 1, &status, 1, pdMS_TO_TICKS(50)) != ESP_OK) {
        Serial.println("DS3231 RTC not found at 0x68!");
        return false;
    }

    // Check Oscillator Stop Flag (Bit 7 of 0x0F) — true on brand-new RTC or dead coin cell
    if (status & 0x80) {
        Serial.println("DS3231 oscillator was stopped — setting time to sketch compile time...");
        set_ds3231_to_compile_time();
        uint8_t clear_osf[2] = {0x0F, (uint8_t)(status & ~0x80)};
        i2c_master_write_to_device(I2C_NUM_0, DS3231_ADDR, clear_osf, 2, pdMS_TO_TICKS(50));
    }

    RtcDateTime now = read_ds3231();
    if (now.valid) {
        Serial.printf("DS3231 RTC ready: %04d-%02d-%02d %02d:%02d:%02d\n",
                      now.year, now.month, now.day, now.hour, now.minute, now.second);
        return true;
    }
    return false;
}

// MLX90614 IR Belt Temp Sensor (I2C_NUM_0, Address 0x5A)
bool mlx_ready = false;

float read_mlx90614_tempF() {
    uint8_t reg = 0x07; // TOBJ1 register
    uint8_t data[3] = {0};

    esp_err_t err = i2c_master_write_read_device(
        I2C_NUM_0, 0x5A, &reg, 1, data, 3, pdMS_TO_TICKS(50)
    );
    if (err != ESP_OK) return NAN;

    uint16_t raw = ((uint16_t)data[1] << 8) | data[0];
    if (raw & 0x8000) return NAN;

    float temp_c = (raw * 0.02f) - 273.15f;
    return (temp_c * 1.8f) + 32.0f;
}

// Central telemetry struct — add new signals here anytime
struct RzrTelemetry {
    uint16_t rpm = 0;
    float wheel_speed_mph = 0.0f;
    float cvt_ratio = 0.0f;
    int coolant_f = 0;
    float battery_v = 0.0f;
    int fuel_pct = 0;
    float throttle_pct = 0.0f;
    bool brake_active = false;
    char gear = 'P';      // 'P', 'R', 'N', 'L', 'H'
    bool is_4x4 = false;
    bool can_active = false;
    unsigned long last_rx_ms = 0;

    // BNO085 UART-RVC Fields
    float yaw_deg = 0.0f;
    float pitch_deg = 0.0f;
    float roll_deg = 0.0f;
    bool imu_active = false;
    unsigned long last_imu_ms = 0;
};

RzrTelemetry rzr;

// Sensor AD Header (GPIO 6) used for BNO085 UART-RVC RX; TX unassigned (-1) so UART1 stays free for flashing
#define BNO_RX_PIN 6
#define BNO_TX_PIN -1

void init_bno085_uart() {
    Serial1.begin(115200, SERIAL_8N1, BNO_RX_PIN, BNO_TX_PIN);
    Serial.println("BNO085 UART-RVC listener started on Sensor AD header / GPIO 6 (115200 baud)");
}

// Non-blocking 19-byte UART-RVC packet parser
void read_bno085_uart() {
    static uint8_t pkt[19];
    static uint8_t idx = 0;

    while (Serial1.available() > 0) {
        uint8_t b = Serial1.read();

        if (idx == 0) {
            if (b == 0xAA) pkt[idx++] = b; // First header byte
        } else if (idx == 1) {
            if (b == 0xAA) {
                pkt[idx++] = b;            // Second header byte
            } else {
                idx = 0;                   // False start, reset
            }
        } else {
            pkt[idx++] = b;
            if (idx == 19) {
                idx = 0; // Ready for next packet

                // Verify checksum (sum of bytes 2 through 17)
                uint8_t csum = 0;
                for (int i = 2; i < 18; i++) {
                    csum += pkt[i];
                }

                if (csum == pkt[18]) {
                    // Little-endian signed 16-bit integers (0.01 degrees per LSB)
                    int16_t raw_yaw   = (int16_t)((pkt[4] << 8) | pkt[3]);
                    int16_t raw_pitch = (int16_t)((pkt[6] << 8) | pkt[5]);
                    int16_t raw_roll  = (int16_t)((pkt[8] << 8) | pkt[7]);

                    rzr.yaw_deg   = raw_yaw * 0.01f;
                    rzr.pitch_deg = raw_pitch * 0.01f;
                    rzr.roll_deg  = raw_roll * 0.01f;
                    rzr.imu_active = true;
                    rzr.last_imu_ms = millis();
                }
            }
        }
    }
}

bool init_can() {
    // Waveshare ESP32-S3-Touch-LCD-7 onboard CAN pins: TX = GPIO 20, RX = GPIO 19
    twai_general_config_t g_config = TWAI_GENERAL_CONFIG_DEFAULT(GPIO_NUM_20, GPIO_NUM_19, TWAI_MODE_LISTEN_ONLY);
    twai_timing_config_t t_config = TWAI_TIMING_CONFIG_250KBITS();
    twai_filter_config_t f_config = TWAI_FILTER_CONFIG_ACCEPT_ALL();

    if (twai_driver_install(&g_config, &t_config, &f_config) != ESP_OK) {
        Serial.println("CAN driver install failed");
        return false;
    }
    if (twai_start() != ESP_OK) {
        Serial.println("CAN driver start failed");
        return false;
    }
    Serial.println("CAN bus initialized (250 kbps, Listen-Only)");
    return true;
}

void read_can() {
    twai_message_t rx_msg;

    // Drain all pending frames in the RX FIFO buffer
    while (twai_receive(&rx_msg, 0) == ESP_OK) {
        if (!rx_msg.extd) continue; // RZR uses 29-bit Extended J1939 frames

        rzr.can_active = true;
        rzr.last_rx_ms = millis();

        switch (rx_msg.identifier) {
            case 0x0CFF6600: // Polaris Direct Engine RPM (1 RPM/bit, Little-Endian)
                if (rx_msg.data_length_code >= 2) {
                    rzr.rpm = (uint16_t)rx_msg.data[0] | ((uint16_t)rx_msg.data[1] << 8);
                }
                break;

            case 0x0CF00400: // Standard J1939 EEC1 Engine RPM (0.125 RPM/bit fallback)
                if (rx_msg.data_length_code >= 5) {
                    uint16_t raw_rpm = (uint16_t)rx_msg.data[3] | ((uint16_t)rx_msg.data[4] << 8);
                    if (raw_rpm != 0xFFFF) {
                        rzr.rpm = (uint16_t)(raw_rpm * 0.125f);
                    }
                }
                break;

            case 0x18FEEE00: // Standard J1939 ET1 Engine Coolant Temp (Byte 0, offset -40°C)
                if (rx_msg.data_length_code >= 1 && rx_msg.data[0] != 0xFF) {
                    float temp_c = (float)rx_msg.data[0] - 40.0f;
                    rzr.coolant_f = (int)round((temp_c * 1.8f) + 32.0f);
                }
                break;

            case 0x18FEF100: // J1939 CCVS1 Wheel Speed (Bytes 1-2) & Brake Switch (Byte 3, Bit 4)
                if (rx_msg.data_length_code >= 4) {
                    uint16_t raw_spd = (uint16_t)rx_msg.data[1] | ((uint16_t)rx_msg.data[2] << 8);
                    if (raw_spd != 0xFFFF) {
                        float kmh = raw_spd / 256.0f;
                        rzr.wheel_speed_mph = kmh * 0.621371f;
                    }
                    if (rx_msg.data[3] != 0xFF) {
                        rzr.brake_active = ((rx_msg.data[3] & 0x10) != 0);
                    }
                }
                break;

            case 0x18FEF200: // J1939 LFE Throttle Position (Byte 6, 0.4%/bit)
                if (rx_msg.data_length_code >= 7 && rx_msg.data[6] != 0xFF) {
                    rzr.throttle_pct = rx_msg.data[6] * 0.4f;
                }
                break;

            case 0x18F00500: // J1939 ETC2 Transmission Gear (Byte 5 = ASCII 'P','R','N','L','H')
                if (rx_msg.data_length_code >= 6) {
                    char g = (char)rx_msg.data[5];
                    if (g == 'P' || g == 'R' || g == 'N' || g == 'L' || g == 'H') {
                        rzr.gear = g;
                    }
                }
                break;

            case 0x1CFDDF00: // Polaris 4x4 / AWD Status (Byte 0, Bit 0: 1 = 4x4 ON, 0 = 2WD)
                if (rx_msg.data_length_code >= 1 && rx_msg.data[0] != 0xFF) {
                    rzr.is_4x4 = ((rx_msg.data[0] & 0x01) != 0);
                }
                break;

            case 0x18FEFC00: // J1939 DD Fuel Level (Byte 1, 0.4%/bit)
            case 0x18FEFC17: // Cluster-sourced Fuel Level fallback
                if (rx_msg.data_length_code >= 2 && rx_msg.data[1] != 0xFF) {
                    rzr.fuel_pct = (int)round(rx_msg.data[1] * 0.4f);
                }
                break;

            case 0x18FEF700: // Standard J1939 VEP1 Battery Potential (Bytes 4-5, 0.05 V/bit)
                if (rx_msg.data_length_code >= 6) {
                    uint16_t raw_v = (uint16_t)rx_msg.data[4] | ((uint16_t)rx_msg.data[5] << 8);
                    if (raw_v != 0xFFFF) {
                        rzr.battery_v = raw_v * 0.05f;
                    }
                }
                break;

            default:
                break;
        }
    }
}

using namespace esp_panel::drivers;
using namespace esp_panel::board;

// Global pointers to update the gauges dynamically in loop()
lv_obj_t *left_gauge;
lv_obj_t *right_gauge;

// Global pointers for the live digital values in the center
lv_obj_t *left_val_label;
lv_obj_t *right_val_label;

// Inner Clinometer Arcs & Labels
lv_obj_t *roll_arc;
lv_obj_t *pitch_arc;
lv_obj_t *cvt_arc;
lv_obj_t *coolant_arc = nullptr;
lv_obj_t *lbl_roll_val;
lv_obj_t *lbl_pitch_val;

// Global pointers for CAN Indicators
lv_obj_t *lbl_P;
lv_obj_t *lbl_R;
lv_obj_t *lbl_N;
lv_obj_t *lbl_L;
lv_obj_t *lbl_H;
lv_obj_t *lbl_4x4;

// Bottom bar labels
lv_obj_t *lbl_coolant_val;
lv_obj_t *lbl_cvt_ratio_val;
lv_obj_t *bar_fuel;

void add_gauge_scale_numbers(lv_obj_t *parent, lv_obj_t *gauge, int cx, int cy, int radius,
                             const char *labels[], int count, float start_deg, float sweep_deg) {
    for (int i = 0; i < count; i++) {
        float frac = (count > 1) ? ((float)i / (float)(count - 1)) : 0.0f;
        float deg = start_deg + (frac * sweep_deg);
        float rad = deg * (PI / 180.0f);

        int x = cx + (int)round(cos(rad) * radius);
        int y = cy + (int)round(sin(rad) * radius);

        lv_obj_t *lbl = lv_label_create(parent);
        lv_label_set_text(lbl, labels[i]);
        lv_obj_set_style_text_color(lbl, lv_color_white(), LV_PART_MAIN);
        lv_obj_set_style_text_font(lbl, &lv_font_montserrat_24, LV_PART_MAIN);

        // Force layout calculation so we can center each label cleanly on (x, y)
        lv_obj_update_layout(lbl);
        lv_coord_t w = lv_obj_get_width(lbl);
        lv_coord_t h = lv_obj_get_height(lbl);
        lv_obj_set_pos(lbl, x - (w / 2), y - (h / 2));
    }
}

void add_gauge_scale_numbers_font(lv_obj_t *parent, int cx, int cy, int radius,
                                  const char *labels[], int count, float start_deg, float sweep_deg,
                                  const lv_font_t *font, lv_color_t color) {
    for (int i = 0; i < count; i++) {
        float frac = (count > 1) ? ((float)i / (float)(count - 1)) : 0.0f;
        float deg = start_deg + (frac * sweep_deg);
        float rad = deg * (PI / 180.0f);

        int x = cx + (int)round(cos(rad) * radius);
        int y = cy + (int)round(sin(rad) * radius);

        lv_obj_t *lbl = lv_label_create(parent);
        lv_label_set_text(lbl, labels[i]);
        lv_obj_set_style_text_color(lbl, color, LV_PART_MAIN);
        lv_obj_set_style_text_font(lbl, font, LV_PART_MAIN);

        lv_obj_update_layout(lbl);
        lv_coord_t w = lv_obj_get_width(lbl);
        lv_coord_t h = lv_obj_get_height(lbl);
        lv_obj_set_pos(lbl, x - (w / 2), y - (h / 2));
    }
}

void add_gauge_radial_ticks(lv_obj_t *parent, int cx, int cy, int r_outer, int tick_len,
                            int count, float start_deg, float sweep_deg, lv_color_t color, int width) {
    // Static point buffer so LVGL line objects stay valid after function returns
    static lv_point_t tick_pts[110][2];
    static int pt_idx = 0;

    for (int i = 0; i < count; i++) {
        if (pt_idx >= 110) break;

        float frac = (count > 1) ? ((float)i / (float)(count - 1)) : 0.0f;
        float deg = start_deg + (frac * sweep_deg);
        float rad = deg * (PI / 180.0f);

        int r_inner = r_outer - tick_len;
        tick_pts[pt_idx][0].x = cx + (lv_coord_t)round(cos(rad) * r_inner);
        tick_pts[pt_idx][0].y = cy + (lv_coord_t)round(sin(rad) * r_inner);
        tick_pts[pt_idx][1].x = cx + (lv_coord_t)round(cos(rad) * r_outer);
        tick_pts[pt_idx][1].y = cy + (lv_coord_t)round(sin(rad) * r_outer);

        lv_obj_t *line = lv_line_create(parent);
        lv_line_set_points(line, tick_pts[pt_idx], 2);
        lv_obj_set_style_line_color(line, color, LV_PART_MAIN);
        lv_obj_set_style_line_width(line, width, LV_PART_MAIN);
        lv_obj_set_style_line_rounded(line, false, LV_PART_MAIN);

        pt_idx++;
    }
}

void create_portrait_gauges() {
    lv_obj_t *scr = lv_scr_act();
    lv_obj_set_layout(scr, 0); // Clear any layout constraints on the active screen

    // Set screen background to pitch black
    lv_obj_set_style_bg_color(scr, lv_color_black(), LV_PART_MAIN);

    // Standard portrait resolution fallback for Waveshare ESP32-S3-touch-lcd
    lv_coord_t scr_width = lv_disp_get_hor_res(NULL);
    if (scr_width <= 0) scr_width = 480;

    lv_coord_t gauge_size = (scr_width * 42) / 100;
    lv_coord_t padding = 15;

    // Colors
    lv_color_t deep_dark_gray = lv_color_make(30, 30, 30);
    lv_color_t white = lv_color_white();
    lv_color_t automotive_ice_blue = lv_color_make(0, 190, 240);

    // ----------------------------------------------------
    // LEFT ARC GAUGE (TEMP: 50-240)
    // ----------------------------------------------------
    left_gauge = lv_arc_create(scr);
    lv_obj_set_size(left_gauge, gauge_size, gauge_size);
    lv_obj_set_pos(left_gauge, 0, 0);
    lv_obj_align(left_gauge, LV_ALIGN_LEFT_MID, padding, -30);

    lv_arc_set_bg_angles(left_gauge, 45, 315);
    lv_arc_set_angles(left_gauge, 45, 315);
    lv_arc_set_range(left_gauge, 50, 250);
    lv_arc_set_value(left_gauge, 100);

    // Style Left Gauge
    lv_obj_set_style_arc_color(left_gauge, deep_dark_gray, LV_PART_MAIN);
    lv_obj_set_style_arc_color(left_gauge, automotive_ice_blue, LV_PART_INDICATOR);
    lv_obj_set_style_arc_width(left_gauge, 36, LV_PART_MAIN);
    lv_obj_set_style_arc_width(left_gauge, 36, LV_PART_INDICATOR);
    lv_obj_remove_style(left_gauge, NULL, LV_PART_KNOB);

    // Force square ends instead of rounded ends
    lv_obj_set_style_arc_rounded(left_gauge, false, LV_PART_MAIN);
    lv_obj_set_style_arc_rounded(left_gauge, false, LV_PART_INDICATOR);

    // ----------------------------------------------------
    // RIGHT ARC GAUGE (RPM: 0-10000, Open at 3 o'clock, Sweeps CCW from bottom to top)
    // ----------------------------------------------------
    right_gauge = lv_arc_create(scr);
    lv_obj_set_size(right_gauge, gauge_size, gauge_size);
    lv_obj_set_pos(right_gauge, 0, 0);
    lv_obj_align(right_gauge, LV_ALIGN_RIGHT_MID, -padding, -30);

    lv_arc_set_bg_angles(right_gauge, 225, 135);
    lv_arc_set_angles(right_gauge, 225, 135);
    lv_arc_set_mode(right_gauge, LV_ARC_MODE_REVERSE);
    lv_arc_set_range(right_gauge, 0, 10000);
    lv_arc_set_value(right_gauge, 0);

    // Style Right Gauge
    lv_obj_set_style_arc_color(right_gauge, deep_dark_gray, LV_PART_MAIN);
    lv_obj_set_style_arc_color(right_gauge, automotive_ice_blue, LV_PART_INDICATOR);
    lv_obj_set_style_arc_width(right_gauge, 36, LV_PART_MAIN);
    lv_obj_set_style_arc_width(right_gauge, 36, LV_PART_INDICATOR);
    lv_obj_remove_style(right_gauge, NULL, LV_PART_KNOB);

    // Force square ends instead of rounded ends
    lv_obj_set_style_arc_rounded(right_gauge, false, LV_PART_MAIN);
    lv_obj_set_style_arc_rounded(right_gauge, false, LV_PART_INDICATOR);

    // ----------------------------------------------------
    // SCALE NUMBERS & RADIAL TICKS ACROSS BOTH ARCS
    // ----------------------------------------------------
    lv_obj_update_layout(scr); // Ensure gauge center coordinates are valid
    int r_outer = (gauge_size / 2);
    int r_numbers = r_outer - 56;

     // Left Gauge (TEMP: 50 to 250 range, labels 75 to 225 so ends stay open near Roll gauge)
    int left_cx = lv_obj_get_x(left_gauge) + (gauge_size / 2);
    int left_cy = lv_obj_get_y(left_gauge) + (gauge_size / 2);
    const char *temp_ticks[] = {"75", "100", "125", "150", "175", "200", "225"};
    add_gauge_scale_numbers(scr, left_gauge, left_cx, left_cy, r_numbers, temp_ticks, 7, 78.75f, 202.5f);

    // Keep all 17 radial ticks (50 to 250) so the start/end points of the arc are still clearly marked
    add_gauge_radial_ticks(scr, left_cx, left_cy, r_outer, 20, 17, 45.0f, 270.0f, lv_color_make(140, 140, 140), 2);
    add_gauge_radial_ticks(scr, left_cx, left_cy, r_outer, 36, 9,  45.0f, 270.0f, white, 3);

    // Right Gauge (RPM: 0 to 10, 2,000 RPM per major step, CCW from 135° to 225° = -270° sweep)
    int right_cx = lv_obj_get_x(right_gauge) + (gauge_size / 2);
    int right_cy = lv_obj_get_y(right_gauge) + (gauge_size / 2);
    const char *rpm_ticks[] = {"0", "2", "4", "6", "8", "10"};
    add_gauge_scale_numbers(scr, right_gauge, right_cx, right_cy, r_numbers, rpm_ticks, 6, 135.0f, -270.0f);

    // 11 total ticks = 6 major (every 2k RPM) + 5 minor (every 1k RPM)
    add_gauge_radial_ticks(scr, right_cx, right_cy, r_outer, 20, 11, 135.0f, -270.0f, lv_color_make(140, 140, 140), 2);
    add_gauge_radial_ticks(scr, right_cx, right_cy, r_outer, 36, 6,  135.0f, -270.0f, white, 3);

    // ----------------------------------------------------
    // LIVE DIGITAL VALUES (OPEN TOP-INNER POCKETS NEXT TO GEAR STACK)
    // ----------------------------------------------------
    left_val_label = lv_label_create(scr);
    lv_label_set_text(left_val_label, "--");
    lv_obj_set_style_text_color(left_val_label, white, LV_PART_MAIN);
    lv_obj_set_style_text_font(left_val_label, &lv_font_montserrat_48, LV_PART_MAIN);
    lv_obj_align(left_val_label, LV_ALIGN_TOP_LEFT, 255, 8);

    lv_obj_t *left_max_tag = lv_label_create(scr);
    lv_label_set_text(left_max_tag, "MAX");
    lv_obj_set_style_text_color(left_max_tag, lv_color_make(150, 150, 150), LV_PART_MAIN);
    lv_obj_set_style_text_font(left_max_tag, &lv_font_montserrat_24, LV_PART_MAIN);
    lv_obj_align_to(left_max_tag, left_val_label, LV_ALIGN_OUT_LEFT_MID, -14, 0);

    right_val_label = lv_label_create(scr);
    lv_label_set_text(right_val_label, "0");
    lv_obj_set_style_text_color(right_val_label, white, LV_PART_MAIN);
    lv_obj_set_style_text_font(right_val_label, &lv_font_montserrat_48, LV_PART_MAIN);
    lv_obj_align(right_val_label, LV_ALIGN_TOP_RIGHT, -240, 8);

   // ----------------------------------------------------
    // IDENTIFIER LABELS (TOP LEFT & TOP RIGHT CORNERS)
    // ----------------------------------------------------
    lv_obj_t *left_label = lv_label_create(scr);
    lv_label_set_text(left_label, "TEMP");
    lv_obj_set_style_text_color(left_label, white, LV_PART_MAIN);
    lv_obj_set_style_text_font(left_label, &lv_font_montserrat_36, LV_PART_MAIN);
    lv_obj_align(left_label, LV_ALIGN_TOP_LEFT, 15, 10);

    lv_obj_t *right_label = lv_label_create(scr);
    lv_label_set_text(right_label, "RPM");
    lv_obj_set_style_text_color(right_label, white, LV_PART_MAIN);
    lv_obj_set_style_text_font(right_label, &lv_font_montserrat_36, LV_PART_MAIN);
    lv_obj_align(right_label, LV_ALIGN_TOP_RIGHT, -15, 10);

    // ----------------------------------------------------
    // VERTICAL CENTER GEAR RANGE INDICATORS (P, R, N, L, H, 4x4)
    // ----------------------------------------------------
    lv_obj_t *center_stack = lv_obj_create(scr);
    lv_obj_set_size(center_stack, 110, 340);
    lv_obj_align(center_stack, LV_ALIGN_CENTER, 0, -30);

    lv_obj_set_style_bg_opa(center_stack, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(center_stack, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(center_stack, 0, LV_PART_MAIN);

    lv_obj_set_flex_flow(center_stack, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(center_stack, LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lbl_P = lv_label_create(center_stack);
    lv_label_set_text(lbl_P, "P");
    lv_obj_set_style_text_color(lbl_P, white, LV_PART_MAIN);
    lv_obj_set_style_text_font(lbl_P, &lv_font_montserrat_36, LV_PART_MAIN);

    lbl_R = lv_label_create(center_stack);
    lv_label_set_text(lbl_R, "R");
    lv_obj_set_style_text_color(lbl_R, white, LV_PART_MAIN);
    lv_obj_set_style_text_font(lbl_R, &lv_font_montserrat_36, LV_PART_MAIN);

    lbl_N = lv_label_create(center_stack);
    lv_label_set_text(lbl_N, "N");
    lv_obj_set_style_text_color(lbl_N, white, LV_PART_MAIN);
    lv_obj_set_style_text_font(lbl_N, &lv_font_montserrat_36, LV_PART_MAIN);

    lbl_L = lv_label_create(center_stack);
    lv_label_set_text(lbl_L, "L");
    lv_obj_set_style_text_color(lbl_L, white, LV_PART_MAIN);
    lv_obj_set_style_text_font(lbl_L, &lv_font_montserrat_36, LV_PART_MAIN);

    lbl_H = lv_label_create(center_stack);
    lv_label_set_text(lbl_H, "H");
    lv_obj_set_style_text_color(lbl_H, white, LV_PART_MAIN);
    lv_obj_set_style_text_font(lbl_H, &lv_font_montserrat_36, LV_PART_MAIN);

    lbl_4x4 = lv_label_create(center_stack);
    lv_label_set_text(lbl_4x4, "4x4");
    lv_obj_set_style_text_color(lbl_4x4, white, LV_PART_MAIN);
    lv_obj_set_style_text_font(lbl_4x4, &lv_font_montserrat_28, LV_PART_MAIN);

    // ----------------------------------------------------
    // INNER CLINOMETER ARCS (ROLL ON LEFT, PITCH ON RIGHT)
    // ----------------------------------------------------
    lv_coord_t inner_size = gauge_size - 140;
    lv_coord_t inner_arc_w = 50;

    // LEFT INNER ARC: ROLL (-45° to +45°, centered at 3 o'clock / 0°, shifted +30px to meet Temp ID)
    roll_arc = lv_arc_create(scr);
    lv_obj_set_size(roll_arc, inner_size, inner_size);
    lv_obj_align_to(roll_arc, left_gauge, LV_ALIGN_CENTER, 30, 0);
    lv_arc_set_bg_angles(roll_arc, 315, 45);
    lv_arc_set_angles(roll_arc, 315, 45);
    lv_arc_set_mode(roll_arc, LV_ARC_MODE_SYMMETRICAL);
    lv_arc_set_range(roll_arc, -45, 45);
    lv_arc_set_value(roll_arc, 0);

    lv_obj_set_style_arc_color(roll_arc, deep_dark_gray, LV_PART_MAIN);
    lv_obj_set_style_arc_color(roll_arc, automotive_ice_blue, LV_PART_INDICATOR);
    lv_obj_set_style_arc_width(roll_arc, inner_arc_w, LV_PART_MAIN);
    lv_obj_set_style_arc_width(roll_arc, inner_arc_w, LV_PART_INDICATOR);
    lv_obj_set_style_arc_rounded(roll_arc, false, LV_PART_MAIN);
    lv_obj_set_style_arc_rounded(roll_arc, false, LV_PART_INDICATOR);
    lv_obj_remove_style(roll_arc, NULL, LV_PART_KNOB);

    // Roll 15° radial ticks (-30° to +30° = 330° to 390° CW across 0°/3 o'clock) and outer labels
    lv_obj_update_layout(scr);
    int roll_cx = lv_obj_get_x(roll_arc) + (inner_size / 2);
    int roll_cy = lv_obj_get_y(roll_arc) + (inner_size / 2);
    int roll_r_outer = inner_size / 2;

    add_gauge_radial_ticks(scr, roll_cx, roll_cy, roll_r_outer, 16, 5, 330.0f, 60.0f, lv_color_make(180, 180, 180), 2);
    const char *roll_labels[] = {"30", "15", "0", "15", "30"};
    add_gauge_scale_numbers_font(scr, roll_cx, roll_cy, roll_r_outer + 23, roll_labels, 5,
                                 330.0f, 60.0f, &lv_font_montserrat_22, white);

    // Center level tick mark at 3 o'clock (0°) spanning the 50px Roll arc
    lv_obj_t *roll_zero_tick = lv_obj_create(scr);
    lv_obj_set_size(roll_zero_tick, inner_arc_w + 8, 3);
    lv_obj_set_style_bg_color(roll_zero_tick, white, LV_PART_MAIN);
    lv_obj_set_style_border_width(roll_zero_tick, 0, LV_PART_MAIN);
    lv_obj_align_to(roll_zero_tick, roll_arc, LV_ALIGN_RIGHT_MID, 4, 0);

    lbl_roll_val = lv_label_create(scr);
    lv_label_set_text(lbl_roll_val, "0°");
    lv_obj_set_style_text_color(lbl_roll_val, white, LV_PART_MAIN);
    lv_obj_set_style_text_font(lbl_roll_val, &lv_font_montserrat_28, LV_PART_MAIN);
    lv_obj_align_to(lbl_roll_val, left_gauge, LV_ALIGN_CENTER, 40, -10);

    lv_obj_t *lbl_roll_tag = lv_label_create(scr);
    lv_label_set_text(lbl_roll_tag, "ROLL");
    lv_obj_set_style_text_color(lbl_roll_tag, lv_color_make(150, 150, 150), LV_PART_MAIN);
    lv_obj_set_style_text_font(lbl_roll_tag, &lv_font_montserrat_14, LV_PART_MAIN);
    lv_obj_align_to(lbl_roll_tag, left_gauge, LV_ALIGN_CENTER, 40, 16);

    // RIGHT INNER ARC: PITCH (-45° to +45°, centered at 9 o'clock / 180°, shifted -30px to meet RPM ID)
    pitch_arc = lv_arc_create(scr);
    lv_obj_set_size(pitch_arc, inner_size, inner_size);
    lv_obj_align_to(pitch_arc, right_gauge, LV_ALIGN_CENTER, -30, 0);
    lv_arc_set_bg_angles(pitch_arc, 135, 225);
    lv_arc_set_angles(pitch_arc, 135, 225);
    lv_arc_set_mode(pitch_arc, LV_ARC_MODE_SYMMETRICAL);
    lv_arc_set_range(pitch_arc, -45, 45);
    lv_arc_set_value(pitch_arc, 0);

    lv_obj_set_style_arc_color(pitch_arc, deep_dark_gray, LV_PART_MAIN);
    lv_obj_set_style_arc_color(pitch_arc, automotive_ice_blue, LV_PART_INDICATOR);
    lv_obj_set_style_arc_width(pitch_arc, inner_arc_w, LV_PART_MAIN);
    lv_obj_set_style_arc_width(pitch_arc, inner_arc_w, LV_PART_INDICATOR);
    lv_obj_set_style_arc_rounded(pitch_arc, false, LV_PART_MAIN);
    lv_obj_set_style_arc_rounded(pitch_arc, false, LV_PART_INDICATOR);
    lv_obj_remove_style(pitch_arc, NULL, LV_PART_KNOB);

    // Pitch 15° radial ticks (210° down to 150° CCW across 180°/9 o'clock) and outer labels
    lv_obj_update_layout(scr);
    int pitch_cx = lv_obj_get_x(pitch_arc) + (inner_size / 2);
    int pitch_cy = lv_obj_get_y(pitch_arc) + (inner_size / 2);
    int pitch_r_outer = inner_size / 2;

    add_gauge_radial_ticks(scr, pitch_cx, pitch_cy, pitch_r_outer, 16, 5, 210.0f, -60.0f, lv_color_make(180, 180, 180), 2);
    const char *pitch_labels[] = {"30", "15", "0", "15", "30"};
    add_gauge_scale_numbers_font(scr, pitch_cx, pitch_cy, pitch_r_outer + 23, pitch_labels, 5,
                                 210.0f, -60.0f, &lv_font_montserrat_22, white);

    // Center level tick mark at 9 o'clock (180°) spanning the 50px Pitch arc
    lv_obj_t *pitch_zero_tick = lv_obj_create(scr);
    lv_obj_set_size(pitch_zero_tick, inner_arc_w + 8, 3);
    lv_obj_set_style_bg_color(pitch_zero_tick, white, LV_PART_MAIN);
    lv_obj_set_style_border_width(pitch_zero_tick, 0, LV_PART_MAIN);
    lv_obj_align_to(pitch_zero_tick, pitch_arc, LV_ALIGN_LEFT_MID, -4, 0);

    lbl_pitch_val = lv_label_create(scr);
    lv_label_set_text(lbl_pitch_val, "0°");
    lv_obj_set_style_text_color(lbl_pitch_val, white, LV_PART_MAIN);
    lv_obj_set_style_text_font(lbl_pitch_val, &lv_font_montserrat_28, LV_PART_MAIN);
    lv_obj_align_to(lbl_pitch_val, right_gauge, LV_ALIGN_CENTER, -40, -10);

    lv_obj_t *lbl_pitch_tag = lv_label_create(scr);
    lv_label_set_text(lbl_pitch_tag, "PITCH");
    lv_obj_set_style_text_color(lbl_pitch_tag, lv_color_make(150, 150, 150), LV_PART_MAIN);
    lv_obj_set_style_text_font(lbl_pitch_tag, &lv_font_montserrat_14, LV_PART_MAIN);
    lv_obj_align_to(lbl_pitch_tag, right_gauge, LV_ALIGN_CENTER, -40, 16);

    // ----------------------------------------------------
    // OPTIONAL 150° CVT RATIO ARC (INSIDE RIGHT RPM GAUGE: 4 BOTTOM -> 1 TOP)
    // ----------------------------------------------------
    lv_coord_t cvt_size = 168;
    cvt_arc = lv_arc_create(scr);
    lv_obj_set_size(cvt_arc, cvt_size, cvt_size);
    lv_obj_align_to(cvt_arc, right_gauge, LV_ALIGN_CENTER, 10, 0);
    lv_arc_set_bg_angles(cvt_arc, 285, 75);    // 150° arc centered on 3 o'clock: 285° (top) to 75° (bottom)
    lv_arc_set_angles(cvt_arc, 285, 75);
    lv_arc_set_mode(cvt_arc, LV_ARC_MODE_REVERSE); // Fills upward from bottom (75° = 4.0) toward top (285° = 1.0)
    lv_arc_set_range(cvt_arc, 100, 400);       // Mapped as cvt_ratio * 100 (1.00 to 4.00)
    lv_arc_set_value(cvt_arc, 400);            // 400 = empty at bottom; 100 = full to top

    lv_obj_set_style_arc_color(cvt_arc, deep_dark_gray, LV_PART_MAIN);
    lv_obj_set_style_arc_color(cvt_arc, lv_color_make(0, 230, 140), LV_PART_INDICATOR);
    lv_obj_set_style_arc_width(cvt_arc, 14, LV_PART_MAIN);
    lv_obj_set_style_arc_width(cvt_arc, 14, LV_PART_INDICATOR);
    lv_obj_set_style_arc_rounded(cvt_arc, false, LV_PART_MAIN);
    lv_obj_set_style_arc_rounded(cvt_arc, false, LV_PART_INDICATOR);
    lv_obj_remove_style(cvt_arc, NULL, LV_PART_KNOB);

    // Radial ticks (0.5 increments) & 24pt scale numbers (1.0 increments) inside the arc
    lv_obj_update_layout(scr);
    int cvt_cx = lv_obj_get_x(cvt_arc) + (cvt_size / 2);
    int cvt_cy = lv_obj_get_y(cvt_arc) + (cvt_size / 2);
    int cvt_r_outer = cvt_size / 2;
    int cvt_r_numbers = cvt_r_outer - 34;

    // ----------------------------------------------------
    // OPTIONAL INNER COOLANT ARC (62.5°F to 237.5°F, SHARES TEMP SCALE NUMBERS)
    // ----------------------------------------------------
    if (SHOW_COOLANT_ARC) {
        lv_coord_t coolant_size = 168; // Sits cleanly inside the Temp scale numbers (r = 112px)
        coolant_arc = lv_arc_create(scr);
        lv_obj_set_size(coolant_arc, coolant_size, coolant_size);
        lv_obj_align_to(coolant_arc, left_gauge, LV_ALIGN_CENTER, 0, 0);

        // Matches outer Temp scale angles: 62.5°F = 61.875° (62°), 237.5°F = 298.125° (298°)
        lv_arc_set_bg_angles(coolant_arc, 62, 298);
        lv_arc_set_angles(coolant_arc, 62, 298);
        lv_arc_set_range(coolant_arc, 63, 238); // Mapped to 62.5°F – 237.5°F
        lv_arc_set_value(coolant_arc, 180);

        lv_obj_set_style_arc_color(coolant_arc, deep_dark_gray, LV_PART_MAIN);
        lv_obj_set_style_arc_color(coolant_arc, automotive_ice_blue, LV_PART_INDICATOR);
        lv_obj_set_style_arc_width(coolant_arc, 14, LV_PART_MAIN);
        lv_obj_set_style_arc_width(coolant_arc, 14, LV_PART_INDICATOR);
        lv_obj_set_style_arc_rounded(coolant_arc, false, LV_PART_MAIN);
        lv_obj_set_style_arc_rounded(coolant_arc, false, LV_PART_INDICATOR);
        lv_obj_remove_style(coolant_arc, NULL, LV_PART_KNOB);

        // Radial ticks across the 14px Coolant arc on the inside of the Temp numbers
        int cool_r_outer = coolant_size / 2;
        // 15 minor ticks (every 12.5°F from 62.5°F to 237.5°F -> 61.875° to 298.125°, sweep = 236.25°)
        add_gauge_radial_ticks(scr, left_cx, left_cy, cool_r_outer, 8,  15, 61.875f, 236.25f, lv_color_make(140, 140, 140), 2);
        // 7 major ticks (every 25°F aligned with 75, 100, 125, 150, 175, 200, 225 -> 78.75° to 281.25°, sweep = 202.5°)
        add_gauge_radial_ticks(scr, left_cx, left_cy, cool_r_outer, 14, 7,  78.75f,  202.5f,  white, 3);
    }

    // 7 total ticks = 4 major (1, 2, 3, 4) + 3 minor (1.5, 2.5, 3.5) across 14px arc width
    add_gauge_radial_ticks(scr, cvt_cx, cvt_cy, cvt_r_outer, 8,  7, 285.0f, 150.0f, lv_color_make(140, 140, 140), 2);
    add_gauge_radial_ticks(scr, cvt_cx, cvt_cy, cvt_r_outer, 14, 4, 285.0f, 150.0f, white, 3);

    const char *cvt_ticks[] = {"1", "2", "3", "4"};
    add_gauge_scale_numbers_font(scr, cvt_cx, cvt_cy, cvt_r_numbers, cvt_ticks, 4,
                                 285.0f, 150.0f, &lv_font_montserrat_24, white);

}

void create_bottom_data_bar(lv_obj_t *parent) {
    lv_coord_t scr_width = lv_disp_get_hor_res(NULL);
    if (scr_width <= 0) scr_width = 480;

    lv_color_t white = lv_color_white();
    lv_color_t gray_label = lv_color_make(150, 150, 150);

    // Horizontal layout bar setup
    lv_obj_t *bottom_bar = lv_obj_create(parent);
    lv_obj_set_size(bottom_bar, scr_width - 20, 95);
    lv_obj_align(bottom_bar, LV_ALIGN_BOTTOM_MID, 0, -20);

    lv_obj_set_style_bg_opa(bottom_bar, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(bottom_bar, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(bottom_bar, 0, LV_PART_MAIN);

    lv_obj_set_flex_flow(bottom_bar, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(bottom_bar, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    // COLUMN 1: ENGINE COOLANT (LEFT SLOT)
    lv_obj_t *col_coolant = lv_obj_create(bottom_bar);
    lv_obj_set_size(col_coolant, 140, 80);
    lv_obj_set_style_bg_opa(col_coolant, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(col_coolant, 0, LV_PART_MAIN);
    lv_obj_set_flex_flow(col_coolant, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(col_coolant, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_obj_t *lbl_coolant_tag = lv_label_create(col_coolant);
    lv_label_set_text(lbl_coolant_tag, "COOLANT");
    lv_obj_set_style_text_color(lbl_coolant_tag, gray_label, LV_PART_MAIN);
    lv_obj_set_style_text_font(lbl_coolant_tag, &lv_font_montserrat_14, LV_PART_MAIN);

    lbl_coolant_val = lv_label_create(col_coolant);
    lv_label_set_text(lbl_coolant_val, "180 F");
    lv_obj_set_style_text_color(lbl_coolant_val, white, LV_PART_MAIN);
    lv_obj_set_style_text_font(lbl_coolant_val, &lv_font_montserrat_32, LV_PART_MAIN);

// COLUMN 2: FUEL BAR GRAPH ONLY (MIDDLE SLOT)
    lv_obj_t *col_fuel = lv_obj_create(bottom_bar);
    lv_obj_set_size(col_fuel, 400, 90);
    lv_obj_set_style_bg_opa(col_fuel, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(col_fuel, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(col_fuel, 2, LV_PART_MAIN);
    lv_obj_set_flex_flow(col_fuel, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(col_fuel, LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_obj_t *lbl_fuel_tag = lv_label_create(col_fuel);
    lv_label_set_text(lbl_fuel_tag, "FUEL");
    lv_obj_set_style_text_color(lbl_fuel_tag, gray_label, LV_PART_MAIN);
    lv_obj_set_style_text_font(lbl_fuel_tag, &lv_font_montserrat_14, LV_PART_MAIN);

    bar_fuel = lv_bar_create(col_fuel);
    lv_obj_set_size(bar_fuel, 374, 36);
    lv_bar_set_range(bar_fuel, 0, 100);
    lv_bar_set_value(bar_fuel, 0, LV_ANIM_OFF);
    lv_obj_set_style_base_dir(bar_fuel, LV_BASE_DIR_RTL, LV_PART_MAIN);
    lv_obj_set_style_radius(bar_fuel, 4, LV_PART_MAIN);
    lv_obj_set_style_radius(bar_fuel, 4, LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(bar_fuel, lv_color_make(30, 30, 30), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(bar_fuel, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_bg_color(bar_fuel, lv_color_make(0, 190, 240), LV_PART_INDICATOR);

    // COLUMN 3: CVT RATIO (RIGHT SLOT)
    lv_obj_t *col_cvt_ratio = lv_obj_create(bottom_bar);
    lv_obj_set_size(col_cvt_ratio, 130, 80);
    lv_obj_set_style_bg_opa(col_cvt_ratio, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(col_cvt_ratio, 0, LV_PART_MAIN);
    lv_obj_set_flex_flow(col_cvt_ratio, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(col_cvt_ratio, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_obj_t *lbl_cvt_ratio_tag = lv_label_create(col_cvt_ratio);
    lv_label_set_text(lbl_cvt_ratio_tag, "CVT RATIO");
    lv_obj_set_style_text_color(lbl_cvt_ratio_tag, gray_label, LV_PART_MAIN);
    lv_obj_set_style_text_font(lbl_cvt_ratio_tag, &lv_font_montserrat_14, LV_PART_MAIN);

    lbl_cvt_ratio_val = lv_label_create(col_cvt_ratio);
    lv_label_set_text(lbl_cvt_ratio_val, "--");
    lv_obj_set_style_text_color(lbl_cvt_ratio_val, white, LV_PART_MAIN);
    lv_obj_set_style_text_font(lbl_cvt_ratio_val, &lv_font_montserrat_22, LV_PART_MAIN);
}

void update_gear_ui(char active_gear, bool is_4x4) {
    lv_color_t active_green   = lv_color_make(0, 230, 0);
    lv_color_t warning_orange = lv_color_make(255, 140, 0);
    lv_color_t unlit_gray     = lv_color_make(60, 60, 60);

    bool high_4x4_warn = (active_gear == 'H' && is_4x4);

    // Update P
    lv_obj_set_style_text_color(lbl_P, (active_gear == 'P') ? active_green : unlit_gray, LV_PART_MAIN);
    lv_obj_set_style_text_font(lbl_P,  (active_gear == 'P') ? &lv_font_montserrat_48 : &lv_font_montserrat_36, LV_PART_MAIN);

    // Update R
    lv_obj_set_style_text_color(lbl_R, (active_gear == 'R') ? active_green : unlit_gray, LV_PART_MAIN);
    lv_obj_set_style_text_font(lbl_R,  (active_gear == 'R') ? &lv_font_montserrat_48 : &lv_font_montserrat_36, LV_PART_MAIN);

    // Update N
    lv_obj_set_style_text_color(lbl_N, (active_gear == 'N') ? active_green : unlit_gray, LV_PART_MAIN);
    lv_obj_set_style_text_font(lbl_N,  (active_gear == 'N') ? &lv_font_montserrat_48 : &lv_font_montserrat_36, LV_PART_MAIN);

    // Update L
    lv_obj_set_style_text_color(lbl_L, (active_gear == 'L') ? active_green : unlit_gray, LV_PART_MAIN);
    lv_obj_set_style_text_font(lbl_L,  (active_gear == 'L') ? &lv_font_montserrat_48 : &lv_font_montserrat_36, LV_PART_MAIN);

    // Update H (Orange if in H + 4x4, otherwise Green when active)
    lv_color_t h_color = unlit_gray;
    if (active_gear == 'H') {
        h_color = high_4x4_warn ? warning_orange : active_green;
    }
    lv_obj_set_style_text_color(lbl_H, h_color, LV_PART_MAIN);
    lv_obj_set_style_text_font(lbl_H,  (active_gear == 'H') ? &lv_font_montserrat_48 : &lv_font_montserrat_36, LV_PART_MAIN);

    // Update 4x4 (Orange if in H + 4x4, otherwise Green when 4x4 is active)
    lv_color_t four_x_four_color = unlit_gray;
    if (is_4x4) {
        four_x_four_color = high_4x4_warn ? warning_orange : active_green;
    }
    lv_obj_set_style_text_color(lbl_4x4, four_x_four_color, LV_PART_MAIN);
    lv_obj_set_style_text_font(lbl_4x4,  is_4x4 ? &lv_font_montserrat_36 : &lv_font_montserrat_28, LV_PART_MAIN);
}

float calculate_cvt_ratio(uint16_t rpm, float mph, char gear) {
    // Only calculate when moving in an active drive gear (avoids divide-by-zero & takeoff slip)
    if (mph < 1.5f || rpm < 1200) return 0.0f;

    float final_drive = 0.0f;
    switch (gear) {
        case 'H': final_drive = 10.73f; break; // 2014 RZR XP 1000 High
        case 'L': final_drive = 18.77f; break; // 2014 RZR XP 1000 Low
        case 'R': final_drive = 20.41f; break; // 2014 RZR XP 1000 Reverse
        default:  return 0.0f;                 // 'P' or 'N'
    }

    const float TIRE_DIAMETER_IN = 29.0f; // Factory speedo calibration tire size
    float ratio = ((float)rpm * TIRE_DIAMETER_IN) / (mph * 336.135f * final_drive);

    // Clamp out impossible transient spikes during clutch engagement/braking
    if (ratio < 0.50f || ratio > 4.50f) return 0.0f;
    return ratio;
}

void update_daily_log_file(const RtcDateTime &now) {
    if (now.valid) {
        snprintf(current_log_path, sizeof(current_log_path), "/%04d%02d%02d_RZR_Log.csv",
                 now.year, now.month, now.day);
        current_log_day = now.day;
    } else {
        snprintf(current_log_path, sizeof(current_log_path), "/00000000_RZR_Log.csv");
        current_log_day = -1;
    }

    bool write_header = !SD.exists(current_log_path);
    File f = SD.open(current_log_path, FILE_APPEND);
    if (f) {
        if (write_header) {
            f.println("Session,Date,Time,Time_s,Belt_F,Coolant_F,RPM,Speed_MPH,CVT_Ratio,Throttle_Pct,Gear,4x4,Brake,Fuel_Pct,Pitch_Deg,Roll_Deg");
        }
        f.close();
        Serial.printf("Logging to %s (Session #%lu)\n", current_log_path, (unsigned long)session_id);
    } else {
        Serial.printf("Failed to open %s\n", current_log_path);
    }
}

bool init_sd_logger(esp_panel::board::Board *board) {
    prefs.begin("rzr_dash", false);
    session_id = prefs.getUInt("session", 0) + 1;
    prefs.putUInt("session", session_id);
    prefs.end();

    // Pull EXIO4 (SD_CS) LOW via CH422G expander on Waveshare 7" board
    if (auto *expander = board->getIO_Expander()) {
        if (auto *base = expander->getBase()) {
            base->pinMode(SD_EXIO_CS, OUTPUT);
            base->digitalWrite(SD_EXIO_CS, LOW);
        }
    }

    SPI.begin(SD_CLK, SD_MISO, SD_MOSI, -1);
    if (!SD.begin(-1, SPI, 20000000)) {
        Serial.println("SD card init failed (check FAT32 format or card insertion)");
        return false;
    }

    RtcDateTime now = rtc_ready ? read_ds3231() : RtcDateTime{2000, 1, 1, 0, 0, 0, false};
    update_daily_log_file(now);

    sd_buffer.reserve(1536);
    return true;
}

void log_telemetry_sd(float belt_temp_f) {
    if (!sd_ready) return;

    // Only log while engine is running or wheels are turning (avoids bloated key-on idle files)
    if (rzr.rpm == 0 && rzr.wheel_speed_mph < 0.5f) return;

    RtcDateTime now = rtc_ready ? read_ds3231() : RtcDateTime{2000, 1, 1, 0, 0, 0, false};

    // Handle midnight rollover during night rides: flush old day's rows and switch files
    if (now.valid && current_log_day != -1 && now.day != current_log_day) {
        if (sd_buffered_rows > 0 && esp_lv_adapter_lock(pdMS_TO_TICKS(50)) == ESP_OK) {
            File f = SD.open(current_log_path, FILE_APPEND);
            if (f) {
                f.print(sd_buffer);
                f.close();
            }
            esp_lv_adapter_unlock();
            sd_buffer.remove(0);
            sd_buffered_rows = 0;
        }
        if (esp_lv_adapter_lock(pdMS_TO_TICKS(50)) == ESP_OK) {
            update_daily_log_file(now);
            esp_lv_adapter_unlock();
        }
    }

    char date_buf[12];
    char time_buf[12];
    if (now.valid) {
        snprintf(date_buf, sizeof(date_buf), "%04d-%02d-%02d", now.year, now.month, now.day);
        snprintf(time_buf, sizeof(time_buf), "%02d:%02d:%02d", now.hour, now.minute, now.second);
    } else {
        snprintf(date_buf, sizeof(date_buf), "NO_RTC");
        snprintf(time_buf, sizeof(time_buf), "NO_RTC");
    }

    char line[160];
    float time_s = millis() / 1000.0f;
    snprintf(line, sizeof(line), "%lu,%s,%s,%.1f,%.1f,%d,%u,%.1f,%.2f,%.1f,%c,%d,%d,%d,%.1f,%.1f\n",
             (unsigned long)session_id,
             date_buf,
             time_buf,
             time_s,
             isnan(belt_temp_f) ? -1.0f : belt_temp_f,
             rzr.coolant_f,
             rzr.rpm,
             rzr.wheel_speed_mph,
             rzr.cvt_ratio,
             rzr.throttle_pct,
             rzr.gear,
             rzr.is_4x4 ? 1 : 0,
             rzr.brake_active ? 1 : 0,
             rzr.fuel_pct,
             rzr.pitch_deg,
             rzr.roll_deg);

    sd_buffer += line;
    sd_buffered_rows++;

    // Flush to SD card every 10 rows (every 2.0 seconds at 5 Hz) under LVGL lock to prevent bus/display contention
    if (sd_buffered_rows >= 10) {
        if (esp_lv_adapter_lock(pdMS_TO_TICKS(50)) == ESP_OK) {
            File f = SD.open(current_log_path, FILE_APPEND);
            if (f) {
                f.print(sd_buffer);
                f.close();
            }
            esp_lv_adapter_unlock();
        }
        sd_buffer.remove(0); // Clears text without freeing the 1536-byte heap reservation
        sd_buffered_rows = 0;
    }
}

void update_clinometer_ui(float roll_deg, float pitch_deg) {
    static int last_roll = 999;
    static int last_pitch = 999;

    // Note: Invert sign (-roll_deg or -pitch_deg) if tilting up/left sweeps the wrong direction
    int r_val = constrain((int)round(-roll_deg), -45, 45);
    int p_val = constrain((int)round(pitch_deg), -45, 45);

    if (r_val != last_roll) {
        lv_arc_set_value(roll_arc, r_val);
        lv_label_set_text_fmt(lbl_roll_val, "%d°", abs((int)round(roll_deg)));

        int abs_r = abs(r_val);
        lv_color_t r_col = (abs_r > 25) ? lv_color_make(235, 30, 30) :
                          ((abs_r > 15) ? lv_color_make(255, 200, 0) : lv_color_make(0, 190, 240));
        lv_obj_set_style_arc_color(roll_arc, r_col, LV_PART_INDICATOR);
        lv_obj_set_style_text_color(lbl_roll_val, (abs_r > 15) ? r_col : lv_color_white(), LV_PART_MAIN);
        last_roll = r_val;
    }

    if (p_val != last_pitch) {
        lv_arc_set_value(pitch_arc, p_val);
        lv_label_set_text_fmt(lbl_pitch_val, "%d°", abs((int)round(pitch_deg)));

        int abs_p = abs(p_val);
        lv_color_t p_col = (abs_p > 25) ? lv_color_make(235, 30, 30) :
                          ((abs_p > 15) ? lv_color_make(255, 200, 0) : lv_color_make(0, 190, 240));
        lv_obj_set_style_arc_color(pitch_arc, p_col, LV_PART_INDICATOR);
        lv_obj_set_style_text_color(lbl_pitch_val, (abs_p > 15) ? p_col : lv_color_white(), LV_PART_MAIN);
        last_pitch = p_val;
    }
}

void setup()
{
    Serial.begin(115200);
    Serial.println("LVGL demo start");

    Board *board = new Board();
    if ((board == nullptr) || !board->init()) {
        Serial.println("Board init failed");
        while (true) delay(1000);
    }

    const esp_lv_adapter_rotation_t rotation = ESP_LV_ADAPTER_ROTATE_0;
    LCD *lcd = board->getLCD();
    if (lcd == nullptr) {
        Serial.println("LCD device is not available");
        while (true) delay(1000);
    }

    lcd->configFrameBufferNumber(2);
    if (auto *lcd_bus = lcd->getBus()) {
        static_cast<BusRGB *>(lcd_bus)->configRGB_BounceBufferSize(lcd->getFrameWidth() * 10);
    }

    assert(board->begin());  // Initializes LCD, touch controller, CH422G expander, and I2C_NUM_0

    float initial_temp = read_mlx90614_tempF();
    if (!isnan(initial_temp)) {
        mlx_ready = true;
        Serial.print("MLX90614 initialized successfully! Temp: ");
        Serial.println(initial_temp);
    } else {
        Serial.println("MLX90614 not found at 0x5A.");
    }

    // Only initialize CAN on GPIO 20/19 when running in the RZR (TEST_MODE = false)
    if (!TEST_MODE) {
        init_can();          // Start 250 kbps TWAI CAN listener on GPIO 20/19
    }
    init_bno085_uart();      // Start 115200 baud UART-RVC listener on Sensor AD header (GPIO 6)
    rtc_ready = init_ds3231();
    sd_ready = init_sd_logger(board);

    esp_lv_adapter_config_t adapter_config = ESP_LV_ADAPTER_DEFAULT_CONFIG();
    adapter_config.task_stack_size = 12 * 1024;
    adapter_config.task_priority = 2;
    adapter_config.task_core_id = ARDUINO_RUNNING_CORE;
    ESP_ERROR_CHECK(esp_lv_adapter_init(&adapter_config));

    esp_lv_adapter_display_config_t disp_config = ESP_LV_ADAPTER_DISPLAY_RGB_DEFAULT_CONFIG(
        lcd, lcd->getFrameWidth(), lcd->getFrameHeight(), rotation
    );
    disp_config.profile.use_psram = true;

    lv_display_t *disp = esp_lv_adapter_register_display(&disp_config);
    assert(disp != nullptr);

    if (board->getTouch() != nullptr) {
        esp_lv_adapter_touch_config_t touch_config = ESP_LV_ADAPTER_TOUCH_DEFAULT_CONFIG(disp, board->getTouch());
        assert(esp_lv_adapter_register_touch(&touch_config) != nullptr);
    }

    ESP_ERROR_CHECK(esp_lv_adapter_start());

    // Generate Layout safely inside initial mutex block
    ESP_ERROR_CHECK(esp_lv_adapter_lock(-1));
    create_portrait_gauges();
    create_bottom_data_bar(lv_scr_act());
    update_gear_ui(rzr.gear, rzr.is_4x4);
    update_clinometer_ui(rzr.roll_deg, rzr.pitch_deg);
    esp_lv_adapter_unlock();

    Serial.println("LVGL demo ready");
}

void loop()
{
    static unsigned long last_temp_read = 0;
    static int last_temp_val = -1;
    static int max_temp_val = -999;
    static unsigned long last_ui_update = 0;
    static int last_rpm_val = -1;
    static int last_coolant_val = -1;
    static int last_fuel_pct = -1;
    static int last_cvt_hundredths = -1;
    static char last_gear = 'P';
    static bool last_4x4 = false;

    unsigned long current_time = millis();

    // 1. ALWAYS DRAIN INCOMING CAN & BNO085 FRAMES
    if (!TEST_MODE) {
        read_can();
    }
    read_bno085_uart();

    // 2. LIVE MLX90614 BELT TEMP & 5Hz SD LOGGING (Every 200ms)
    if (current_time - last_temp_read >= 200) {
        last_temp_read = current_time;

        float temp_f = NAN;
        if (esp_lv_adapter_lock(pdMS_TO_TICKS(50)) == ESP_OK) {
            temp_f = read_mlx90614_tempF();
            esp_lv_adapter_unlock();
        }
        log_telemetry_sd(temp_f);

        if (!isnan(temp_f) && temp_f > -40.0f && temp_f < 700.0f) {
            int display_temp = (int)round(temp_f);
            int arc_temp = constrain(display_temp, 50, 250);

            if (esp_lv_adapter_lock(-1) == ESP_OK) {
                // Live sweeping arc bar + color
                lv_arc_set_value(left_gauge, arc_temp);
                lv_color_t live_color;
                if (display_temp < 75) {
                    live_color = lv_color_make(0, 190, 240);     // Blue (< 75°F)
                } else if (display_temp <= 180) {
                    live_color = lv_color_white();               // White (75–180°F)
                } else if (display_temp <= 200) {
                    live_color = lv_color_make(255, 200, 0);     // Yellow (181–200°F)
                } else {
                    live_color = lv_color_make(235, 30, 30);     // Red (> 200°F)
                }
                lv_obj_set_style_arc_color(left_gauge, live_color, LV_PART_INDICATOR);

                // Key-cycle MAX digital readout (updates only when a new peak is hit)
                if (display_temp > max_temp_val) {
                    max_temp_val = display_temp;
                    lv_label_set_text_fmt(left_val_label, "%d", max_temp_val);
                    lv_obj_set_style_text_color(left_val_label, live_color, LV_PART_MAIN);
                }
                esp_lv_adapter_unlock();
            }
        }
    }

    // 3. LIVE CAN GAUGE UPDATES (Every 40ms when TEST_MODE is false)
    if (!TEST_MODE && (current_time - last_ui_update >= 40)) {
        last_ui_update = current_time;

        int rpm_clamped = constrain((int)rzr.rpm, 0, 10000);

        if (esp_lv_adapter_lock(-1) == ESP_OK) {
            if (rpm_clamped != last_rpm_val) {
                lv_arc_set_value(right_gauge, rpm_clamped);
                lv_label_set_text_fmt(right_val_label, "%d", rpm_clamped);
                last_rpm_val = rpm_clamped;
            }
            if (rzr.coolant_f != last_coolant_val && rzr.coolant_f > 0) {
                lv_label_set_text_fmt(lbl_coolant_val, "%d F", rzr.coolant_f);
                lv_color_t coolant_color = (rzr.coolant_f > 210) ? lv_color_make(235, 30, 30) : lv_color_white();
                lv_obj_set_style_text_color(lbl_coolant_val, coolant_color, LV_PART_MAIN);
                if (SHOW_COOLANT_ARC && coolant_arc != nullptr) {
                    lv_arc_set_value(coolant_arc, constrain(rzr.coolant_f, 63, 238));
                    lv_color_t arc_col = (rzr.coolant_f > 210) ? lv_color_make(235, 30, 30) :
                                        ((rzr.coolant_f > 195) ? lv_color_make(255, 200, 0) : lv_color_make(0, 190, 240));
                    lv_obj_set_style_arc_color(coolant_arc, arc_col, LV_PART_INDICATOR);
                }
                last_coolant_val = rzr.coolant_f;
            }

            rzr.cvt_ratio = calculate_cvt_ratio(rzr.rpm, rzr.wheel_speed_mph, rzr.gear);
            int cvt_hundredths = (int)round(rzr.cvt_ratio * 100.0f);
            if (cvt_hundredths != last_cvt_hundredths) {
                if (cvt_hundredths > 0) {
                    char cvt_buf[12];
                    snprintf(cvt_buf, sizeof(cvt_buf), "%.2f", rzr.cvt_ratio);
                    lv_label_set_text(lbl_cvt_ratio_val, cvt_buf);
                    lv_arc_set_value(cvt_arc, constrain(cvt_hundredths, 100, 400));
                } else {
                    lv_label_set_text(lbl_cvt_ratio_val, "--");
                    lv_arc_set_value(cvt_arc, 400); // Empty at bottom when stopped/in Park
                }
                last_cvt_hundredths = cvt_hundredths;
            }

            if (rzr.gear != last_gear || rzr.is_4x4 != last_4x4) {
                update_gear_ui(rzr.gear, rzr.is_4x4);
                last_gear = rzr.gear;
                last_4x4 = rzr.is_4x4;
            }

            if (rzr.fuel_pct != last_fuel_pct && rzr.fuel_pct >= 0) {
                int fuel_clamped = constrain(rzr.fuel_pct, 0, 100);
                lv_bar_set_value(bar_fuel, fuel_clamped, LV_ANIM_OFF);

                lv_color_t fuel_color;
                if (fuel_clamped > 30) {
                    fuel_color = lv_color_make(0, 190, 240);   // Ice Blue (> 30%)
                } else if (fuel_clamped > 10) {
                    fuel_color = lv_color_make(255, 200, 0);   // Yellow (11% - 30%)
                } else {
                    fuel_color = lv_color_make(235, 30, 30);   // Red (<= 10%)
                }

                lv_obj_set_style_bg_color(bar_fuel, fuel_color, LV_PART_INDICATOR);
                last_fuel_pct = rzr.fuel_pct;
            }

            update_clinometer_ui(rzr.roll_deg, rzr.pitch_deg);
            esp_lv_adapter_unlock();
        }
    }

  // 4. BENCH TEST_MODE (When TEST_MODE is true — sweeps gauges & shows live BNO085 Pitch/Roll!)
    if (TEST_MODE) {
        static unsigned long last_test_ui = 0;
        if (current_time - last_test_ui >= 40) {
            last_test_ui = current_time;

            unsigned long t = current_time % 26000UL;
            if (t < 3000) {
                rzr.gear = 'P'; rzr.is_4x4 = false; rzr.rpm = 1450; rzr.wheel_speed_mph = 0.0f; rzr.throttle_pct = 14;
            } else if (t < 9000) {
                rzr.gear = 'H'; rzr.is_4x4 = false;
                float p = (t - 3000) / 6000.0f;
                float curve = (p < 0.5f) ? (p * 2.0f) : ((1.0f - p) * 2.0f);
                rzr.rpm = 2200 + (uint16_t)(curve * 5800.0f);
                float target_ratio = 3.10f - (curve * 2.30f);
                rzr.wheel_speed_mph = (rzr.rpm * 29.0f) / (target_ratio * 336.135f * 10.73f);
                rzr.throttle_pct = (p < 0.5f) ? (20 + (uint8_t)(curve * 80)) : 14;
            } else if (t < 15000) {
                rzr.gear = 'L'; rzr.is_4x4 = true;
                float p = (t - 9000) / 6000.0f;
                float curve = (p < 0.5f) ? (p * 2.0f) : ((1.0f - p) * 2.0f);
                rzr.rpm = 2200 + (uint16_t)(curve * 4800.0f);
                float target_ratio = 3.20f - (curve * 2.30f);
                rzr.wheel_speed_mph = (rzr.rpm * 29.0f) / (target_ratio * 336.135f * 18.77f);
                rzr.throttle_pct = (p < 0.5f) ? (20 + (uint8_t)(curve * 75)) : 14;
            } else if (t < 19000) {
                rzr.gear = 'H'; rzr.is_4x4 = true; rzr.rpm = 3200; rzr.wheel_speed_mph = 18.0f; rzr.throttle_pct = 35;
            } else if (t < 22000) {
                rzr.gear = 'H'; rzr.is_4x4 = false; rzr.rpm = 2600; rzr.wheel_speed_mph = 14.0f; rzr.throttle_pct = 25;
            } else {
                rzr.gear = 'P'; rzr.is_4x4 = false; rzr.rpm = 1450; rzr.wheel_speed_mph = 0.0f; rzr.throttle_pct = 14;
            }

            rzr.fuel_pct = 100 - (int)((t * 95UL) / 26000UL);
            rzr.coolant_f = 175 + (int)((t * 45UL) / 26000UL);
            rzr.cvt_ratio = calculate_cvt_ratio(rzr.rpm, rzr.wheel_speed_mph, rzr.gear);

            if (esp_lv_adapter_lock(-1) == ESP_OK) {
                lv_arc_set_value(right_gauge, rzr.rpm);
                lv_label_set_text_fmt(right_val_label, "%u", rzr.rpm);

                lv_label_set_text_fmt(lbl_coolant_val, "%d F", rzr.coolant_f);
                lv_obj_set_style_text_color(lbl_coolant_val, (rzr.coolant_f > 210) ? lv_color_make(235, 30, 30) : lv_color_white(), LV_PART_MAIN);

                if (SHOW_COOLANT_ARC && coolant_arc != nullptr) {
                    lv_arc_set_value(coolant_arc, constrain(rzr.coolant_f, 63, 238));
                    lv_color_t arc_col = (rzr.coolant_f > 210) ? lv_color_make(235, 30, 30) :
                                        ((rzr.coolant_f > 195) ? lv_color_make(255, 200, 0) : lv_color_make(0, 190, 240));
                    lv_obj_set_style_arc_color(coolant_arc, arc_col, LV_PART_INDICATOR);
                }

                int fuel_clamped = constrain(rzr.fuel_pct, 0, 100);
                lv_bar_set_value(bar_fuel, fuel_clamped, LV_ANIM_OFF);
                lv_color_t fuel_color = (fuel_clamped > 30) ? lv_color_make(0, 190, 240) : ((fuel_clamped > 10) ? lv_color_make(255, 200, 0) : lv_color_make(235, 30, 30));
                lv_obj_set_style_bg_color(bar_fuel, fuel_color, LV_PART_INDICATOR);

                if (rzr.cvt_ratio > 0.0f) {
                    char cvt_buf[12];
                    snprintf(cvt_buf, sizeof(cvt_buf), "%.2f", rzr.cvt_ratio);
                    lv_label_set_text(lbl_cvt_ratio_val, cvt_buf);
                    lv_arc_set_value(cvt_arc, constrain((int)round(rzr.cvt_ratio * 100.0f), 100, 400));
                } else {
                    lv_label_set_text(lbl_cvt_ratio_val, "--");
                    lv_arc_set_value(cvt_arc, 400);
                }

                update_gear_ui(rzr.gear, rzr.is_4x4);
                update_clinometer_ui(rzr.roll_deg, rzr.pitch_deg);
                esp_lv_adapter_unlock();
            }
        }
    }

    delay(10);
}



